"""Write a bounded, shareable report from typed Windows player events."""

from contextlib import contextmanager
from datetime import datetime, timezone
import json
import msvcrt
import re
import subprocess


LATEST = "last-play-report.log"
FAILURE = "last-failed-play-report.log"
VERSION = re.compile(rb"mtg-support: version ([0-9]{1,3}\.[0-9]{1,3}\.[0-9]{1,3}-beta)")
COUNTERS = re.compile(rb"mtg-support: counters ([0-9]{1,15}) ([0-9]{1,15}) ([0-9]{1,15})")
# The Vulkan frame handler emits fixed operation names and a signed VkResult.
GRAPHICS_DIAGNOSTIC = re.compile(
    rb"graphics: (vkDeviceWaitIdle|vkWaitForFences|vkAcquireNextImageKHR|"
    rb"vkResetCommandBuffer|vkBeginCommandBuffer|vkEndCommandBuffer|"
    rb"vkResetFences|vkQueueSubmit|vkQueuePresentKHR) failed \((-?[0-9]{1,10})\)"
)
CHECKPOINTS = {
    b"mtg-support: runtime": "runtime_started",
    b"mtg-support: window": "window_ready",
    b"mtg-support: guest": "guest_started",
    b"mtg-support: shutdown": "guest_stopped",
}
AUDIO_STATES = {
    b"mtg-support: audio opened": "opened",
    b"mtg-support: audio unavailable": "unavailable",
    b"mtg-support: audio disabled": "disabled",
}
GRAPHICS_FAILURES = {
    b"mtg-support: graphics device lost": "graphics_device_lost",
    b"mtg-support: graphics wait timed out": "graphics_wait_timeout",
    b"mtg-support: graphics presentation failed": "graphics_presentation_failed",
}
EXIT_STATES = {
    0: "closed",
    1: "runtime_error",
    2: "startup_error",
    5: "graphics_device_lost",
    6: "graphics_wait_timeout",
    7: "graphics_presentation_failed",
    0xC0000005: "access_violation",
    0xC00000FD: "stack_overflow",
    0xC000013A: "interrupted",
    0xC0000409: "fail_fast",
}


@contextmanager
def report_directory(profile):
    """Hold one writer per profile. Report failures must never prevent Play."""
    directory = profile / "Support Reports"
    lock = None
    try:
        directory.mkdir(exist_ok=True)
        lock = (directory / ".writer.lock").open("a+b")
        lock.seek(0)
        msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
    except OSError:
        if lock is not None:
            lock.close()
        yield None
        return
    with lock:
        yield directory


def save_report(directory, name, report):
    if directory is None:
        return
    target = directory / name
    pending = target.with_suffix(".tmp")
    try:
        pending.write_text(json.dumps(report, indent=2) + "\n", encoding="ascii")
        pending.replace(target)
    except OSError:
        # A read-only profile or an open report must not affect play.
        pass


def apply_event(line, report):
    if line in CHECKPOINTS:
        report["checkpoint"] = CHECKPOINTS[line]
    elif line in AUDIO_STATES:
        report["audio"] = AUDIO_STATES[line]
    elif line in GRAPHICS_FAILURES:
        report["graphics_failure"] = GRAPHICS_FAILURES[line]
    elif "graphics_failure" in report and (match := GRAPHICS_DIAGNOSTIC.fullmatch(line)):
        result = int(match[2])
        if not -(2**31) <= result < 2**31 or "graphics_operation" in report:
            return False
        report.update(graphics_operation=match[1].decode("ascii"), graphics_vk_result=result)
    elif match := VERSION.fullmatch(line):
        report["version"] = match[1].decode("ascii")
    elif match := COUNTERS.fullmatch(line):
        frames, dropped, underruns = map(int, match.groups())
        report.update(guest_frames=frames, audio_samples_dropped=dropped,
                      audio_underruns=underruns)
    else:
        return False
    return True


def run_player(command, cwd, profile, environment, *, standalone=False):
    report = {
        "format": 1,
        "started_utc": datetime.now(timezone.utc).isoformat(timespec="seconds"),
        "launch": "standalone" if standalone else "recomplauncher",
        "checkpoint": "launch_requested",
        "outcome": "running_or_interrupted",
    }
    with report_directory(profile) as directory:
        save_report(directory, LATEST, report)
        environment = dict(environment, MTG_SUPPORT_REPORT="1")
        try:
            child = subprocess.Popen(
                command, cwd=cwd, env=environment, stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT, creationflags=subprocess.CREATE_NO_WINDOW,
            )
        except (OSError, ValueError):
            report["outcome"] = "could_not_start"
            save_report(directory, LATEST, report)
            save_report(directory, FAILURE, report)
            return 1

        with child:
            # The child's regular diagnostics can contain private paths and runtime data.
            # Only complete, recognized messages are ever used. Limit pipe reads even
            # if the child emits a malformed line with no newline.
            continued = False
            while chunk := child.stdout.readline(1024):
                complete = chunk.endswith(b"\n")
                if directory is not None and complete and not continued:
                    if apply_event(chunk.rstrip(b"\r\n"), report):
                        save_report(directory, LATEST, report)
                continued = not complete
            status = child.wait()

        report["outcome"] = EXIT_STATES.get(status & 0xFFFFFFFF, "unexpected_exit")
        save_report(directory, LATEST, report)
        if status:
            save_report(directory, FAILURE, report)
        return int(status != 0)
