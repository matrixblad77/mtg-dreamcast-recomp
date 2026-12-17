"""Inventory and check a local GDI set for development of the game-data importer."""

import argparse
import hashlib
import json
import ntpath
from pathlib import Path, PureWindowsPath
import re
import stat
import sys


SCHEMA = "mtg-gdi-inventory-v1"
MAX_DESCRIPTOR_BYTES = 64 * 1024
MAX_TRACKS = 99
FAD_OFFSET = 150
MAX_FAD = (1 << 24) - 1
TRACK_LINE = re.compile(
    r'([0-9]+)\s+([0-9]+)\s+([0-9]+)\s+([0-9]+)\s+'
    r'(?:"([^"]+)"|([^\s"]+))\s+([0-9]+)'
)


def local_track(folder, name):
    """Accept a portable leaf name only. Track payloads must stay beside the GDI."""
    reserved = ntpath.isreserved(name) if hasattr(ntpath, "isreserved") else PureWindowsPath(name).is_reserved()
    if (
        name in (".", "..")
        or name.endswith((" ", "."))
        or any(ord(char) < 32 or char in '<>:"/\\|?*' for char in name)
        or reserved
    ):
        raise ValueError(f"Track filename must be a regular filename beside the GDI: {name!r}")
    path = folder / name
    if path.resolve(strict=True) != path or not path.is_file():
        raise ValueError(f"Track must be a regular local file: {name!r}")
    return path


def fingerprint(path):
    """Hash the complete stored file, including any bytes before the track offset."""
    sha256 = hashlib.sha256()
    size = 0
    with path.open("rb") as stream:
        start = path.stat()
        if not stat.S_ISREG(start.st_mode):
            raise ValueError(f"Track is not a regular file: {path.name!r}")
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            sha256.update(block)
            size += len(block)
        end = path.stat()
    if size != start.st_size or (start.st_size, start.st_mtime_ns) != (
        end.st_size, end.st_mtime_ns
    ):
        raise ValueError(f"Track changed while reading: {path.name!r}")
    return size, sha256.hexdigest()


def inventory(descriptor):
    descriptor = Path(descriptor).resolve(strict=True)
    if descriptor.suffix.lower() != ".gdi" or not descriptor.is_file():
        raise ValueError("Select a GDI descriptor file.")
    with descriptor.open("rb") as stream:
        raw = stream.read(MAX_DESCRIPTOR_BYTES + 1)
    if len(raw) > MAX_DESCRIPTOR_BYTES:
        raise ValueError("GDI descriptor is too large.")
    lines = [line.strip() for line in raw.decode("utf-8-sig").splitlines() if line.strip()]
    if not lines or not re.fullmatch(r"[0-9]{1,2}", lines[0]):
        raise ValueError("GDI descriptor must begin with a track count.")
    count = int(lines[0])
    if not 1 <= count <= MAX_TRACKS or len(lines) != count + 1:
        raise ValueError("GDI descriptor track count does not match its rows.")

    tracks = []
    previous_end = 0
    for index, line in enumerate(lines[1:], 1):
        match = TRACK_LINE.fullmatch(line)
        if not match:
            raise ValueError(f"Invalid GDI track row {index}.")
        number, lba, control, sector_size = map(int, match.groups()[:4])
        quoted_name, bare_name, raw_offset = match.groups()[4:]
        offset = int(raw_offset)
        if number != index or lba < previous_end or lba + FAD_OFFSET > MAX_FAD:
            raise ValueError(f"Out-of-order or overlapping track {index}.")
        if (control, sector_size) not in ((0, 2352), (4, 2048), (4, 2352)):
            raise ValueError(f"Unsupported sector layout on track {index}.")
        path = local_track(descriptor.parent, quoted_name or bare_name)
        size, checksum = fingerprint(path)
        sectors, remainder = divmod(size - offset, sector_size)
        end_lba = lba + sectors
        if sectors <= 0 or remainder or end_lba + FAD_OFFSET > MAX_FAD:
            raise ValueError(f"Invalid track offset, length or lead-out on track {index}.")
        tracks.append({
            "number": number,
            "lba": lba,
            "control": control,
            "sector_size": sector_size,
            "file": path.name,
            "file_offset": offset,
            "file_size": size,
            "sector_count": sectors,
            "sha256": checksum,
        })
        previous_end = end_lba

    return {
        "schema": SCHEMA,
        "descriptor": {"file": descriptor.name, "sha256": hashlib.sha256(raw).hexdigest()},
        "tracks": tracks,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gdi", type=Path, help="descriptor in the source or copied track folder")
    parser.add_argument("--check", type=Path, help="compare against a previously recorded local inventory")
    args = parser.parse_args()
    try:
        current = inventory(args.gdi)
        if args.check is None:
            print(json.dumps(current, indent=2))
        else:
            expected = json.loads(args.check.read_text(encoding="utf-8-sig"))
            if json.dumps(current, sort_keys=True) != json.dumps(expected, sort_keys=True):
                raise ValueError("The GDI layout or file contents do not match the inventory.")
            print(f"Verified descriptor and {len(current['tracks'])} track files.")
    except (OSError, ValueError) as exc:
        parser.exit(1, f"{exc}\n")


if __name__ == "__main__":
    main()
