"""Check a local imported package against a GDI inventory recorded before import."""

import argparse
import json
from pathlib import Path
import sys

from gdi_import_inventory import SCHEMA


def verify_package(framework, package, inventory_path):
    sys.path.insert(0, str(Path(framework) / "engine/tools/dcdisc"))
    from dcdisc.mtgdisc import MtgDiscImage

    expected = json.loads(Path(inventory_path).read_text(encoding="utf-8-sig"))
    if not isinstance(expected, dict) or expected.get("schema") != SCHEMA:
        raise ValueError("expected a recorded GDI inventory")
    tracks = expected.get("tracks")
    with MtgDiscImage(package) as image:
        if not isinstance(tracks, list) or len(image.tracks) != len(tracks):
            raise ValueError("imported track count differs from the inventory")
        for track, reference in zip(image.tracks, tracks):
            layout = (track.number, track.lba, track.sectors, track.sector_size, track.gdi_type)
            recorded = tuple(reference[k] for k in ("number", "lba", "sector_count",
                                                     "sector_size", "control"))
            if layout != recorded:
                raise ValueError(f"imported track {track.number} layout differs from the inventory")
            # Legacy imports recorded the entire file. With an omitted prefix,
            # only a separately recorded payload hash can verify the stored bytes.
            offset = reference["file_offset"]
            checksum = reference.get("payload_sha256") if offset else reference["sha256"]
            if not checksum:
                raise ValueError(f"track {track.number} needs a payload hash because it has a file offset")
            if offset < 0 or track.sector_size * track.sectors + offset != reference["file_size"]:
                raise ValueError(f"imported track {track.number} length differs from the inventory")
            if image.track_sha256(track) != checksum:
                raise ValueError(f"imported track {track.number} SHA-256 differs from the inventory")
        return len(image.tracks), sum(track.sectors for track in image.tracks)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("framework", type=Path)
    parser.add_argument("package", type=Path)
    parser.add_argument("inventory", type=Path)
    args = parser.parse_args()
    try:
        tracks, sectors = verify_package(args.framework, args.package, args.inventory)
    except (OSError, ValueError, KeyError, TypeError) as exc:
        parser.exit(1, f"{exc}\n")
    print(f"Verified the layout and SHA-256 of {tracks} tracks ({sectors} sectors).")


if __name__ == "__main__":
    main()
