# Development roadmap

## Active milestone — Community Beta Testing & Stabilization

[v0.9.17-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.17-beta) is the current published Windows Beta. Play normally and report problems using the project's existing reporting instructions and Support Reports. A short report from ordinary play is enough to start.

Reproduce reported issues before choosing fixes. Prioritize verified crashes, freezes, gameplay bugs, save or load regressions, control issues, and compatibility failures. Address smaller usability and compatibility problems when reports and tests establish what needs to change. Resume larger feature work when the Beta is stable enough to support it.

## Completed — HD Texture Enhancement

HD texture enhancement is **complete for the approved public release scope**. Both optional packs are available from the [v0.9.16-beta.3 release](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.16-beta.3).

| Profile | Intended display | Verified replacements |
| --- | --- | ---: |
| 4× Sharp | 1080p | 1,385 |
| 8× Sharp | 4K | 1,316 |
| Total across both profiles | | 2,701 |

The total counts replacements across the two profiles. Game-wide texture coverage remains unmeasured. Keep the approved fallbacks, faithful card lettering, and original sources. Original Dreamcast textures remain selectable, and the Builder can install, update, repair, replace, or remove either pack. See the [HD completion record](HD-TEXTURE-PROJECT-COMPLETION.md) for the development history and limits of coverage.

<a id="next-five-milestones"></a>

## Next milestones

1. **Community testing of v0.9.17-beta.** Gather reports from ordinary gameplay.
2. **Reproduce and fix verified player-reported issues.** Triage by impact and prioritize blockers and regressions.
3. **Broaden Windows, graphics hardware, and controller compatibility.** Verify issues on affected configurations and preserve original 4:3 as a tested fallback.
4. **Complete remaining mouse, pointer, keyboard, and controller improvements.** Use feedback from real play to prioritize remaining gaps. Keep motion-triggered deck steps removed. [Input coverage and planned work](FREE-ROAMING-MOUSE-AND-KEYBOARD-CONTROLS.md)
5. **Expand campaign, card-effect, and trophy verification.** Build on recorded checkpoints and confirm later campaign gates and eligible trophy events as evidence becomes available.
6. **Continue optional graphics, content, deck, and modding work as resources permit.** Schedule larger work after stabilization and qualify features before offering them to players.

## Release and testing history

- **v0.9.17-beta.** The versioned Windows package includes the Builder helper beside `MTG-Player.exe`. Fresh RecompLauncher setup and staged upgrades from beta.3 and beta.4 passed on disposable profiles. Both upgrades reused the imported data and compatible compiled game objects. Standalone Builder access and direct Play were verified. These staged tests are separate from public RecompLauncher catalog availability.
- **v0.9.16-beta.3 and beta.4.** Beta.3 released the optional HD profiles and Builder pack management. Beta.4 bundled the separate Builder helper in the Windows ZIP.
- **v0.9.15-beta.** Added Vulkan failure details to Support Reports. A fresh-profile Training check passed on Windows 11 AMD. Earlier Betas added dated support logs, improved mouse and controller behavior, and verified direct card clicks in Deck Building → Edit on supported screens.
- **Windows 10 profile and save baseline.** A disposable profile preserved its import, VMU, settings and bindings through migration. Fresh-process reload and backup restore passed, and a corrupt backup was rejected before touching the target. v0.9.7-beta upgrade, incomplete-package rejection and rollback passed. A stopped RecompLauncher compilation could be retried, and the existing VMU loaded. Physical power-loss recovery and interruption across a logical multi-write save remain unverified.
- **Alpha setup and gameplay.** The [Windows source Alpha 0.1.0-alpha.1](https://github.com/matrixblad77/mtg-dreamcast-recomp-alpha/releases/tag/v0.1.0-alpha.1) passed a clean-build smoke test. Windows setup preview 2 passed a fresh-folder build on the test PC. Alpha 4 rebuilt from an Alpha 3 profile, preserved the import, save, settings and bindings, and reloaded into playable Training. Other Alpha checks covered Deck Building, starter confirmation and fresh-launch VMU persistence.
- **English development build.** Three reported loading transitions passed. The Digiplanet intro rendered correctly, and the five starting-deck rows displayed their English color names. The [card-face audit](findings/CARD-FACE-LOCALIZATION-AUDIT.md) documents the scope and limits of that visual review.
- **Campaign checkpoints.** The scripted Yeluk save-and-reload route passed. Recorded Harkoon and Ashuza wins included assisted runs. An unassisted Vestas win saved and reopened into Ashuza. Vice at Murg resumed in place and reached a defeat screen on Windows 10 with FSR 1 Off. Later campaign gates, victory rewards for that Vice route, and the ending still need direct evidence.
- **Display and controls.** Earlier Windows 10 checks verified cursor visibility and Alt+Tab behavior, Training Field pointing and hand scrolling in 16:9 Expanded, and attacker and blocker hover in both 4:3 Original and 16:9 Expanded. These checks covered specific screens, configurations, and input devices.

See [project status](STATUS.md) and the [development handoff](AI_HANDOFF.md) for more test details.

## Longer-term work

- **Graphics and presentation.** Research wider HUD placement and the reported 16:9 match-start side bars while preserving safe margins, readability, and original card proportions. Compare renderer-compatible MSAA, FXAA and SMAA, evaluate FSR 1 under controlled conditions, and assess DLSS feasibility when accurate depth and motion data are available. Measure CPU, GPU, memory, output and internal resolution separately. [Graphics quality and presentation plan](GRAPHICS-QUALITY-AND-PRESENTATION.md)
- **Content and tools.** Keep the human-reviewed English translation baseline and translator credit. Investigate editable deck formats, deck sharing, localization, tutorial video enhancements and mods once their formats and validation rules are understood. Keep Japanese and English profiles separately verified. A save-state option depends on a tested restore across duels and module transitions. Multiplayer remains exploratory.
- **Seven external BIN modules.** Translating them to native code remains optional future research. The existing interpreter fallback continues to run disc-loaded code, and the Beta and stable releases do not depend on completing this work.
