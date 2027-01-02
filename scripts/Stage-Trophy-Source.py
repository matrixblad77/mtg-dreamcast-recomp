"""Stage the development Windows trophy build without altering a release tree."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import zipfile

PIN = "de6b4601f09a5cf0fed308876641b7ccf9d1da2b2e85e6e173d398cd72d752fa"


def sha(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def adapt_native_cache(path):
    """Key retained translated sources to the translator inputs, including hook configuration."""
    source = path.read_text(encoding="utf8")
    marker = '        if portable:\n            # Runtime-only changes'
    if source.count(marker) != 1:
        raise ValueError("Unexpected native player recipe")
    source = source.replace(marker, '''        retained_names = ("mtg.cpp", "mtg.functions.json", "mtg.h", "mtg.report.txt")
        translation = hashlib.sha256()
        for item in (boot, config, kit / "dream-translate.exe"):
            translation.update(hashlib.sha256(item.read_bytes()).digest())
        translation_key = translation.hexdigest()
        if portable:
            # Runtime-only changes''')
    start = source.index("        if previous:\n            source = previous")
    end = source.index("                generated.mkdir()\n", start)
    source = source[:start] + '''        if previous:
            source = previous / "Generated Source"
            meta = previous / "native-object.json"
            record = json.loads(meta.read_bytes()) if meta.is_file() else {}
            hashes = record.get("source_sha256", {})
            if (record.get("translation_key") == translation_key
                    and set(hashes) == set(retained_names)
                    and all((source / name).is_file() for name in retained_names)):
''' + source[end:]
    metadata = '                "key": fingerprint, "sha256": hashlib.sha256(game_object.read_bytes()).hexdigest()'
    if source.count(metadata) != 1:
        raise ValueError("Unexpected native object cache metadata")
    source = source.replace(metadata, metadata + ''',
                "translation_key": translation_key,
                "source_sha256": {name: hashlib.sha256((generated / name).read_bytes()).hexdigest()
                                  for name in retained_names},''')
    path.write_text(source, encoding="utf8", newline="\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path, help="Published v0.9.20-beta Corresponding Source ZIP")
    parser.add_argument("output", type=Path, help="New private staging directory")
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[1]
    stage = args.output.resolve()
    if sha(args.archive) != PIN:
        parser.error("Expected the unmodified v0.9.20-beta Corresponding Source archive")
    subprocess.run([sys.executable, repo / "scripts/Generate-Trophies.py", "--check"], check=True)
    stage.mkdir()
    with zipfile.ZipFile(args.archive) as z:
        z.extractall(stage)
    manifest = stage / "source-manifest.json"
    hashes = json.loads(manifest.read_bytes())
    changes = set(json.loads((stage / "changes.json").read_bytes()))
    builder = repo / "tools/builder-hd"
    overlay = {"Rebuild.py": builder / "Rebuild.py",
               "port/src/mtg_port_version.cpp": builder / "mtg_port_version.cpp",
               "port/recomplauncher.json": repo / "recomplauncher.json",
               "port/game/mtg.toml": repo / "game/mtg.toml",
               "port/src/trophy_definitions.json": repo / "src/trophy_definitions.json"}
    for name in ("mtg.cpp", "mtg_trophies.h", "mtg_trophy_catalog.h", "mtg_trophy_rules.h"):
        overlay["port/src/" + name] = builder / "windows-port" / name
    for path, source in overlay.items():
        target = stage / path
        target.write_text(source.read_text(encoding="utf8"), encoding="utf8", newline="\n")
        hashes[path] = sha(target)
        changes.add(path)
    path = "dreamcomp/src/frontend/menu_ui.h"
    header = stage / path
    original = header.read_text(encoding="utf8")
    marker = "Message, Quit, RestoreDefaults };"
    if original.count(marker) != 1:
        raise ValueError("Unexpected confirmation menu declaration")
    header.write_text(original.replace(marker, "Message, Quit, RestoreDefaults, DisableTrophies };"),
                      encoding="utf8", newline="\n")
    hashes[path] = sha(header)
    changes.add(path)
    path = "port/scripts/Build-LocalNativePlayer.py"
    adapt_native_cache(stage / path)
    hashes[path] = sha(stage / path)
    changes.add(path)
    (stage / "changes.json").write_text(json.dumps(sorted(changes), indent=2))
    hashes["changes.json"] = sha(stage / "changes.json")
    manifest.write_text(json.dumps(hashes, indent=2))
    print(f"Staged development source at {stage}. Use its Rebuild.py and a fresh output directory.")


if __name__ == "__main__":
    main()
