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
args = parser.parse_args()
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
        subprocess.run([binary, sandbox / test, *extra], check=True, env=env)
