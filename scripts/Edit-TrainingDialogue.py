"""Export, check or build local English v1.2 Training and Options text."""

import argparse
from dataclasses import dataclass
from hashlib import sha256
import os
from pathlib import Path
import re
import sys
from tempfile import NamedTemporaryFile


LINE = re.compile(r"[ .,!?'A-Za-z0-9]+")
OPTION_LINE = re.compile(r"[ A-Za-z0-9.,!?'&/():-]+")
QUEST_SHA256 = "b56f89daae6932b9e7d882aedfa820df39147526b41e464a1b38f715871d8f56"
BULK_FILENAME = "training-dialogue.tsv"
OPTIONS_FILENAME = "original-options.tsv"
MISSION_FILENAME = "mission-vestas.tsv"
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
OPTIONS_FIELDS = {
    "entry.title": Field(0x1408A, 32),
    "entry.subtitle": Field(0x140AB, 30),
    "intro.1": Field(0x144A4, 24),
    "intro.2": Field(0x144BD, 22),
    "intro.3": Field(0x144D4, 12),  # Preserve the wait command and trailing spaces.
    "audio.label": Field(0x13F2E, 12),
    "audio.mono": Field(0x13F3D, 7),
    "audio.stereo": Field(0x13F4A, 7),
    "audio.help.1": Field(0x140EE, 20),
    "audio.help.2": Field(0x14103, 22),
    "effects.label": Field(0x13F56, 12),
    "effects.off": Field(0x13F65, 6),
    "effects.on": Field(0x13F70, 5),
    "effects.help.1": Field(0x14156, 22),
    "effects.help.2": Field(0x1416D, 26),
    "music.label": Field(0x13F7A, 14),
    "music.off": Field(0x13F8B, 6),
    "music.on": Field(0x13F96, 5),
    "music.help.1": Field(0x1418A, 18),
    "music.help.2": Field(0x1419D, 26),
    "test.label": Field(0x13FA4, 14),
    "test.help.1": Field(0x1411E, 24),
    "test.help.2": Field(0x14137, 28),
}
MISSION_FIELDS = {
    "area.enter": Field(0x148D8, 18),
    "vestas.briefing.1": Field(0x128EC, 26),
    "vestas.briefing.2": Field(0x1290C, 23),
    "vestas.briefing.3": Field(0x12929, 11),
    "vestas.briefing.4": Field(0x1293A, 28),
}
HARKOON_FIELDS = {
    "mission.first_opponent": Field(0x139EE, 6),
    "mission.second_opponent": Field(0x139F9, 6),
    "mission.retreat": Field(0x13A04, 12),
    "mission.confirm_selected": Field(0x13A16, 18),
}
YELUK_FIELDS = {
    "area.enter": MISSION_FIELDS["area.enter"],
    "yeluk.welcome.1": Field(0x127C2, 12),
    "yeluk.welcome.2": Field(0x127D4, 29),
    "yeluk.welcome.3": Field(0x127F7, 43),
    "yeluk.challenge.1": Field(0x12824, 20),
    "yeluk.challenge.2": Field(0x1283E, 22),
    "yeluk.challenge.3": Field(0x1285A, 28),
}
MISSION_TABLES = {
    "vestas": (MISSION_FILENAME, MISSION_FIELDS),
    "harkoon": ("mission-harkoon.tsv", HARKOON_FIELDS),
    "yeluk": ("mission-yeluk.tsv", YELUK_FIELDS),
}


def validate(text, field, options=False):
    allowed = OPTION_LINE if options else LINE
    if (len(text) > field.width or not allowed.fullmatch(text)
            or text.startswith(" ") or text.endswith(" ")):
        raise ValueError(f"Use 1–{field.width} English-font characters without control codes or outer spaces.")
    return text


def read_text(path, limit):
    with path.open("rb") as file:
        raw = file.read(limit + 1)
    if len(raw) > limit:
        raise ValueError("The text file is too large for its supported fields.")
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


def table_for(options=False, mission=None):
    if mission:
        return MISSION_TABLES[mission]
    if options:
        return OPTIONS_FILENAME, OPTIONS_FIELDS
    return BULK_FILENAME, FIELDS


def read_bulk(profile, options=False, mission=None):
    filename, fields = table_for(options, mission)
    rows = read_text(profile / filename, 4096 if options else BULK_MAX_BYTES).splitlines()
    if not rows or rows[0] != BULK_HEADER:
        raise ValueError("Keep the TSV header from the export unchanged.")
    edits = {}
    for number, row in enumerate(rows[1:], 2):
        cells = row.split("\t")
        if len(cells) != 3:
            raise ValueError(f"Row {number}: keep the three tab-separated columns.")
        line_id, width, text = cells
        field = fields.get(line_id)
        if field is None or field in edits or width != str(field.width):
            raise ValueError(f"Row {number}: the ID or maximum byte count changed, or the ID is repeated.")
        try:
            edits[field] = validate(text, field, options or mission)
        except ValueError as error:
            raise ValueError(f"Row {number} ({line_id}): {error}") from error
    if len(edits) != len(fields):
        missing = [line_id for line_id, field in fields.items() if field not in edits]
        raise ValueError("Missing text rows: " + ", ".join(missing))
    return edits


def read_profile(profile, bulk, options=False, mission=None):
    if options or mission:
        edits = read_bulk(profile, options=True) if options else {}
        if mission:
            edits.update(read_bulk(profile, mission=mission))
        if bulk:
            edits.update(read_bulk(profile))
        return edits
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


def build_mod(profile, disc, tools, edits, options=False, bulk=False, mission=None):
    quest = read_quest(disc, tools)
    modules = profile / "mods" / "training-dialogue" / "MODULE"
    modules.mkdir(parents=True, exist_ok=True)
    target = modules / "QUEST.BIN"
    lock = profile / ".quest-text-build.lock"
    with lock.open("x"):
        pass
    try:
        patched = bytearray(target.read_bytes()) if target.is_file() else bytearray(quest)
        baseline = patched.copy()
        fields = list(FIELDS.values()) + list(OPTIONS_FIELDS.values())
        for _, mission_fields in MISSION_TABLES.values():
            fields.extend(mission_fields.values())
        if len(baseline) != len(quest):
            raise ValueError("The existing replacement has a different size. Move it before rebuilding.")
        for field in fields:
            baseline[field.span] = quest[field.span]
        if baseline != quest:
            raise ValueError("The generated mod folder already contains other edits. Move that mod before rebuilding.")
        if not (options or mission) or bulk:
            for field in FIELDS.values():
                patched[field.span] = quest[field.span]
        for field, text in edits.items():
            patched[field.span] = text.encode("ascii").ljust(field.width, b" ")
        pending = None
        try:
            with NamedTemporaryFile(dir=modules, delete=False) as file:
                pending = Path(file.name)
                file.write(patched)
            os.replace(pending, target)
        finally:
            if pending is not None:
                pending.unlink(missing_ok=True)
    finally:
        lock.unlink(missing_ok=True)
    return target


def export_profile(profile, disc, tools, bulk, line, options=False, mission=None):
    quest = read_quest(disc, tools)
    if bulk or options or mission:
        filename, fields = table_for(options, mission)
        path = profile / filename
        rows = [BULK_HEADER]
        for line_id, field in fields.items():
            text = validate(quest[field.span].decode("ascii").rstrip(" "), field, options or mission)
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
            mode.add_argument("--options", action="store_true", help="export original Options text as TSV")
            mode.add_argument("--mission", nargs="?", const="vestas", choices=MISSION_TABLES,
                              help="export a mission table (default: vestas)")
        else:
            command.add_argument("--bulk", action="store_true", help="build from the TSV instead of the single-line files")
            command.add_argument("--options", action="store_true", help="include the original Options TSV")
            command.add_argument("--mission", nargs="?", const="vestas", choices=MISSION_TABLES,
                                 help="include a mission table (default: vestas)")
    check = commands.add_parser("check", help="verify the edited lines without opening the game data")
    check.add_argument("profile", type=Path)
    check.add_argument("--bulk", action="store_true", help="validate the seven-row TSV")
    check.add_argument("--options", action="store_true", help="validate the original Options TSV")
    check.add_argument("--mission", nargs="?", const="vestas", choices=MISSION_TABLES,
                       help="validate a mission table (default: vestas)")
    args = parser.parse_args()
    try:
        if args.command == "export":
            try:
                path = export_profile(args.profile, args.imported_disc, args.dcdisc, args.bulk, args.line, args.options, args.mission)
            except FileExistsError:
                parser.exit(1, "The exported file already exists. Your edit was kept.\n")
            print(f"Exported local text to {path}")
        elif args.command == "check":
            edits = read_profile(args.profile, args.bulk, args.options, args.mission)
            print(f"Verified {len(edits)} text row(s) in {args.profile}")
        else:
            edits = read_profile(args.profile, args.bulk, args.options, args.mission)
            target = build_mod(args.profile, args.imported_disc, args.dcdisc, edits, args.options, args.bulk, args.mission)
            print(f"Built the local text mod at {target.parent.parent}")
    except (OSError, ValueError) as error:
        parser.exit(1, f"Local text: {error}\n")


if __name__ == "__main__":
    main()
