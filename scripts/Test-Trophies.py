"""Build isolated C++20 tests with clang++ or the Windows Builder compiler."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--compiler", default="clang++")
parser.add_argument("--captures", nargs=5, type=Path, metavar=("LIVE", "WIN", "NEXT", "LOSS", "DEMO"))
parser.add_argument("--routes", nargs=5, type=Path, metavar=("BLUE", "MIXED", "RED", "MAP", "TOWN"))
parser.add_argument("--turns", nargs=5, type=Path, metavar=("HAND", "LAND", "AI_HAND", "AI_LAND", "NEXT_TURN"))
parser.add_argument("--combat", nargs=2, type=Path, metavar=("ASSIGNED", "APPLIED"))
parser.add_argument("--training-series", nargs=7, type=Path,
                    metavar=("LIVE", "BLOCK", "PROVISIONAL", "ASSIGNED", "HIT", "WIN", "POST"))
parser.add_argument("--harkoon", nargs=4, type=Path, metavar=("LIVE", "RESULT", "STONE", "CARDS"))
parser.add_argument("--block", nargs=4, type=Path, metavar=("LIVE", "AI_BLOCK", "PLAYER_BLOCK", "WIN"))
parser.add_argument("--damage-timing", nargs=3, type=Path, action="append", default=[],
                    metavar=("PENDING", "RESOLVING", "CLEARED"))
parser.add_argument("--spell", nargs=4, type=Path, metavar=("OPPONENT", "CAST", "RESOLVING", "IN_PLAY"))
parser.add_argument("--consecutive", nargs=4, type=Path, metavar=("LIVE","WIN","NEXT","SECOND_WIN"))
parser.add_argument("--removal", nargs=3, type=Path, metavar=("CAST","DISPATCH","GRAVE"))
parser.add_argument("--tower", nargs=5, type=Path,
                    metavar=("LIVE1","WIN1","LIVE3","WIN3","ENDING"))
args = parser.parse_args()
if args.spell and not args.combat:
    parser.error("--spell requires --combat")
if args.combat and not args.turns:
    parser.error("--combat requires --turns")
if args.turns and not args.routes:
    parser.error("--turns requires --routes")
if args.routes and not args.captures:
    parser.error("--routes requires --captures")
cc = shutil.which(args.compiler)
if not cc:
    parser.error("Pass --compiler with the path to a C++20 compiler.")
env = os.environ.copy()
env["PATH"] = str(Path(cc).resolve().parent) + os.pathsep + env["PATH"]
subprocess.run([sys.executable, root / "scripts/Generate-Trophies.py", "--check"], check=True)
with TemporaryDirectory(prefix="mtg-trophies-") as location:
    sandbox = Path(location)
    for test in ("trophies", "objectives"):
        binary = sandbox / (test + ".exe")
        subprocess.run([cc, "-std=c++20", "-Wall", "-Wextra", "-pthread", "-I", root / "src",
                        root / "tests" / (test + ".cpp"), "-o", binary], check=True, env=env)
        extra = args.captures if test == "trophies" and args.captures else []
        if test == "trophies" and args.routes:
            extra = [*extra, *args.routes, *(args.turns or []), *(args.combat or []), *(args.spell or [])]
        subprocess.run([binary, sandbox / test, *extra], check=True, env=env)
        if test == "trophies":
            subprocess.run([binary, sandbox / test, "--check-restart"], check=True, env=env)
            if args.harkoon:
                subprocess.run([binary, sandbox / "harkoon", "--harkoon", *args.harkoon], check=True, env=env)
            if args.training_series:
                profile = sandbox / "training-series"
                subprocess.run([binary, profile, "--training-series", *args.training_series], check=True, env=env)
                subprocess.run([binary, profile, "--check-series", *args.training_series], check=True, env=env)
            if args.block:
                subprocess.run([binary, sandbox / "block", "--block", *args.block], check=True, env=env)
                subprocess.run([binary, sandbox / "block", "--check-block"], check=True, env=env)
            for captures in args.damage_timing:
                subprocess.run([binary, sandbox / "damage", "--damage-timing", *captures],
                               check=True, env=env)
            if args.consecutive:
                subprocess.run([binary, sandbox / "consecutive", "--consecutive", *args.consecutive],
                               check=True, env=env)
            if args.removal:
                subprocess.run([binary, sandbox / "removal", "--removal", *args.removal], check=True, env=env)
            if args.tower:
                subprocess.run([binary, sandbox / "tower", "--tower", *args.tower], check=True, env=env)
            if args.routes:
                subprocess.run([binary, sandbox / "resumed", "--third-deck", args.routes[0],
                                args.routes[2], args.captures[0]], check=True, env=env)
