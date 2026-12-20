"""Export, check or build local replacements for verified Training dialogue lines."""

import argparse
from dataclasses import dataclass
from hashlib import sha256
import os
from pathlib import Path
import re
import sys
from tempfile import NamedTemporaryFile


LINE = re.compile(r"[ .,!?'A-Za-z0-9]+")
QUEST_SHA256 = "b56f89daae6932b9e7d882aedfa820df39147526b41e464a1b38f715871d8f56"
BULK_FILENAME = "training-dialogue.tsv"
BULK_HEADER = "line_id\tmax_bytes\ttext"
BULK_MAX_BYTES = 1024


@dataclass(frozen=True)
class Field:
    offset: int
    width: int

    @property
    def span(self):
        return slice(self.offset, self.offset + self.width)


# Text payloads only. Keep the guest's line breaks, format commands, and choices.
FIELDS = {
    "greeting.1": Field(0x1442C, 20),
    "greeting.2": Field(0x14441, 18),
    "explanation.1": Field(0x14458, 26),
    "explanation.2": Field(0x14473, 24),
    "explanation.3": Field(0x1448C, 19),
    "invitation.1": Field(0x147EE, 8),  # Leave the preceding two-byte glyph intact.
    "invitation.2": Field(0x147F7, 18),
}
SINGLE_FIELDS = {"invitation": "invitation.2", "greeting": "greeting.2"}


def validate(text, field):
    if (len(text) > field.width or not LINE.fullmatch(text)
            or text.startswith(" ") or text.endswith(" ")):
        raise ValueError(f"Use 1–{field.width} ASCII letters, digits, internal spaces or . , ! ? '")
    return text


def read_text(path, limit):
    with path.open("rb") as file:
        raw = file.read(limit + 1)
    if len(raw) > limit:
        raise ValueError("The dialogue file is too large for its verified fields.")
    return raw.decode("utf-8-sig")


def read_edited(path, field):
    text = read_text(path, 3 + field.width + 2)  # UTF-8 BOM, payload and CRLF.
    if text.endswith("\n"):
        text = text.removesuffix("\n").removesuffix("\r")
    return validate(text, field)


def read_quest(disc, tools):
    if not (tools / "dcdisc" / "mtgdisc.py").is_file():
        raise ValueError("Point --dcdisc at the project's Dreamcomp engine/tools/dcdisc folder with MTG import support.")
    sys.path.insert(0, str(tools.resolve()))
    from dcdisc.image import open_image
    from dcdisc.iso9660 import Iso9660

    with open_image(str(disc)) as image:
        quest = Iso9660(image).read_path("MODULE/QUEST.BIN")
    if sha256(quest).hexdigest() != QUEST_SHA256:
        raise ValueError("The imported QUEST module does not match the verified English v1.2 revision.")
    return quest


def read_bulk(profile):
    rows = [row.removesuffix("\r") for row in read_text(profile / BULK_FILENAME, BULK_MAX_BYTES).removesuffix("\n").split("\n")]
    if rows[0] != BULK_HEADER:
        raise ValueError("Keep the TSV header from the export unchanged.")
    edits = {}
    for number, row in enumerate(rows[1:], 2):
        cells = row.split("\t")
        if len(cells) != 3:
            raise ValueError(f"Row {number}: keep the three tab-separated columns.")
        line_id, width, text = cells
        field = FIELDS.get(line_id)
        if field is None or field in edits or width != str(field.width):
            raise ValueError(f"Row {number}: the ID or maximum byte count changed, or the ID is repeated.")
        try:
            edits[field] = validate(text, field)
        except ValueError as error:
            raise ValueError(f"Row {number} ({line_id}): {error}") from error
    if len(edits) != len(FIELDS):
        missing = [line_id for line_id, field in FIELDS.items() if field not in edits]
        raise ValueError("Missing dialogue rows: " + ", ".join(missing))
    return edits


def read_profile(profile, bulk):
    if bulk:
        return read_bulk(profile)
    edits = {}
    for name, line_id in SINGLE_FIELDS.items():
        filename = f"training-{name}.txt"
        field = FIELDS[line_id]
        try:
            edits[field] = read_edited(profile / filename, field)
        except FileNotFoundError:
            continue
        except (OSError, ValueError) as error:
            raise ValueError(f"{filename}: {error}") from error
    if not edits:
        raise ValueError("Export a Training line into this profile before checking or building.")
    return edits


def build_mod(profile, disc, tools, edits):
    quest = read_quest(disc, tools)
    patched = bytearray(quest)
    for field, text in edits.items():
        patched[field.span] = text.encode("ascii").ljust(field.width, b" ")
    modules = profile / "mods" / "training-dialogue" / "MODULE"
    modules.mkdir(parents=True, exist_ok=True)
    target = modules / "QUEST.BIN"
    if target.exists():
        previous = bytearray(target.read_bytes())
        original_size = len(previous)
        for field in FIELDS.values():
            previous[field.span] = quest[field.span]
        if original_size != len(quest) or previous != quest:
            raise ValueError("The generated mod folder already contains other edits. Move that mod before rebuilding.")
    with NamedTemporaryFile(dir=modules, delete=False) as file:
        pending = Path(file.name)
        try:
            file.write(patched)
        except OSError:
            file.close()
            pending.unlink(missing_ok=True)
            raise
    try:
        os.replace(pending, target)
    finally:
        pending.unlink(missing_ok=True)
    return target


def export_profile(profile, disc, tools, bulk, line):
    quest = read_quest(disc, tools)
    if bulk:
        path = profile / BULK_FILENAME
        rows = [BULK_HEADER]
        for line_id, field in FIELDS.items():
            text = validate(quest[field.span].decode("ascii").rstrip(" "), field)
            rows.append(f"{line_id}\t{field.width}\t{text}")
        contents = "\n".join(rows) + "\n"
    else:
        path = profile / f"training-{line}.txt"
        field = FIELDS[SINGLE_FIELDS[line]]
        contents = validate(quest[field.span].decode("ascii").rstrip(" "), field) + "\n"
    with path.open("x", encoding="utf-8", newline="\n") as file:
        file.write(contents)
    return path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    for action, help_text in (
        ("export", "read the original line locally and create the editable file"),
        ("build", "create or update the local Dreamcomp replacement from the edited line"),
    ):
        command = commands.add_parser(action, help=help_text)
        command.add_argument("profile", type=Path)
        command.add_argument("--imported-disc", type=Path, required=True)
        command.add_argument("--dcdisc", type=Path, required=True)
        if action == "export":
            mode = command.add_mutually_exclusive_group()
            mode.add_argument("--line", choices=SINGLE_FIELDS, default="invitation")
            mode.add_argument("--bulk", action="store_true", help="export all seven dialogue lines as TSV")
        else:
            command.add_argument("--bulk", action="store_true", help="build from the TSV instead of the single-line files")
    check = commands.add_parser("check", help="verify the edited lines without opening the game data")
    check.add_argument("profile", type=Path)
    check.add_argument("--bulk", action="store_true", help="validate the seven-row TSV")
    args = parser.parse_args()
    try:
        if args.command == "export":
            try:
                path = export_profile(args.profile, args.imported_disc, args.dcdisc, args.bulk, args.line)
            except FileExistsError:
                parser.exit(1, "The exported file already exists. Your edit was kept.\n")
            print(f"Exported Training dialogue to {path}")
        elif args.command == "check":
            edits = read_profile(args.profile, args.bulk)
            print(f"Verified {len(edits)} Training dialogue line(s) in {args.profile}")
        else:
            edits = read_profile(args.profile, args.bulk)
            target = build_mod(args.profile, args.imported_disc, args.dcdisc, edits)
            print(f"Built the local Training dialogue mod at {target.parent.parent}")
    except (OSError, ValueError) as error:
        parser.exit(1, f"Training dialogue: {error}\n")


if __name__ == "__main__":
    main()
