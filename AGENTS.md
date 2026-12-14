# Agent instructions

These instructions apply to all work in this repository.

## Read the project state before acting

Before planning or changing anything, read the relevant current versions of:

- `README.md`
- `docs/STATUS.md`
- `docs/ROADMAP.md`
- `docs/progress.json`
- `docs/TROPHY-IDEAS.md`
- `docs/TUTORIAL-VIDEO-ENHANCEMENT.md` when working on FMV/tutorial media or video settings
- `CHANGELOG.md`
- `CONTRIBUTING.md`
- The applicable game configuration, scripts and source files

Treat existing status entries, release notes and test records as evidence. Do not repeat a test merely because an older roadmap entry still exists; check for newer verification first.

## Respect the owner's time and Codex allowance

The project has limited AI-assisted development capacity and limited Codex usage.

- Prefer bounded tasks, repository inspection, deterministic checks and focused regression tests.
- Do not launch the game, start a long playthrough or run broad test suites unless the assigned task requires it.
- Do not restart the campaign from the beginning to refresh progress reporting.
- Reuse the latest usable campaign checkpoint and all previously verified results.
- Do not repeat a passed test unless relevant code changed, the environment changed materially, or a reproducible regression gives a clear reason.
- Before an expensive test, explain what risk it covers and why a smaller test is insufficient.
- Avoid unnecessary parallel agents, repeated repository-wide scans, repeated builds and repeated gameplay runs.
- If work becomes a large framework change or appears disproportionate to the benefit, stop after a useful investigation, report findings and recommend deferring it.

## Next owner-authorized testing session

The owner plans a future return session. Do not assume this session has happened. Begin only when the owner is available and explicitly authorizes the run.

The planned session has two separate parts:

### A. Controller-led campaign continuation and trophy observations

- Continue from the owner's latest usable campaign save/checkpoint; do not restart the campaign.
- Use the requested controller-driven playthrough and normal game rules. Do not use cheats, save states, forced wins, memory edits or test-only reward injection for trophy observations.
- The owner intends this run to reach the campaign ending and to record where candidate trophy conditions occur, so trophy implementation can be designed later with less repeated gameplay.
- Treat this as evidence gathering, not trophy implementation. Only `Practice Pays Off` is currently implemented; do not claim draft trophies unlocked in-game.
- Compare actual events against the draft list in `docs/TROPHY-IDEAS.md`. Record the exact event, location/opponent, relevant card/action, whether the win was normal or assisted, the reward/unlock, and what persisted after save/reload when those checks happen.
- Record a timestamp, frame, screenshot or log reference when available. Keep notes brief during play so observation does not disrupt the run.
- Mark each candidate as observed, already verified by existing evidence, not encountered, or requiring a separate replayable test. Do not force an event or replay a mission just to fill a checklist.
- Some draft conditions (for example, several different Training wins or special duel conditions) may not occur during a normal campaign run. Mark those for later targeted tests rather than extending the playthrough unnecessarily.
- Advance the owner's active campaign save only as authorized for this session. Before starting, preserve an untouched backup of the current VMU/profile. Never overwrite that backup or reset the owner's campaign. Use disposable copies for any separate experiments.

### B. Separate Windows 11 compatibility check

- Test the current intended Beta build on the owner's Windows 11 PC after the campaign run, as a separate check.
- Record the exact build, Windows edition/build, GPU and driver, launch method, display mode, resolution, internal scale, FPS, game-speed reading and audio behavior.
- Start with a stable baseline and do not change window size, resolution, aspect ratio or graphics settings during the campaign run.
- Change one display setting at a time during a dedicated graphics test. Restore the baseline after each comparison.
- Investigate the previously reported slowdown only if it reproduces under a stable configuration. Distinguish configuration experiments, display changes and test-harness failures from actual game defects.
- Record what passed and what was not tested. Do not claim broad Windows 11 compatibility from a startup-only check.

After this session, update `docs/TROPHY-IDEAS.md`, `docs/STATUS.md`, `docs/ROADMAP.md`, `docs/progress.json`, `docs/assets/progress.svg` and `README.md` consistently. Record only observed results; do not invent missing details.

## Gameplay testing and save safety

- Use disposable VMU/profile copies for development experiments.
- The explicitly owner-authorized campaign continuation is the only planned exception where the active campaign save may be advanced; preserve an untouched backup first.
- Never overwrite, reset or modify the owner's normal save outside an explicitly authorized progression session.
- Preserve the existing save format and profile layout unless a task explicitly changes them.
- Record whether a victory was assisted or achieved under normal rules.
- Do not mark rewards, unlocks, trophy conditions, save persistence or reload as passed merely because a mission ended or the next mission became available. Record each assertion only when it was actually checked.
- Do not commit game discs, extracted data, generated game-derived code, private translation material, saves, captured game assets, local logs or personal file paths.

## Display settings and test interruptions

- Use a known, stable display baseline for gameplay tests unless display behavior is the test subject.
- Do not adjust window size, resolution, aspect ratio or graphics settings during unrelated campaign verification.
- For display/settings testing, change one variable at a time, record the starting values and restore the normal baseline.
- If a run stops while the owner is experimenting with display/window settings, do not classify it as a game defect without reproducing it under a stable baseline.
- Distinguish owner actions, environment changes and test-harness failures from defects in the game or runtime.
- The owner clarified that the apparent rendering interruption during the Vice campaign test was caused by manual window-size/display-setting experimentation. Testing resumed after the settings were restored, completed the Vice mission and reached the next campaign mission. Do not reopen that incident as an unresolved Vulkan defect without new reproducible evidence.

## Tutorial video enhancement and integration

The project owner is preparing AI-enhanced versions of the five in-game tutorial videos, `TUTOR A1.SFD` through `TUTOR A5.SFD`. Read `docs/TUTORIAL-VIDEO-ENHANCEMENT.md` before changing tutorial video handling.

- Owner-side preparation is in progress: AI-upscaled visuals and AI-generated English narration based on the original Japanese voice recordings. Existing English subtitles may not match the English narration exactly; the owner accepts this.
- Do not claim that the converted videos are integrated, tested, available in the current Beta, or guaranteed for a release.
- Do not take over, restart or redo the owner's media conversion workflow. Wait until the owner supplies the completed files and explicitly requests integration.
- Inspect the actual delivered files and the current Dreamcomp/SFD playback path before designing the integration. Do not assume an output container, codec, resolution, frame rate, audio layout or filename based on the source `.SFD` names.
- Integrate the converted A1–A5 tutorial videos through the user's local game-data workflow. Preserve the original English-patched Dreamcast-quality video path; do not overwrite the user's source disc or destroy the original video option.
- Add a persistent in-game tutorial-video mode setting. The intended default is the enhanced English version (AI-upscaled picture and AI English narration). The alternate mode must play the original English-patched Dreamcast-quality videos with English subtitles only and no Japanese voice-over. Keep the current working playback path available as a fallback.
- Do not rewrite or retime the English subtitles merely to force an exact match to the AI narration. The owner has said exact subtitle/narration alignment is not required.
- Verify all five tutorials in both modes, including video playback, English subtitle visibility, audio track selection, absence of the Japanese voice-over in the original mode, setting persistence, and fallback when enhanced media is missing or invalid. Report any untested cases honestly.
- Never commit extracted game videos, original or converted `.SFD` files, AI-upscaled clips, voice tracks, subtitle assets, or other game-derived media to GitHub. Keep media in the user's local game-data workflow; commit only necessary code, settings and documentation.

## Native external modules: no commitment

The seven known external modules are `DECK.BIN`, `DUEL.BIN`, `DUEL2.BIN`, `EFF.BIN`, `INET.BIN`, `QUEST.BIN` and `START.BIN`.

- The interpreter fallback currently keeps disc-loaded code running. Native translation is only an uncertain future possibility, not seven missing player-facing game features.
- Completing native recompilation of these modules is **not a committed project milestone**, not a promised feature, and not a requirement for Beta or stable release. It may or may not be feasible to investigate in the future, and there is no guarantee the work will ever be undertaken or completed.
- Do not advertise, schedule or begin this work automatically.
- This work requires substantial additional AI-assisted engineering and verification. Current development capacity is prioritized for owner-authorized campaign completion, trophy-event observations and Windows compatibility. Do not schedule or start this work automatically; investigate it only if the owner explicitly requests a feasibility review and confirms it is practical to allocate resources.
- If authorized, begin with a read-only audit of the translator, module loader, memory overlays and current interpreter fallback. Do not implement all modules at once.
- Keep the interpreter fallback available unless a native path is independently verified with fallback masking disabled for that module.
- A qualitative card may describe this only as a possible future investigation, with no commitment. Do not present it as a scored checklist, milestone or release gate.

## Documentation and progress reporting

- Keep `README.md`, `docs/ROADMAP.md`, `docs/STATUS.md`, `docs/progress.json`, `docs/assets/progress.svg` and `docs/TROPHY-IDEAS.md` consistent when a milestone changes.
- The README may mention native-module translation only as an uncertain possibility that requires substantial additional AI-assisted engineering and verification, and may not be feasible to undertake. Never present it as a planned or promised feature.
- Keep checklist percentages tied to their actual required items. Do not invent an overall project-completion percentage.
- Distinguish verified, partially verified, planned, deferred, optional and not tested work.
- Include the tested release/build, operating system, scenario, save type and relevant settings when known.
- Do not infer a trophy unlock from a draft requirement or an observed gameplay event. Most proposed trophies are not implemented.
- Report limitations and missing evidence plainly. Never present an owner-caused settings interruption as a confirmed product defect.
- Do not change published version numbers, release assets or download links unless the task explicitly requires it.

## Changes and review

- Keep code changes focused and reviewable. Follow `CONTRIBUTING.md`.
- Work on a separate branch and open a pull request; do not commit directly to `main`.
- Do not merge a pull request unless the owner explicitly asks.
- Before finishing, summarize files changed, tests actually run, tests not run and remaining uncertainty.
