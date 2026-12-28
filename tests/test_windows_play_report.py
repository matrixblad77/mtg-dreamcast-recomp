"""Regression checks for the shareable Windows play report."""

import importlib.util
from datetime import datetime, timedelta, timezone
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest


@unittest.skipUnless(sys.platform == "win32", "Windows player process handling")
class WindowsPlayReportTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        source = Path(__file__).resolve().parents[1] / "scripts/WindowsPlayReport.py"
        spec = importlib.util.spec_from_file_location("windows_play_report", source)
        cls.logger = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(cls.logger)

    def run_child(self, profile, code):
        return self.logger.run_player(
            [sys.executable, "-B", "-u", "-c", code], profile, profile, os.environ,
        )

    def test_failure_report_contains_only_typed_fields(self):
        with tempfile.TemporaryDirectory() as temporary:
            profile = Path(temporary)
            reports = profile / "Support Reports"
            child = r"""
import ctypes
import sys
print(r"C:\Users\PrivateUser\AppData\save.bin token=private-token")
print("mtg-support: version 0.9.13-beta")
print("mtg-support: runtime")
print("mtg-support: audio opened")
print("mtg-support: guest")
print("mtg-support: counters 600 512 2")
print("mtg-support: counters 900 12 34 private-tail", file=sys.stderr)
print("X" * 1024 + "mtg-support: counters 900 12 34", file=sys.stderr)
ctypes.windll.kernel32.ExitProcess(0xC0000005)
"""
            before = datetime.now(timezone.utc).replace(microsecond=0)
            self.assertEqual(self.run_child(profile, child), 1)
            failure = reports / self.logger.FAILURE
            self.assertEqual(failure.name, "last-failed-play-report.log")
            self.assertEqual(self.logger.LATEST, "last-play-report.log")
            saved_failure = failure.read_bytes()
            report = json.loads(saved_failure)
            started = datetime.fromisoformat(report.pop("started_utc"))
            self.assertEqual(started.utcoffset(), timedelta(0))
            self.assertLessEqual(before, started)
            self.assertLessEqual(started, datetime.now(timezone.utc))
            expected = {
                "format": 1,
                "launch": "recomplauncher",
                "checkpoint": "guest_started",
                "outcome": "access_violation",
                "version": "0.9.13-beta",
                "audio": "opened",
                "guest_frames": 600,
                "audio_samples_dropped": 512,
                "audio_underruns": 2,
            }
            self.assertEqual(report, expected)
            self.assertEqual((reports / self.logger.LATEST).read_bytes(), saved_failure)
            self.assertLess(failure.stat().st_size, 1024)
            self.assertEqual(self.run_child(profile, 'print("mtg-support: shutdown")'), 0)
            recent = json.loads((reports / self.logger.LATEST).read_text(encoding="ascii"))
            self.assertEqual(recent["outcome"], "closed")
            self.assertEqual(failure.read_bytes(), saved_failure)

    def test_unavailable_report_folder_allows_play(self):
        with tempfile.TemporaryDirectory() as temporary:
            profile = Path(temporary)
            blocked = profile / "Support Reports"
            blocked.write_bytes(b"existing user file")
            self.assertEqual(self.run_child(profile, 'print("mtg-support: runtime")'), 0)
            self.assertEqual(blocked.read_bytes(), b"existing user file")

    def test_graphics_failure_survives_a_shutdown_checkpoint(self):
        with tempfile.TemporaryDirectory() as temporary:
            profile = Path(temporary)
            child = r"""
import sys
print("mtg-support: guest")
print("graphics: vkQueueSubmit failed (-4)")
print("mtg-support: graphics device lost")
print(r"graphics: C:\Users\PrivateUser failed (-4)")
print("graphics: vkQueueSubmit failed (-4) private-tail")
print("X" * 1024 + "graphics: vkQueueSubmit failed (-4)")
print("graphics: vkQueuePresentKHR failed (2147483648)")
print("graphics: vkWaitForFences failed (-4)", file=sys.stderr)
print("graphics: vkDeviceWaitIdle failed (-4)")
print("mtg-support: shutdown")
raise SystemExit(5)
"""
            self.assertEqual(self.run_child(profile, child), 1)
            failure = profile / "Support Reports" / self.logger.FAILURE
            report = json.loads(failure.read_text(encoding="ascii"))
            self.assertEqual(report["checkpoint"], "guest_stopped")
            self.assertEqual(report["graphics_failure"], "graphics_device_lost")
            self.assertEqual(report["graphics_operation"], "vkWaitForFences")
            self.assertEqual(report["graphics_vk_result"], -4)
            self.assertNotIn(b"PrivateUser", failure.read_bytes())
            self.assertEqual(report["outcome"], "graphics_device_lost")


if __name__ == "__main__":
    unittest.main()
