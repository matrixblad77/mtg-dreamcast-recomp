"""Add the Builder helper to an already qualified Windows package."""

import argparse
import shutil
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo


def bundle(baseline: Path, output: Path) -> None:
    helper = Path(__file__).with_name("MTG-Open-Builder.cmd")
    with ZipFile(baseline) as package:
        names = package.namelist()
        if len(names) != len(set(names)):
            raise ValueError("The baseline contains duplicate ZIP entries.")
        if {"MTG-Player.exe", "recomplauncher.json"} - set(names):
            raise ValueError("Expected the Windows player and launcher manifest at the ZIP root.")
        if any(Path(name).name.lower() == helper.name.lower() for name in names):
            raise ValueError("The baseline already contains a Builder helper.")

    with baseline.open("rb") as source, output.open("xb") as destination:
        shutil.copyfileobj(source, destination)
    with ZipFile(output, "a", allowZip64=True) as package:
        entry = ZipInfo(helper.name)
        package.writestr(entry, helper.read_bytes(), compress_type=ZIP_DEFLATED)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    bundle(args.baseline, args.output)
