# Agent instructions

Run `python scripts/Test-Trophies.py` for isolated rule checks. Keep developer scenarios outside the native kit. Preserve existing profile receipts and reject Attract Demo, including interrupted reward sequences. Follow the optional capture groups in [the verification matrix](docs/TROPHY-VERIFICATION.md) and distinguish recorded events from controlled results. Preserve main-deck identity across slot, order and name changes. Training has one trainer. Ready for Rematch counts different opposing deck lists while Three Ways to Win counts different player lists. Keep the two progress sets separate. Verify multi-stage opponents by encounter index and actual rewards.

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
- Use full AI-opponent playthroughs only when a focused test cannot answer the assigned question. Record meaningful checkpoints with the build, profile type, scene or turn, last result and remaining checks. Preserve disposable test progress and document interruptions. Inspect any surviving session before deciding whether to replay it.
- Give plain-English updates when the result or next action changes. Always summarize the completed tests and their limits. Mark a mission or feature passed only when the stated outcome was verified.
- For owner desktop gameplay, keep one game window on the left and Codex visible on the right. Preserve the existing window size and arrangement when resuming a live match.
- If work becomes a large framework change or appears disproportionate to the benefit, stop after a useful investigation, report findings and recommend deferring it.

## Next owner-authorized testing session

Campaign playtest matches are paused. Reuse existing evidence and prefer focused non-match checks. The campaign plan below requires a new owner request before any match starts.

The owner plans a future return session. Do not assume this session has happened. Begin only when the owner is available and explicitly authorizes the run.

The planned session has two separate parts:

### A. Controller-led campaign continuation and trophy observations

- Continue from the owner's latest usable campaign save/checkpoint; do not restart the campaign.
- Use the requested controller-driven playthrough and normal game rules. Do not use cheats, save states, forced wins, memory edits or test-only reward injection for trophy observations.
- The owner intends this run to reach the campaign ending and to record where candidate trophy conditions occur, so trophy implementation can be designed later with less repeated gameplay.
- Treat this as evidence gathering, not trophy implementation. The released beta has one trophy. See the [verification matrix](docs/TROPHY-VERIFICATION.md) for development coverage. Record gameplay unlocks separately from simulations.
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
- The Vice duel resumed after restoring the display settings and ended in a player defeat. Use a stable display configuration to reproduce any rendering issue before classifying it as a Vulkan defect.

## Tutorial Videos

The owner approved including only the five final 320×240 enhanced English V1.07 SFDs listed in tools/builder-hd/tutorial-videos.json in the project and Windows build. Preserve the imported originals and the existing subtitles. See docs/TUTORIAL-VIDEO-ENHANCEMENT.md. Test both modes, persistence and missing-file fallback. Keep all other game media, masters, generated audio and patch archives out of Git and public packages.

## Native external modules: no commitment

The seven known external modules are `DECK.BIN`, `DUEL.BIN`, `DUEL2.BIN`, `EFF.BIN`, `INET.BIN`, `QUEST.BIN` and `START.BIN`.

- The interpreter fallback currently keeps disc-loaded code running. Native translation is only an uncertain future possibility, not seven missing player-facing game features.
- Completing native recompilation of these modules is **not a committed project milestone**, not a promised feature, and not a requirement for Beta or stable release. It may or may not be feasible to investigate in the future, and there is no guarantee the work will ever be undertaken or completed.
- Do not advertise, schedule or begin this work automatically.
- This work requires substantial additional AI-assisted engineering and verification. Current development capacity is prioritized for owner-authorized campaign completion, trophy-event observations and Windows compatibility. Do not schedule or start this work automatically; investigate it only if the owner explicitly requests a feasibility review and confirms it is practical to allocate resources.
- If authorized, begin with a read-only audit of the translator, module loader, memory overlays and current interpreter fallback. Do not implement all modules at once.
- Keep the interpreter fallback available unless a native path is independently verified with fallback masking disabled for that module.
- A qualitative card may describe this only as a possible future investigation, with no commitment. Do not present it as a scored checklist, milestone or release gate.

## Graphics and presentation

Follow the [graphics plan](docs/GRAPHICS-QUALITY-AND-PRESENTATION.md). Preserve original proportions, protected card views, FIFO fallback and independent game timing. Begin new graphics work with an authorized audit. Compare frame pacing, memory, text, artwork and HUD at matching resolutions. Keep FSR 1 experimental, avoid stacked filters and verify prerequisites before promising new techniques. Use only original or cleared public visuals.

## Documentation and progress reporting

- Keep `README.md`, `docs/ROADMAP.md`, `docs/STATUS.md`, `docs/progress.json`, `docs/assets/progress.svg` and `docs/TROPHY-IDEAS.md` consistent when a milestone changes.
- The README may mention native-module translation only as an uncertain possibility that requires substantial additional AI-assisted engineering and verification, and may not be feasible to undertake. Never present it as a planned or promised feature.
- Distinguish local Tutorial Videos builds from published releases.
- Use the current **In-game mouse controls** setting in milestone summaries (clicks, wheel, animated blue cursor and supported town pointing). The blue cursor and town pointing are not independent settings. Preserve older release-specific names only as historical evidence. Keep Show Windows arrow separate and do not claim unsupported-screen coverage.
- Input & Navigation Polish is complete for the routes documented in [the closure record](docs/STATUS.md#input--navigation-polish-closure). Reuse the historical checks and investigate specific reported regressions. Keep motion-driven deck-action cycling out of new builds.
- v0.9.18-beta completed the scoped Graphics & Presentation milestone; retain measured performance limits, open AMD qualification and optional research as separate items. HD Texture Enhancement is complete for the approved pack scope, not every texture. Community beta testing continues; consult the roadmap before selecting new work.
- Omit personal display type and personal setup details from public documentation; retain relevant technical test conditions and hardware specifications. For repository visuals, reuse only existing, cleared captures with verified settings; do not launch gameplay or spend testing effort solely to capture images unless explicitly requested.
- Keep checklist percentages tied to their actual required items. Do not invent an overall project-completion percentage.
- Distinguish verified, partially verified, planned, deferred, optional and not tested work.
- Include the tested release/build, operating system, scenario, save type and relevant settings when known.
- Do not infer a trophy unlock from a draft requirement or an observed gameplay event. All 24 have readers in v0.9.21-beta. Keep trophies local, preserve empty receipt directories and leave the launcher save list VMU-only.
- Use the original tutorial decoder's natural completion and the committed starter deck to qualify the tutorial and starter awards. Keep development fixture inputs out of packages. Check the verification matrix for active entries and separate evidence for rule tests, scripted game events and unassisted play.
- Report limitations and missing evidence plainly. Never present an owner-caused settings interruption as a confirmed product defect.
- Do not change published version numbers, release assets or download links unless the task explicitly requires it.

## Changes and review

- Keep code changes focused and reviewable. Follow `CONTRIBUTING.md`.
- Work on a separate branch and open a pull request; do not commit directly to `main`.
- Do not merge a pull request unless the owner explicitly asks.
- Before finishing, summarize files changed, tests actually run, tests not run and remaining uncertainty.

For combat changes, replay both sides blocking and the interval between life loss and damage queue clearance. See docs/TROPHY-VERIFICATION.md for --block and --damage-timing.
