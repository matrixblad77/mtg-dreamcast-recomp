"""Export, check or build local English v1.2 dialogue and menu text."""

import argparse
from dataclasses import dataclass
from hashlib import sha256
import os
from pathlib import Path
import re
import sys
from tempfile import NamedTemporaryFile


LINE = re.compile(r"[ .,!?`'A-Za-z0-9]+")
OPTION_LINE = re.compile(r"[ A-Za-z0-9.,!?'&/():-]+")
QUEST_SHA256 = "b56f89daae6932b9e7d882aedfa820df39147526b41e464a1b38f715871d8f56"
DECK_SHA256 = "763521e517843fde1c415d12ca89dcd034975f5f0c548a243669b1f145e4e623"
DUEL_SHA256 = "665aa7ba7f81fcceb253836ea807a8c220ecf08e45a74959f5b820798d80346a"
MODULE_HASHES = {"QUEST.BIN": QUEST_SHA256, "DECK.BIN": DECK_SHA256, "DUEL.BIN": DUEL_SHA256}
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
INTRO_FIELDS = {
    "greeting.1": Field(0x1442C, 20),
    "greeting.2": Field(0x14441, 18),
    "explanation.1": Field(0x14458, 26),
    "explanation.2": Field(0x14473, 24),
    "explanation.3": Field(0x1448C, 19),
    "invitation.1": Field(0x147EE, 8),  # Leave the preceding two-byte glyph intact.
    "invitation.2": Field(0x147F7, 18),
}
FIELDS = {
    **INTRO_FIELDS,
    "invitation.yes": Field(0x1480C, 5),
    "invitation.no": Field(0x14817, 5),
    "deck.question": Field(0x14820, 28),
    "deck.start": Field(0x14842, 9),  # Preserve the leading glyph and the wait command.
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
WORLD_MAP_FIELDS = {
    "area.return": Field(0x148B4, 14),
    "area.visit": Field(0x148C4, 18),
    "area.enter": MISSION_FIELDS["area.enter"],
    "choice.yes": Field(0x14895, 5),  # Keep the choice markers, slash and separator spacing.
    "choice.no": Field(0x148A0, 7),
}
MISSION_TABLES = {
    "map": ("world-map.tsv", WORLD_MAP_FIELDS),
    "vestas": (MISSION_FILENAME, MISSION_FIELDS),
    "harkoon": ("mission-harkoon.tsv", HARKOON_FIELDS),
    "yeluk": ("mission-yeluk.tsv", YELUK_FIELDS),
}
DECK_FIELDS = {
    "register.question.1": Field(0x84BC, 31),
    "register.question.2": Field(0x84DC, 32),
    "rename.help.1": Field(0x85C4, 14),
    "rename.help.2": Field(0x85D3, 15),
    "rename.finish": Field(0x8654, 28),
    "delete.question.1": Field(0x8560, 25),
    "delete.question.2": Field(0x857A, 28),
    "exit.question": Field(0x83C0, 28),
}
# The turn-order buttons are artwork. These fields are drawn from plain text.
MULLIGAN_FIELD = Field(0x49314, 18)
DUEL_OPENING_INITIAL_FIELDS = {
    "mulligan.question": MULLIGAN_FIELD,
    "main-phase.pass": Field(0x4AD1C, 4),  # Preserve the phase substitution and button glyph.
    "main-phase.first": Field(0x4ACF2, 10),  # Preserve the leading dash and space.
    "main-phase.hand": Field(0x4AD34, 10),
    "skip.next-turn": Field(0x49562, 24),
    "skip.opponent-end": Field(0x4957D, 28),
    "skip.stack": Field(0x4959C, 25),
}
DUEL_OPENING_PHASE_FIELDS = {
    **DUEL_OPENING_INITIAL_FIELDS,
    "main-phase.second": Field(0x4AD02, 10),  # Preserve the leading dash and space.
    "phase.step": Field(0x4AD10, 11),  # Shared by combat, end phase, and other steps.
}
DUEL_OPENING_COMMAND_FIELDS = {
    **DUEL_OPENING_PHASE_FIELDS,
    "command.field": Field(0x4AD64, 8),
    "command.resign": Field(0x4AD7C, 8),
}
DUEL_OPENING_FIELDS = {
    **DUEL_OPENING_COMMAND_FIELDS,
    "draw.resolve": Field(0x4AD88, 14),
    "command.resign-confirm": Field(0x48F10, 14),
}
LEGACY_DECK_ROWS = ("delete.question.1", "delete.question.2", "exit.question")


def validate(text, field, options=False):
    allowed = OPTION_LINE if options else LINE
    if (len(text) > field.width or not allowed.fullmatch(text)
            or text.startswith(" ") or text.endswith(" ")):
        raise ValueError(f"Use 1â€“{field.width} English-font characters without control codes or outer spaces.")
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


def read_module(disc, tools, module="QUEST.BIN"):
    if not (tools / "dcdisc" / "mtgdisc.py").is_file():
        raise ValueError("Point --dcdisc at the project's Dreamcomp engine/tools/dcdisc folder with MTG import support.")
    sys.path.insert(0, str(tools.resolve()))
    from dcdisc.image import open_image
    from dcdisc.iso9660 import Iso9660

    with open_image(str(disc)) as image:
        data = Iso9660(image).read_path(f"MODULE/{module}")
    expected = MODULE_HASHES[module]
    if sha256(data).hexdigest() != expected:
        raise ValueError(f"The imported {module} does not match the verified English v1.2 revision.")
    return data


def read_quest(disc, tools):
    return read_module(disc, tools)


def table_for(options=False, mission=None, deck=False, opening=False):
    if opening:
        return "duel-opening.tsv", DUEL_OPENING_FIELDS
    if deck:
        return "deck-building.tsv", DECK_FIELDS
    if mission:
        return MISSION_TABLES[mission]
    if options:
        return OPTIONS_FILENAME, OPTIONS_FIELDS
    return BULK_FILENAME, FIELDS


def read_bulk(profile, options=False, mission=None, deck=False, opening=False):
    filename, fields = table_for(options, mission, deck, opening)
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
            edits[field] = validate(text, field, options or mission or deck or opening)
        except ValueError as error:
            raise ValueError(f"Row {number} ({line_id}): {error}") from error
    legacy_deck = deck and edits.keys() == {fields[row] for row in LEGACY_DECK_ROWS}
    legacy_training = fields is FIELDS and edits.keys() == set(INTRO_FIELDS.values())
    legacy_opening = opening and (
        edits.keys() == {MULLIGAN_FIELD}
        or edits.keys() == set(DUEL_OPENING_INITIAL_FIELDS.values())
        or edits.keys() == set(DUEL_OPENING_PHASE_FIELDS.values())
        or edits.keys() == set(DUEL_OPENING_COMMAND_FIELDS.values())
        or edits.keys() == {f for key, f in DUEL_OPENING_FIELDS.items() if key != "command.resign-confirm"}
    )
    if len(edits) != len(fields) and not (legacy_deck or legacy_training or legacy_opening):
        missing = [line_id for line_id, field in fields.items() if field not in edits]
        raise ValueError("Missing text rows: " + ", ".join(missing))
    return edits


def read_profile(profile, bulk, options=False, mission=None, deck=False, opening=False):
    if deck or opening:
        return read_bulk(profile, deck=deck, opening=opening)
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


def module_for(deck, opening):
    if opening:
        return "DUEL.BIN"
    if deck:
        return "DECK.BIN"
    return "QUEST.BIN"


def build_mod(profile, disc, tools, edits, options=False, bulk=False, mission=None, deck=False, opening=False):
    module = module_for(deck, opening)
    original = read_module(disc, tools, module)
    modules = profile / "mods" / "training-dialogue" / "MODULE"
    modules.mkdir(parents=True, exist_ok=True)
    target = modules / module
    lock = profile / ".quest-text-build.lock"
    with lock.open("x"):
        pass
    try:
        patched = bytearray(target.read_bytes()) if target.is_file() else bytearray(original)
        baseline = patched.copy()
        if opening or deck:
            fields = (DUEL_OPENING_FIELDS if opening else DECK_FIELDS).values()
        else:
            fields = list(FIELDS.values()) + list(OPTIONS_FIELDS.values())
            for _, mission_fields in MISSION_TABLES.values():
                fields.extend(mission_fields.values())
        if len(baseline) != len(original):
            raise ValueError("The existing replacement has a different size. Move it before rebuilding.")
        for field in fields:
            baseline[field.span] = original[field.span]
        if baseline != original:
            raise ValueError("The generated mod folder already contains other edits. Move that mod before rebuilding.")
        if module == "QUEST.BIN" and (not (options or mission) or bulk):
            for field in INTRO_FIELDS.values():
                patched[field.span] = original[field.span]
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


def export_profile(profile, disc, tools, bulk, line, options=False, mission=None, deck=False, opening=False):
    original = read_module(disc, tools, module_for(deck, opening))
    if bulk or options or mission or deck or opening:
        filename, fields = table_for(options, mission, deck, opening)
        path = profile / filename
        rows = [BULK_HEADER]
        for line_id, field in fields.items():
            text = validate(original[field.span].decode("ascii").rstrip(" "), field, options or mission or deck or opening)
            rows.append(f"{line_id}\t{field.width}\t{text}")
        contents = "\n".join(rows) + "\n"
    else:
        path = profile / f"training-{line}.txt"
        field = FIELDS[SINGLE_FIELDS[line]]
        contents = validate(original[field.span].decode("ascii").rstrip(" "), field) + "\n"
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
            mode.add_argument("--bulk", action="store_true", help="export the Training dialogue and setup prompts as TSV")
            mode.add_argument("--options", action="store_true", help="export original Options text as TSV")
            mode.add_argument("--mission", nargs="?", const="vestas", choices=MISSION_TABLES,
                              help="export a mission or world map table (default: vestas)")
            mode.add_argument("--deck", action="store_true", help="export the Deck Building TSV")
            mode.add_argument("--opening", action="store_true", help="export the duel opening TSV")
        else:
            command.add_argument("--bulk", action="store_true", help="build from the TSV instead of the single-line files")
            command.add_argument("--options", action="store_true", help="include the original Options TSV")
            command.add_argument("--mission", nargs="?", const="vestas", choices=MISSION_TABLES,
                                 help="include a mission or world map table (default: vestas)")
            command.add_argument("--deck", action="store_true", help="build the Deck Building TSV")
            command.add_argument("--opening", action="store_true", help="build the duel opening TSV")
    check = commands.add_parser("check", help="verify the edited lines without opening the game data")
    check.add_argument("profile", type=Path)
    check.add_argument("--bulk", action="store_true", help="validate the Training TSV")
    check.add_argument("--options", action="store_true", help="validate the original Options TSV")
    check.add_argument("--mission", nargs="?", const="vestas", choices=MISSION_TABLES,
                       help="validate a mission or world map table (default: vestas)")
    check.add_argument("--deck", action="store_true", help="validate the Deck Building TSV")
    check.add_argument("--opening", action="store_true", help="validate the duel opening TSV")
    args = parser.parse_args()
    if args.opening and (args.bulk or args.options or args.mission or args.deck):
        parser.error("Use --opening separately from the other text table flags.")
    if args.deck and (args.bulk or args.options or args.mission):
        parser.error("Use --deck separately from the Training, Options and mission table flags.")
    try:
        if args.command == "export":
            try:
                path = export_profile(args.profile, args.imported_disc, args.dcdisc, args.bulk, args.line, args.options, args.mission, args.deck, args.opening)
            except FileExistsError:
                parser.exit(1, "The exported file already exists. Your edit was kept.\n")
            print(f"Exported local text to {path}")
        elif args.command == "check":
            edits = read_profile(args.profile, args.bulk, args.options, args.mission, args.deck, args.opening)
            print(f"Verified {len(edits)} text row(s) in {args.profile}")
        else:
            edits = read_profile(args.profile, args.bulk, args.options, args.mission, args.deck, args.opening)
            target = build_mod(args.profile, args.imported_disc, args.dcdisc, edits, args.options, args.bulk, args.mission, args.deck, args.opening)
            print(f"Built the local text mod at {target.parent.parent}")
    except (OSError, ValueError) as error:
        parser.exit(1, f"Local text: {error}\n")


if __name__ == "__main__":
    main()
