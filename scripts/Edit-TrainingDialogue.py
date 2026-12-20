"""Export, check or build local replacements for verified Training dialogue lines."""

import argparse
from hashlib import sha256
import os
from pathlib import Path
import re
import sys
from tempfile import NamedTemporaryFile


WIDTH = 18
MAX_BYTES = 3 + WIDTH + 2  # UTF-8 BOM, text and CRLF.
LINE = re.compile(r"[ .,!?'A-Za-z0-9]{1,18}")
QUEST_SHA256 = "b56f89daae6932b9e7d882aedfa820df39147526b41e464a1b38f715871d8f56"
FIELDS = {
    "invitation": ("training-invitation.txt", 0x147F7),
    "greeting": ("training-greeting.txt", 0x14441),
}


def validate(text):
    if not LINE.fullmatch(text) or text.startswith(" ") or text.endswith(" "):
        raise ValueError("Keep one line of 1–18 characters. Use ASCII letters, numbers, internal spaces or . , ! ? '")
    return text


def read_edited(path):
    with path.open("rb") as file:
        raw = file.read(MAX_BYTES + 1)
    if len(raw) > MAX_BYTES:
        raise ValueError("The dialogue file is too large for the verified field.")
    text = raw.decode("utf-8-sig")
    if text.endswith("\n"):
        text = text.removesuffix("\n").removesuffix("\r")
    return validate(text)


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


def read_profile(profile):
    edits = {}
    for filename, offset in FIELDS.values():
        try:
            edits[offset] = read_edited(profile / filename)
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
    for offset, text in edits.items():
        patched[offset:offset + WIDTH] = text.encode("ascii").ljust(WIDTH, b" ")
    modules = profile / "mods" / "training-dialogue" / "MODULE"
    modules.mkdir(parents=True, exist_ok=True)
    target = modules / "QUEST.BIN"
    if target.exists():
        previous = bytearray(target.read_bytes())
        original_size = len(previous)
        for _, offset in FIELDS.values():
            previous[offset:offset + WIDTH] = quest[offset:offset + WIDTH]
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
            command.add_argument("--line", choices=FIELDS, default="invitation")
    check = commands.add_parser("check", help="verify the edited lines without opening the game data")
    check.add_argument("profile", type=Path)
    args = parser.parse_args()
    try:
        if args.command == "export":
            filename, offset = FIELDS[args.line]
            path = args.profile / filename
            quest = read_quest(args.imported_disc, args.dcdisc)
            text = validate(quest[offset:offset + WIDTH].decode("ascii").rstrip(" "))
            try:
                with path.open("x", encoding="utf-8", newline="\n") as file:
                    file.write(text + "\n")
            except FileExistsError:
                parser.exit(1, f"Already exists: {path}. Your edit was kept.\n")
            print(f"Exported the Training {args.line} line to {path}")
        elif args.command == "check":
            edits = read_profile(args.profile)
            print(f"Verified {len(edits)} Training dialogue line(s) in {args.profile}")
        else:
            edits = read_profile(args.profile)
            target = build_mod(args.profile, args.imported_disc, args.dcdisc, edits)
            print(f"Built the local Training dialogue mod at {target.parent.parent}")
    except (OSError, ValueError) as error:
        parser.exit(1, f"Training dialogue: {error}\n")


if __name__ == "__main__":
    main()
