"""Export and validate the English v1.2 starter deck label file."""

import argparse
from pathlib import Path
import re


HEADER = "mtg-starter-deck-labels\t1"
FILENAME = "starter-deck-labels.tsv"
MAX_BYTES = 512
LABEL = re.compile(r"[A-Za-z](?:[A-Za-z ]{0,3}[A-Za-z])?")
DEFAULT_ROW = re.compile(r'MTG_STARTER_LABEL\(([a-z]+), 0x[0-9a-f]{2}, "([A-Za-z]+)"\)')


def defaults():
    source = Path(__file__).resolve().parents[1] / "src/mtg_starter_deck_labels.inc"
    labels = {}
    for line in source.read_text(encoding="ascii").splitlines():
        row = DEFAULT_ROW.fullmatch(line)
        if not row or row[1] in labels or not LABEL.fullmatch(row[2]):
            raise ValueError("Invalid built-in starter label table.")
        labels[row[1]] = row[2]
    if len(labels) != 5:
        raise ValueError("Expected five built-in starter labels.")
    return labels


def check(path, expected):
    with path.open("rb") as file:
        raw = file.read(MAX_BYTES + 1)
    if len(raw) > MAX_BYTES:
        raise ValueError(f"The label file exceeds {MAX_BYTES} bytes.")
    lines = raw.decode("utf-8-sig").split("\n")
    if lines[-1] == "":
        lines.pop()
    lines = [line.removesuffix("\r") for line in lines]
    if not lines or lines[0] != HEADER:
        raise ValueError("Keep the first line of the exported table unchanged.")

    seen = set()
    for number, line in enumerate(lines[1:], 2):
        key, tab, label = line.partition("\t")
        if not tab or key not in expected or key in seen:
            raise ValueError(f"Line {number} needs one existing ID, a tab, and one label.")
        if not LABEL.fullmatch(label):
            raise ValueError(f"Line {number} needs 1–5 ASCII letters or internal spaces.")
        seen.add(key)
    if missing := expected.keys() - seen:
        raise ValueError("Missing IDs: " + ", ".join(sorted(missing)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("export", "check"))
    parser.add_argument("profile", type=Path, help="Existing profile folder containing settings.ini")
    args = parser.parse_args()
    path = args.profile / FILENAME
    try:
        labels = defaults()
        if args.action == "export":
            with path.open("x", encoding="utf-8", newline="\n") as file:
                file.write(HEADER + "\n" + "".join(f"{key}\t{text}\n" for key, text in labels.items()))
            print(f"Exported {len(labels)} starter deck labels to {path}")
        else:
            check(path, labels)
            print(f"Verified {len(labels)} starter deck labels in {path}")
    except FileExistsError:
        parser.exit(1, f"Already exists: {path}. Your edits were kept.\n")
    except (OSError, ValueError) as error:
        parser.exit(1, f"Starter deck labels: {error}\n")


if __name__ == "__main__":
    main()
