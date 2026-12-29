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
- The Vice duel resumed after restoring the display settings and ended in a player defeat. Use a stable display configuration to reproduce any rendering issue before classifying it as a Vulkan defect.

## Owner-side tutorial video side project

This is a side project, not a near-term game milestone. The owner wants the base game stable, campaign/testing work completed and other planned features addressed first. Do not schedule or start game integration just because this section exists.

Read `docs/TUTORIAL-VIDEO-ENHANCEMENT.md` before any future tutorial-media work.

Current owner-side status:
- The owner is using the English-patched Dreamcast tutorial videos as the source because their English subtitles are already hard-coded into the picture.
- AI has translated/converted the Japanese narration to English. The English audio is currently being cleaned; it has **not yet been added to the video files**.
- The owner is also working on AI video enhancement/upscaling for `TUTOR A1.SFD` through `TUTOR A5.SFD`. Do not claim that five finished replacement files exist until the owner supplies them.
- The AI-assisted narration has not been independently verified. The existing subtitles may differ from the new narration.

When the owner explicitly says the media is ready and asks for integration:
- Inspect the delivered files and actual game-media loading/import path first. Do not assume codecs, dimensions, frame rates, audio layout or filenames.
- Prefer a normal **persistent in-game runtime setting** over a mod. A player should be able to choose **Enhanced English** or **Original Dreamcast (Japanese audio + English subtitles)** without rebuilding the executable. The intended default is Enhanced English only once the complete converted set is installed and verified.
- Before implementing the setting, inspect how the first-time disc import and native build retain/read the tutorial video assets. Confirm whether runtime selection between two local video sets is technically supported. Do not assume the assets are embedded in, or independent of, the first compile.
- Preserve the existing English-patched videos as the alternate: original Dreamcast video quality, the original Japanese voice-over/audio, and the hard-coded English subtitles added by the patch. The English patch does **not** replace the Japanese voice track. Do not mute or remove the Japanese audio in this original-video mode.
- If a persistent runtime setting cannot be implemented cleanly without disrupting the base game or compile/import workflow, stop and report the technical options. Do not create a mod, compile-time switch, extra rebuild requirement or more complicated install flow without the owner's approval. A mod is only a fallback option to discuss if runtime selection proves infeasible.
- Keep the subtitles as authored in the English-patched video; do not alter them merely to force synchronization with the AI narration.
- Verify all five videos in both modes, setting persistence, correct audio behavior and fallback when enhanced media is absent or invalid. In Original Dreamcast mode, explicitly confirm that the original Japanese audio plays with the hard-coded English subtitles. Report any untested cases honestly.
- Do not commit original or converted game video, AI-upscaled clips, generated audio, subtitle assets or other game-derived media to GitHub or public releases. Use the owner's local game-data workflow and commit only necessary code, settings, tests and documentation.

## Native external modules: no commitment

The seven known external modules are `DECK.BIN`, `DUEL.BIN`, `DUEL2.BIN`, `EFF.BIN`, `INET.BIN`, `QUEST.BIN` and `START.BIN`.

- The interpreter fallback currently keeps disc-loaded code running. Native translation is only an uncertain future possibility, not seven missing player-facing game features.
- Completing native recompilation of these modules is **not a committed project milestone**, not a promised feature, and not a requirement for Beta or stable release. It may or may not be feasible to investigate in the future, and there is no guarantee the work will ever be undertaken or completed.
- Do not advertise, schedule or begin this work automatically.
- This work requires substantial additional AI-assisted engineering and verification. Current development capacity is prioritized for owner-authorized campaign completion, trophy-event observations and Windows compatibility. Do not schedule or start this work automatically; investigate it only if the owner explicitly requests a feasibility review and confirms it is practical to allocate resources.
- If authorized, begin with a read-only audit of the translator, module loader, memory overlays and current interpreter fallback. Do not implement all modules at once.
- Keep the interpreter fallback available unless a native path is independently verified with fallback masking disabled for that module.
- A qualitative card may describe this only as a possible future investigation, with no commitment. Do not present it as a scored checklist, milestone or release gate.

## Future graphics quality and presentation work

- The graphics-quality, anti-aliasing, widescreen-transition and README visual-refresh ideas in `docs/GRAPHICS-QUALITY-AND-PRESENTATION.md` are future research only. Do not implement them automatically; wait for explicit owner authorization.
- Begin any authorized graphics work with a read-only audit of the actual renderer, render attachments, presentation path, existing FSR 1 pass, resolution controls and aspect-ratio transitions.
- Compare compatible options rather than assuming one is best: renderer-supported MSAA, FXAA, SMAA and the existing FSR 1 path. Check interactions and avoid stacking filters that soften card text, HUD elements or original 2D artwork.
- Keep FSR 1 labeled experimental until controlled image-quality, frame-pacing and performance comparisons justify changing that status. FSR 1 is a spatial upscaler, not a substitute for dedicated anti-aliasing.
- Treat DLSS as a high-complexity feasibility investigation, not a committed feature. First establish whether the renderer can provide accurate per-frame depth and motion vectors, appropriate jitter and required integration buffers. Do not promise DLSS or add dependencies before that audit.
- The game currently has no V-Sync On/Off setting. Treat a V-Sync option as proposed Graphics Milestone research only. The existing Frame Rate selector (including Auto and 60 FPS) and FPS counter belong in Graphics, not General; consider frame-time/frame-pacing diagnostics separately.
- The owner's intermittent NVIDIA display-driver recovery / Vulkan device-loss reports remain unexplained. The owner suspects an unused Xbox controller may power off after about 15 minutes, but this was not confirmed at incident time and is not an established cause. Preserve this as a hypothesis for a future controlled test; do not present it as fact or let it repeatedly interrupt HD texture work.
- Treat V-Sync On/Off, frame-rate targets/limits and frame-time/frame-pacing diagnostics as **Graphics** controls, not General settings. Audit the Vulkan/SDL presentation path and supported present modes before implementation. Measure tearing, input latency, pacing, refresh matching and game-speed/audio behavior; do not assume V-Sync always helps.
- The owner reported intermittent NVIDIA display-driver recoveries during private testing, including Vulkan `VK_ERROR_DEVICE_LOST` reported at `vkWaitForFences`. The trigger is unconfirmed. Preserve the existing evidence and revisit this as a focused graphics/driver compatibility task when authorized. Do not repeatedly restart the investigation during HD texture work, claim it fixed, or change Vulkan synchronization speculatively.
- Preserve the tested 4:3 mode and existing 16:9 behavior. The brief black side-bar flash during the coin-flip/start-of-match transition is owner-reported and has not yet been independently reproduced; do not describe it as a confirmed general defect.
- Evaluate whether 16:9 HUD elements should use more of the available width with intentional anchoring and safe margins. Do not simply stretch the existing 4:3 interface or push elements against the physical screen edges.
- Treat a high-quality **full-card Info / close-up viewer for every card available in the game** as an explicit future screen/presentation requirement, not merely a diagnosis of one pixelated example. The complete card face must remain visible, including artwork, name, mana cost/symbols, type line, rules text, power/toughness and other applicable printed elements. Preserve the original card design and portrait aspect ratio.
- Audit the full pipeline for every card: source/card-face assets, runtime texture mapping, text/data resources, intermediate render targets, internal resolution, sampling/filtering and Info-panel layout. Do not improve only a handful of showcase cards; the implementation and validation scope must cover the complete available card set.
- Printed card text and symbols must be exact and legible. Do not rely on AI upscaling of baked-in text when it degrades glyphs, invents characters, changes symbols or alters line wrapping. Prefer verified original text/data rendered sharply at an appropriate resolution, with original artwork and frame elements sourced or enhanced separately where technically justified. Never guess or manually invent card text.
- Test representative short and long rules text, small symbols, multi-line names/types, power/toughness, cards with unusual frame/art layouts, and the full range of available cards through automated inventory/mapping checks. Verify visual samples at actual gameplay display sizes and higher-resolution captures.
- Use 16:9 space around the portrait card where helpful (for example, balanced margins or supporting layout); do not stretch the card face to fill a widescreen viewport. Keep 4:3 Original functional and readable.
- If exact source text/data or a faithful high-resolution reconstruction is unavailable for some cards, document the limitation and preserve the original rather than shipping blurry, corrupted or fabricated lettering. Do not call the all-card viewer complete until every available card has been accounted for and the agreed visual/legibility checks pass.

- Separate CPU, GPU, memory, internal-resolution and output-resolution effects. Distinguish measurements on the owner's i5-7600K / RTX 2080 Super PC from estimates for other hardware. Do not make global defaults based on that one system.
- Keep any README logo/banner and visual refresh original, compact, accessible and consistent. Use supplied references only as inspiration, not as templates to copy; do not use unlicensed game artwork or official third-party logos.

## Owner-reported mouse and presentation findings from private beta testing

- The owner tested the mouse-fix candidate `MTG-HD-Beta-Candidate-Mouse/MTG-Player.exe`. Main menu and Yes/No dialogue clicks worked in the reported run, but broader mouse navigation is still incomplete or inconsistent.
- Mouse support was reported missing on the New Game / Choose Starting Deck flow, the starting-deck confirmation/Info panel, Town and the free-roam world map. The mouse wheel could change the selected starting deck, but the pointer/click interaction was not available in the reported screens.
- The owner observed that **Point at deck actions (experimental)** ON appeared to enable mouse behavior in Town during one run, but later ON/OFF retests still showed missing mouse interaction in the listed screens. Do not assume this option is the global free-cursor or free-roam map switch, and do not simply change its default to ON. Inspect and document the separate input pathways and test every target screen independently.
- After changing fullscreen, 16:9, 4K textures and mouse-pointer settings without restarting, selecting Leave Town caused the game window/process to close. The cause is unknown. Do not label this a confirmed renderer crash until logs and a repeat under a stable, fully applied/restarted configuration distinguish a game defect from settings/restart behavior.
- The owner reported substantial slowdown while moving the mouse over free-roam map areas, and a Training **Field** view slowdown to approximately 5 FPS even with no cards in play. Treat these as important performance reports requiring focused profiling/reproduction. Record CPU, GPU, frame pacing, game speed and settings; do not assume the owner's CPU is the sole cause.
- Card Info / full-card inspection opened from the hand was reported as visibly pixelated and not presented in the same 16:9 layout as the main supported battlefield view. Preserve the card's portrait aspect ratio; investigate source/render resolution and the surrounding widescreen presentation separately. Do not stretch the card face to fill 16:9.
- These are owner-reported observations from a particular candidate and test configuration, not general verified defects. Preserve the successful main-menu and Yes/No mouse fix while investigating them.

## Documentation and progress reporting

- Keep `README.md`, `docs/ROADMAP.md`, `docs/STATUS.md`, `docs/progress.json`, `docs/assets/progress.svg` and `docs/TROPHY-IDEAS.md` consistent when a milestone changes.
- The README may mention native-module translation only as an uncertain possibility that requires substantial additional AI-assisted engineering and verification, and may not be feasible to undertake. Never present it as a planned or promised feature.
- Keep the tutorial video work framed as an owner-side side project, not a near-term milestone or current Beta feature. Keep the README concise and point to `docs/TUTORIAL-VIDEO-ENHANCEMENT.md` for a public summary.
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
