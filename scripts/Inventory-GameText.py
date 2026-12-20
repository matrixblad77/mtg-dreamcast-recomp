"""Index likely text and image sources in a local English v1.2 import."""

import argparse
from collections import Counter
import csv
from pathlib import Path, PurePosixPath
import re
import sys


CONTROL = re.compile(rb"%(?:[0-9]+W|[lCpks!])")
FIELD = re.compile(rb"(?<=\x00)[ -~\n]{8,700}(?=\x00)")
WORD = re.compile(rb"[A-Za-z]{2,}")
IMAGE_SUFFIXES = {".PVR", ".PVP", ".TIM", ".BMP", ".PNG"}


def source_type(path):
    suffix = PurePosixPath(path).suffix
    if path == "/1ST_READ.BIN" or path.startswith("/MODULE/") and suffix == ".BIN":
        return "executable or module"
    if suffix in IMAGE_SUFFIXES:
        return "image or palette"
    if suffix in {".TXT", ".CSV", ".TSV"}:
        return "text or data table"
    if suffix == ".SFD":
        return "video"
    return "other"


def scan(fs, folder):
    counts = Counter()
    with (folder / "sources.tsv").open("x", encoding="utf-8", newline="") as sources, (
        folder / "candidate-fields.tsv"
    ).open("x", encoding="utf-8", newline="") as candidates:
        source_rows = csv.writer(sources, delimiter="\t")
        field_rows = csv.writer(candidates, delimiter="\t")
        source_rows.writerow(("path", "size", "source_type", "timed_or_tagged_candidates"))
        field_rows.writerow(("path", "offset_hex", "width_bytes", "timed_breaks", "status"))
        for entry in fs.files():
            path = entry.path.upper()
            kind = source_type(path)
            counts[kind] += 1
            count = 0
            if kind == "executable or module":
                for match in FIELD.finditer(fs.read(entry)):
                    data = match.group()
                    markers = CONTROL.findall(data)
                    if not markers or not WORD.search(CONTROL.sub(b"", data)):
                        continue
                    field_rows.writerow((path, hex(match.start()), len(data),
                                         sum(marker.endswith(b"W") for marker in markers),
                                         "needs scene confirmation"))
                    count += 1
            source_rows.writerow((path, entry.size, kind, count))
            counts["candidate fields"] += count
    return counts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("imported_disc", type=Path)
    parser.add_argument("dcdisc", type=Path, help="Dreamcomp engine/tools/dcdisc")
    parser.add_argument("output", type=Path, help="new local folder for the index")
    args = parser.parse_args()
    try:
        sys.path.insert(0, str(args.dcdisc.resolve()))
        from dcdisc.image import open_image
        from dcdisc.iso9660 import Iso9660

        with open_image(args.imported_disc) as disc:
            fs = Iso9660(disc)
            args.output.mkdir(parents=True)
            counts = scan(fs, args.output)
    except (ImportError, OSError, ValueError) as error:
        parser.exit(1, f"Local inventory: {error}\n")
    for kind, count in sorted(counts.items()):
        print(f"{kind}: {count}")


if __name__ == "__main__":
    main()
