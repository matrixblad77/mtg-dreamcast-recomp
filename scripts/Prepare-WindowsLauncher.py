"""Prepare a Windows player profile using the bundled importer and native builder."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
from tempfile import NamedTemporaryFile

from gdi_import_inventory import inventory
from PortableGuiImport import descriptor_tracks


def cached_player(installation, data):
    # Match the graphical setup's profile layout and recipe-keyed build cache.
    recipe = installation / "Native Kit/recipe.json"
    build_key = hashlib.sha256(recipe.read_bytes()).hexdigest()
    return data / "Native Player" / build_key / "magic-the-gathering-recomp.exe"


def complete_player(player):
    runtime = ("SDL3.dll", "vulkan-1.dll", "libc++.dll", "libunwind.dll")
    font = player.parent / "frontend/fonts/Inter-Regular.ttf"
    return player.is_file() and font.is_file() and all(player.with_name(name).is_file() for name in runtime)


def prepare(installation, data, game):
    python = installation / "python/python.exe"
    scripts = installation / "scripts"
    kit = installation / "Native Kit"
    compiler = installation / "Toolchain/bin/x86_64-w64-mingw32-clang++.exe"
    bundle = data / "Imported Game"
    package = bundle / "game.mtgdisc"
    record = bundle / "game.mtgdisc.inventory.json"
    player = cached_player(installation, data)

    if bundle.exists() or bundle.is_symlink():
        if game is not None:
            previous = json.loads(record.read_text(encoding="utf-8-sig"))
            selected = inventory(game)
            # Track names may change when a disc is copied. Compare the complete
            # track bytes and layout before reusing a profile with an explicit input.
            fields = ("number", "lba", "control", "sector_size", "file_offset", "file_size", "sha256")
            previous_tracks = [tuple(track[key] for key in fields) for track in previous["tracks"]]
            selected_tracks = [tuple(track[key] for key in fields) for track in selected["tracks"]]
            if previous_tracks != selected_tracks:
                raise ValueError("This profile contains a different game copy. Keep it and choose a separate profile.")
        print("progress 0.35 Verifying the local game copy", flush=True)
        subprocess.run([python, scripts / "verify_imported_disc.py", installation / "dreamcomp", package, record],
                       cwd=installation, check=True)
    else:
        if game is None:
            raise ValueError("Choose an English v1.2 GDI with all six tracks beside it.")
        missing = [name for name, path in descriptor_tracks(game) if path is None]
        if missing:
            raise ValueError("Missing tracks beside the GDI: " + ", ".join(missing))
        data.mkdir(parents=True, exist_ok=True)
        print("progress 0.1 Importing English v1.2 game data", flush=True)
        subprocess.run([python, scripts / "PortableGuiImport.py", "import", game, bundle],
                       cwd=installation, check=True)

    if not player.parent.exists():
        player.parent.parent.mkdir(parents=True, exist_ok=True)
        print("progress 0.5 Building the native Windows player", flush=True)
        subprocess.run([python, scripts / "Build-LocalNativePlayer.py", "portable-build", kit,
                        package, compiler, player], cwd=installation, check=True)
    if not complete_player(player):
        raise ValueError("The cached player is incomplete. Back up its version folder before rebuilding it.")

    # Publish readiness only after the imported data and this recipe's build pass.
    # A failed update leaves the previous version's receipt and build available.
    receipt = data / "launcher-ready.txt"
    with NamedTemporaryFile(mode="w", encoding="ascii", dir=data, delete=False) as stream:
        temporary = Path(stream.name)
        stream.write(player.parent.name + "\n")
    try:
        temporary.replace(receipt)
    finally:
        temporary.unlink(missing_ok=True)

    print("progress 1 Windows player ready", flush=True)


def play(installation, data):
    player = cached_player(installation, data)
    package = data / "Imported Game/game.mtgdisc"
    receipt = data / "launcher-ready.txt"
    if (not receipt.is_file() or receipt.read_text(encoding="ascii").strip() != player.parent.name
            or not package.is_file() or not package.with_suffix(".mtgdisc.inventory.json").is_file()
            or not complete_player(player)):
        raise ValueError("Run Easy Setup or Finish the Update before playing this version.")

    env = os.environ.copy()
    env["DREAMCOMP_SETTINGS"] = str(data / "settings.ini")
    env["DREAMCOMP_BINDINGS_FILE"] = str(data / "bindings.ini")
    subprocess.run([player, "--no-launcher", "--window", "--config", installation / "mtg.toml",
                    "--disc", package, "--vmu", data / "vmu_a1.bin"], cwd=data, env=env, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--install", type=Path, required=True, help="extracted Windows player package")
    parser.add_argument("--data", type=Path, required=True, help="persistent player profile directory")
    parser.add_argument("--game", type=Path, help="English v1.2 GDI descriptor for a first import")
    parser.add_argument("--play", action="store_true", help="launch the prepared player")
    args = parser.parse_args()
    try:
        installation, data = args.install.resolve(), args.data.resolve()
        if installation == data or data in installation.parents:
            raise ValueError("Use a separate player profile directory.")
        if args.play:
            if args.game is not None:
                parser.error("--play uses the prepared copy and does not take --game")
            play(installation, data)
        else:
            prepare(installation, data, args.game)
    except (OSError, ValueError, KeyError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"Windows preparation failed: {error}\n")


if __name__ == "__main__":
    main()
