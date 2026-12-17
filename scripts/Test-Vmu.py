"""Build the patched runtime in isolation. No game files or player paths."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile

runtime = Path(sys.argv[1]).resolve() / "engine/runtime"
with tempfile.TemporaryDirectory(prefix="vmu-test-") as tmp:
    root = Path(tmp)
    exe = root / "probe.exe"
    (root / "disposable-test").touch()
    subprocess.run([os.environ.get("CXX", "g++"), "-std=c++20", "-O2", "-DDREAM_VMU_TEST",
                    runtime / "src/holly/intc.cpp", runtime / "src/sched/scheduler.cpp",
                    runtime / "src/sh4/intc.cpp",
                    "-I", runtime / "include", runtime / "src/maple/maple.cpp",
                    Path(__file__).with_name("vmu-test.cpp"), "-o", exe], check=True)

    def run(mode, expected=0):
        result = subprocess.run([exe, mode], cwd=root, timeout=30)
        assert result.returncode == expected, (mode, result.returncode)

    live = root / "test.bin"
    for n in (1, 131071, 131073):
        live.write_bytes(b"x" * n)
        run("invalid")
        assert live.read_bytes() == b"x" * n
    live.unlink()
    run("create")
    old = live.read_bytes()
    assert len(old) == 131072
    unrelated = root / "test.bin.tmp.other"
    unrelated.write_bytes(b"keep")
    cases = ["short", "flush", "replace"]
    if os.name == "nt":
        cases += ["sharing", "denied"]
    elif os.geteuid() != 0:
        live.chmod(0)
        run("denied")
        live.chmod(0o600)
    else:
        print("SKIP permission denial under root")
    for case in cases:
        run(case)
        assert live.read_bytes() == old
        assert list(root.glob("test.bin.tmp.*")) == [unrelated]
    with subprocess.Popen([exe, "hold"], cwd=root, stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE) as owner:
        try:
            assert owner.stdout.readline().strip() == b"ready"
            run("busy")
        finally:
            owner.kill()
            owner.wait()
    run("crash", 73)
    assert live.read_bytes() == old
    run("write")
    assert live.read_bytes() == bytes([42]) + old[1:]
    assert unrelated.read_bytes() == b"keep"
    run("reload")
    if os.name == "nt":
        import ctypes
        import hashlib

        card = root / "long-disposable-review-card.bin"
        card.write_bytes(old)
        digest = hashlib.sha256(old).digest()

        def contend(first, second, mode="hold"):
            with subprocess.Popen([exe, mode, first], cwd=root, stdin=subprocess.PIPE,
                                  stdout=subprocess.PIPE) as owner:
                try:
                    assert owner.stdout.readline().strip() == b"ready"
                    subprocess.run([exe, "deny", second], cwd=root, check=True, timeout=10)
                    assert hashlib.sha256(card.read_bytes()).digest() == digest
                finally:
                    owner.communicate(input=b"x", timeout=10)
                assert owner.returncode == 0
            subprocess.run([exe, "open", card], cwd=root, check=True, timeout=10)
            assert card.read_bytes() == old

        for suffix in [".", " "]:
            contend(card, str(card) + suffix)
            print("PASS trailing", repr(suffix))
        buf = ctypes.create_unicode_buffer(32768)
        size = ctypes.windll.kernel32.GetShortPathNameW(str(card), buf, len(buf))
        assert 0 < size < len(buf)
        short = Path(buf.value)
        if short.name.lower() == card.name.lower():
            print("SKIP 8.3 alias unavailable on test volume")
        else:
            assert short.samefile(card)
            contend(card, short)
            contend(short, card)
            contend(short, card, "replace-hold")
            print("PASS 8.3 both directions and replacement")
        contend(card, card, "replace-hold")
        print("PASS replacement, checksums and normal release")
    run("bench")
    print("PASS disposable VMU checks")
