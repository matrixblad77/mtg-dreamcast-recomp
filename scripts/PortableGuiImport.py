"""Private first-run frontend for the existing portable importer."""
from pathlib import Path
import shutil
import sys
import tempfile

from gdi_import_inventory import MAX_DESCRIPTOR_BYTES, TRACK_LINE, local_track
from import_gdi import import_bundle
from verify_imported_disc import verify_package
from runpy import run_path

verify_boot = run_path(str(Path(__file__).with_name('Verify-AlphaGdi.py')))["main"]


def seed_mouse_settings(profile):
    # Exclusive creation preserves a settings file created by another setup
    # or restored while the disc verification was running.
    try:
        with (profile / "settings.ini").open("x", encoding="utf-8") as settings:
            settings.write("free_blue_cursor = true\n"
                           "point_at_town_menu = true\n"
                           "show_system_cursor = false\n")
    except FileExistsError:
        pass


def descriptor_tracks(path):
    path = path.resolve(strict=True)
    if path.suffix.lower() != ".gdi":
        raise ValueError("Choose an English v1.2 GDI file.")
    with path.open("rb") as stream:
        raw = stream.read(MAX_DESCRIPTOR_BYTES + 1)
    if len(raw) > MAX_DESCRIPTOR_BYTES:
        raise ValueError("GDI descriptor is too large.")
    lines = [line.strip() for line in raw.decode("utf-8-sig").splitlines() if line.strip()]
    if len(lines) != 7 or lines[0] != "6":
        raise ValueError("The GDI must describe six tracks.")
    tracks = {}
    for index, line in enumerate(lines[1:], 1):
        row = TRACK_LINE.fullmatch(line)
        if not row or int(row[1]) != index:
            raise ValueError(f"Invalid track row {index}.")
        name = row[5] or row[6]
        if Path(name).suffix.lower() not in (".bin", ".raw") or name.casefold() in tracks:
            raise ValueError(f"Invalid or repeated filename on track {index}.")
        try:
            tracks[name.casefold()] = (name, local_track(path.parent, name))
        except FileNotFoundError:
            tracks[name.casefold()] = (name, None)
    return list(tracks.values())


def main(action, gdi, *args):
    source = Path(gdi).resolve(strict=True)
    tracks = descriptor_tracks(source)
    missing = [name for name, path in tracks if path is None]
    if action == "check":
        for name in missing:
            print(name)
        return
    if action != "import" or not args or len(args) != len(missing) + 1:
        raise ValueError("The import expects one selection for each missing track.")
    destination = Path(args[0])
    root = Path(__file__).resolve().parent.parent
    framework, config = root / "dreamcomp", root / "mtg.toml"
    if destination.exists() or destination.is_symlink():
        raise FileExistsError("A local import already exists.")
    profile = destination.parent
    fresh_profile = destination.name == "Imported Game" and not any(profile.iterdir())

    with tempfile.TemporaryDirectory(prefix=".gui-import-", dir=destination.parent) as temporary:
        staging = Path(temporary)
        if missing:
            print("Preparing temporary copies of relocated tracks.", flush=True)
            source = Path(shutil.copyfile(source, staging / "input.gdi"))
            replacements = iter(args[1:])
            for name, path in tracks:
                shutil.copyfile(path or Path(next(replacements)).resolve(strict=True), staging / name)

        print("Checking the English v1.2 boot executable.", flush=True)
        verify_boot(framework, source, config)
        print("Copying six tracks into a local package.", flush=True)
        bundle = staging / "verified"
        import_bundle(source, bundle)
        print("Verifying the imported package and its six tracks.", flush=True)
        package = bundle / "game.mtgdisc"
        verify_package(framework, package, bundle / "game.mtgdisc.inventory.json")
        verify_boot(framework, package, config)
        if fresh_profile:
            seed_mouse_settings(profile)
        bundle.rename(destination)
    print("Import verified. Ready to play.", flush=True)


if __name__ == "__main__":
    try:
        main(*sys.argv[1:])
    except (OSError, ValueError, StopIteration) as error:
        sys.exit(str(error))
