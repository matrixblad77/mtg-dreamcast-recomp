"""Create a local .mtgdisc package from a complete owner's GDI track set."""

import argparse
import hashlib
import json
from pathlib import Path
import os
import struct
import tempfile

from gdi_import_inventory import MAX_DESCRIPTOR_BYTES, inventory, local_track


MAGIC = b"MTGDISC\x01"
CHUNK = 1024 * 1024


def copy_track(source, track, package):
    digest = hashlib.sha256()
    skip = track["file_offset"]
    # A file may start with a prefix that has no stored sectors in the package.
    payload = hashlib.sha256() if skip else None
    size = 0
    with source.open("rb") as drive:
        for block in iter(lambda: drive.read(CHUNK), b""):
            size += len(block)
            digest.update(block)
            stored = block[skip:]
            package.write(stored)
            if payload is not None:
                payload.update(stored)
            skip = max(0, skip - len(block))
    if size != track["file_size"] or digest.hexdigest() != track["sha256"]:
        raise ValueError(f"Track content changed while importing: {source.name}")
    if payload is not None:
        track["payload_sha256"] = payload.hexdigest()


def import_disc(source, target):
    source = Path(source).resolve(strict=True)
    target = Path(target)
    if target.suffix.lower() != ".mtgdisc":
        raise ValueError("The package filename must end in .mtgdisc.")
    if target.exists():
        raise FileExistsError(f"An import already exists: {target.name}")
    recorded = inventory(source)
    write_package(source, target, recorded)
    return len(recorded["tracks"])


def write_package(source, target, recorded):
    tracks = recorded["tracks"]

    with tempfile.NamedTemporaryFile(dir=target.parent, prefix=".mtg-import-", delete=False) as package:
        temporary = Path(package.name)
        try:
            with package:
                package.write(MAGIC)
                package.write(struct.pack("<I", len(tracks)))
                for track in tracks:
                    package.write(struct.pack(
                        "<4I", track["lba"], track["sector_count"],
                        track["sector_size"], track["control"],
                    ))
                # Compare the bytes read during copying with the initial source inventory.
                for track in tracks:
                    copy_track(local_track(source.parent, track["file"]), track, package)
                with source.open("rb") as descriptor:
                    contents = descriptor.read(MAX_DESCRIPTOR_BYTES + 1)
                if hashlib.sha256(contents).hexdigest() != recorded["descriptor"]["sha256"]:
                    raise ValueError("The GDI descriptor changed while importing.")
                package.flush()
                os.fsync(package.fileno())
            # Publish the complete file without replacing any existing package.
            if os.name == "nt":
                temporary.rename(target)
            else:
                os.link(temporary, target)
        finally:
            temporary.unlink(missing_ok=True)


def import_bundle(source, destination):
    source = Path(source).resolve(strict=True)
    destination = Path(destination)
    if destination.exists() or destination.is_symlink():
        raise FileExistsError(f"An import folder already exists: {destination.name}")
    recorded = inventory(source)

    # Stage both files on the destination volume. On Windows the final rename
    # publishes the complete folder and refuses to replace an existing folder.
    with tempfile.TemporaryDirectory(dir=destination.parent, prefix=".mtg-import-") as temporary:
        staging = Path(temporary) / "bundle"
        staging.mkdir()
        package = staging / "game.mtgdisc"
        write_package(source, package, recorded)
        with (staging / "game.mtgdisc.inventory.json").open("x", encoding="utf-8") as reference:
            json.dump(recorded, reference, indent=2)
            reference.write("\n")
            reference.flush()
            os.fsync(reference.fileno())
        if destination.exists() or destination.is_symlink():
            raise FileExistsError(f"An import folder already exists: {destination.name}")
        staging.rename(destination)
    return len(recorded["tracks"])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gdi", type=Path)
    parser.add_argument("package", type=Path, help="output package or new folder for --bundle")
    parser.add_argument("--bundle", action="store_true", help="create a package and its inventory in a new folder")
    args = parser.parse_args()
    try:
        importer = import_bundle if args.bundle else import_disc
        tracks = importer(args.gdi, args.package)
    except (OSError, ValueError) as exc:
        parser.exit(1, f"{exc}\n")
    print(f"Imported {tracks} tracks into {args.package.name}.")
    if args.bundle:
        print("Saved game.mtgdisc and its verification record. Keep these files together.")


if __name__ == "__main__":
    main()
