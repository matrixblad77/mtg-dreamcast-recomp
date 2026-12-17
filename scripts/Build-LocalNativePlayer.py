"""Build a Windows player locally from imported game data and reusable engine files."""

import argparse
import ctypes
from ctypes import wintypes
import hashlib
import json
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile
import time


# Copy these from the same bundled compiler used to link the player. Windows
# searches beside the executable even when the toolchain is absent from PATH.
PORTABLE_CPP_RUNTIME = ("libc++.dll", "libunwind.dll")


def windows_arguments(command):
    parse = ctypes.windll.shell32.CommandLineToArgvW
    parse.argtypes = [wintypes.LPCWSTR, ctypes.POINTER(ctypes.c_int)]
    parse.restype = ctypes.POINTER(wintypes.LPWSTR)
    free = ctypes.windll.kernel32.LocalFree
    free.argtypes = [wintypes.HLOCAL]
    count = ctypes.c_int()
    argv = parse(command, ctypes.byref(count))
    if not argv:
        raise ctypes.WinError()
    try:
        return [argv[i] for i in range(count.value)]
    finally:
        free(argv)


def prepare(build, kit, runtime=None):
    """Copy reusable engine inputs. The generated game object stays behind."""
    records = json.loads(subprocess.check_output(
        ["ninja", "-t", "compdb", "-x", "CXX_COMPILER__mtg_boot_unscanned_Release",
         "CXX_EXECUTABLE_LINKER__mtg_boot_Release"], cwd=build,
    ))
    generated = next(x for x in records if x["output"].endswith("/gen/mtg.cpp.obj"))
    player = next(x for x in records if x["output"] == "game/magic-the-gathering-recomp.exe")
    compiler_args = windows_arguments(generated["command"])
    link_command = player["command"].split(" && ", 2)[1]
    if " -- " in link_command:
        driver = "msvc"
        compile_flags = [
            arg for arg in compiler_args[1:compiler_args.index("--")]
            if not arg.startswith(("-I", "-imsvc", "/Fo", "/Fd", "/showIncludes"))
        ]
        link_args = windows_arguments(link_command.split(" -- ", 1)[1])[1:]
    else:
        driver = "mingw"
        if runtime is None:
            raise ValueError("Supply the frontend and runtime DLL directory with --runtime.")
        compile_flags = []
        args = iter(compiler_args[1:])
        for arg in args:
            if arg in ("-isystem", "-MT", "-MF", "-o", "-c"):
                next(args)
            elif arg != "-MD" and not arg.startswith("-I"):
                compile_flags.append(arg)
        link_args = windows_arguments(link_command)[1:]
        destination = link_args.index("-o")
        del link_args[destination:destination + 2]
    game_object = build / generated["output"]
    link_flags = []
    copied = {}
    kit.mkdir()
    (kit / "link").mkdir()
    for arg in link_args:
        if arg.startswith(("/out:", "/implib:", "/pdb:", "-Wl,--out-implib,")) or arg == "/MAP":
            continue
        # The bundled MinGW compiler resolves its own system libraries. Build-machine
        # search paths would leak local details and could select different libraries.
        if driver == "mingw" and arg.startswith("-L") and Path(arg[2:]).is_absolute():
            continue
        if Path(arg).suffix.lower() in (".obj", ".lib", ".a"):
            source = build / arg
            if source == game_object:
                link_flags.append(None)
                continue
            if source.is_file():
                if source not in copied:
                    dest = Path("link") / f"{len(copied):02d}-{source.name}"
                    shutil.copy2(source, kit / dest)
                    copied[source] = dest.as_posix()
                arg = copied[source]
            elif driver == "mingw" or source.suffix == ".obj" or source.name != arg:
                raise FileNotFoundError(source)
        link_flags.append(arg)
    if link_flags.count(None) != 1:
        raise ValueError("Expected exactly one locally generated game object.")
    cache = (build / "CMakeCache.txt").read_text(encoding="utf-8").splitlines()
    source = Path(next(line.partition("=")[2] for line in cache
                       if line.startswith("CMAKE_HOME_DIRECTORY:INTERNAL=")))
    framework = Path(next(line.partition("=")[2] for line in cache
                          if line.startswith("DREAMCOMP_DIR:PATH=")))
    shutil.copytree(framework / "engine/runtime/include", kit / "include")
    shutil.copytree(framework / "engine/tools/dcdisc", kit / "engine/tools/dcdisc",
                    ignore=shutil.ignore_patterns("__pycache__", "tests"))
    shutil.copy2(build / "dreamcomp/engine/translator/dream-translate.exe", kit)
    shutil.copy2(source / "game/mtg.toml", kit)
    shutil.copy2(Path(__file__).with_name("Verify-AlphaGdi.py"), kit)
    if driver == "mingw":
        shutil.copytree(runtime / "frontend", kit / "runtime/frontend")
        for name in ("SDL3.dll", "vulkan-1.dll"):
            shutil.copy2(runtime / name, kit / "runtime" / name)
    digest = hashlib.sha256()
    for path in sorted(file for file in kit.rglob("*") if file.is_file()):
        digest.update(path.relative_to(kit).as_posix().encode() + b"\0")
        with path.open("rb") as handle:
            digest.update(hashlib.file_digest(handle, "sha256").digest())
    recipe = {
        "driver": driver, "inputs_sha256": digest.hexdigest(),
        "compile_flags": compile_flags, "link_flags": link_flags,
    }
    if driver == "mingw":
        # Setup keys its build cache on the recipe. Rebuild old caches once so
        # the player receives the app-local DLLs without touching its profile.
        recipe["cpp_runtime_dlls"] = PORTABLE_CPP_RUNTIME
    (kit / "recipe.json").write_text(json.dumps(recipe, indent=2) + "\n", encoding="utf-8")


def run_stage(label, command, cwd, env=None):
    start = time.perf_counter()
    print(f"{label}…", flush=True)
    subprocess.run(command, cwd=cwd, env=env, check=True)
    print(f"{label} finished in {time.perf_counter() - start:.1f} seconds.", flush=True)


def build_local(kit, disc, compiler, output, linker=None):
    if disc.suffix.lower() != ".mtgdisc":
        raise ValueError("Select an imported .mtgdisc package.")
    if output.exists():
        raise FileExistsError(output)
    if output.suffix.lower() != ".exe":
        raise ValueError("The output must be a new .exe file.")
    recipe = json.loads((kit / "recipe.json").read_text(encoding="utf-8"))
    portable = recipe.get("driver") == "mingw"
    if portable == (linker is not None):
        raise ValueError("Select the build command that matches this kit's toolchain.")
    env = None
    parent = output.parent
    if portable:
        if output.parent.exists():
            raise FileExistsError(output.parent)
        for name in PORTABLE_CPP_RUNTIME:
            if not compiler.with_name(name).is_file():
                raise FileNotFoundError(f"The bundled compiler is missing {name}. Extract the complete player ZIP.")
        parent = output.parent.parent
        env = {key: value for key, value in os.environ.items()
               if key.upper() not in {"INCLUDE", "LIB", "LIBPATH", "CPATH", "CPLUS_INCLUDE_PATH",
                                      "C_INCLUDE_PATH", "LIBRARY_PATH", "COMPILER_PATH",
                                      "SDKROOT", "GCC_EXEC_PREFIX"}}
        env["PATH"] = os.pathsep.join(str(path) for path in
                                    (compiler.parent, Path(os.environ["SystemRoot"]) / "System32"))
    read_boot = runpy.run_path(str(kit / "Verify-AlphaGdi.py"))["read_verified_boot"]
    with tempfile.TemporaryDirectory(prefix="mtg-native-", dir=parent) as directory:
        scratch = Path(directory)
        config = scratch / "mtg.toml"
        shutil.copy2(kit / "mtg.toml", config)
        boot = scratch / "extracted/fs/1ST_READ.BIN"
        boot.parent.mkdir(parents=True)
        boot.write_bytes(read_boot(kit, disc, config))
        generated = scratch / "gen"
        generated.mkdir()
        run_stage("Translate game code", [kit / "dream-translate.exe", "game",
                  "--config", config, "--out-dir", generated], scratch, env)
        game_object = scratch / "mtg.obj"
        compile_output = ["-o", game_object, "-c"] if portable else [f"/Fo{game_object}", "--"]
        run_stage("Compile game code", [compiler, *recipe["compile_flags"],
                  f"-I{kit / 'include'}", *compile_output, generated / "mtg.cpp"], scratch, env)
        link_flags = [game_object if arg is None else arg for arg in recipe["link_flags"]]
        if portable:
            runtime = scratch / "player"
            shutil.copytree(kit / "runtime", runtime)
            for name in PORTABLE_CPP_RUNTIME:
                shutil.copy2(compiler.with_name(name), runtime / name)
            run_stage("Link local player", [compiler, *link_flags, "-o", runtime / output.name],
                      kit, env)
            # Publish the translated source with its matching executable. This data stays in the owner's profile.
            shutil.copytree(generated, runtime / "Generated Source")
            runtime.rename(output.parent)
            return
        candidate = scratch / output.name
        run_stage("Link local player", [linker, *link_flags, "/manifest:embed",
                  f"/out:{candidate}"], kit)
        candidate.rename(output)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="mode", required=True)
    prep = sub.add_parser("prepare")
    prep.add_argument("build", type=Path)
    prep.add_argument("kit", type=Path)
    prep.add_argument("--runtime", type=Path)
    local = sub.add_parser("build")
    for name in ("kit", "disc", "compiler", "linker", "output"):
        local.add_argument(name, type=Path)
    portable = sub.add_parser("portable-build")
    for name in ("kit", "disc", "compiler", "output"):
        portable.add_argument(name, type=Path)
    options = vars(parser.parse_args())
    action = prepare if options.pop("mode") == "prepare" else build_local
    action(**{name: path.resolve() for name, path in options.items() if path is not None})


if __name__ == "__main__":
    main()
