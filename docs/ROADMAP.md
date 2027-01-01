# Development roadmap

## Native trophies in progress

All 24 development trophies have native triggers and automated tests. Recorded blocks, a saved deck edit and two live 2× awards through RecompLauncher have been checked. The five-lesson run and standalone restart passed. Continue with additional removal spells, live campaign reward timing, distinct Training wins and physical controller prompts. Manual profile transfer to the portable client passed for a town award and, separately, two tutorial awards with five lesson records. Recheck both launch paths on the release candidate and qualify any supported cloud transfer separately. Keep the milestone open until release review. [Verification matrix](TROPHY-VERIFICATION.md)

## Ongoing — Community Beta Testing & Stabilization

[v0.9.20-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.20-beta) is the current published Windows Beta. Play normally and report problems using the project's existing reporting instructions and Support Reports. A short report from ordinary play is enough to start.

Reproduce reported issues before choosing fixes. Prioritize verified crashes, freezes, gameplay bugs, save or load regressions, control issues, and compatibility failures. Community testing continues during planned development. Serious reproducible regressions take priority when reported. **Graphics & Presentation** shipped its scoped changes in v0.9.18-beta.

## Follow-up for v0.9.19-beta

Collect reports of any remaining missing text and input regressions.

## Completed — HD Texture Enhancement

HD texture enhancement is **complete for the approved public release scope**. Both optional packs are available from the [v0.9.16-beta.3 release](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.16-beta.3).

| Profile | Intended display | Verified replacements |
| --- | --- | ---: |
| 4× Sharp | 1080p | 1,385 |
| 8× Sharp | 4K | 1,316 |
| Total across both profiles | | 2,701 |

The total counts replacements across the two profiles. Game-wide texture coverage remains unmeasured. Keep the approved fallbacks, faithful card lettering, and original sources. Original Dreamcast textures remain selectable, and the Builder can install, update, repair, replace, or remove either pack. See [project status](STATUS.md) for the texture development history and limits of coverage.

<a id="next-five-milestones"></a>

## Development milestones

1. **Graphics & Presentation — Beta scope complete.** [Qualification results](GRAPHICS-QUALITY-AND-PRESENTATION.md) cover the coin-flip fix, decode cache, presentation choices and experimental AA. Keep towns and the map centered. AMD checks remain open. MSAA, DLSS, DLAA, TAA, temporal FSR and additional aspect ratios are optional research.
2. **Input & Navigation Polish — Verified beta scope complete.** Existing Windows checks cover supported mouse, keyboard and controller routes. Wider cursor and prompt coverage is deferred. Track reproducible input issues under community stabilization. [Verification and limits](STATUS.md#input--navigation-polish-closure)
3. **Compatibility.** Broaden Windows, GPU, display, and physical-controller testing. Prioritize compatibility problems that players can reproduce.
4. **Campaign & Gameplay Verification.** Check later campaign progression, encounters, card effects, rewards, and trophies. Keep assisted tests clearly identified alongside ordinary gameplay evidence. [Trophy ideas](TROPHY-IDEAS.md)
5. **Deck Tools & Modding.** Continue editable deck, sharing, localization, and modding work as the underlying formats and validation become reliable. Preserve the human-reviewed English translation baseline and translator credit.
6. **AI-Assisted Visual Experiments.** Revisit worthwhile experiments after the immediate graphics work. Keep optional enhancements separate from routine graphics testing.

## Optional future research — not a committed milestone

Native translation of the seven external BIN modules remains an uncertain possibility, not part of the planned milestone sequence. Preserve the interpreter fallback. The Beta and stable releases do not depend on this work.

## Release and testing history

- **v0.9.18-beta.** Windows graphics update. The upgrade check reused a compatible local game object and preserved copied profile data.

- **v0.9.17-beta.** The versioned Windows package includes the Builder helper beside `MTG-Player.exe`. Fresh RecompLauncher setup and staged upgrades from beta.3 and beta.4 passed on disposable profiles. Both upgrades reused the imported data and compatible compiled game objects. Standalone Builder access and direct Play were verified. These staged tests are separate from public RecompLauncher catalog availability.
- **v0.9.16-beta.3 and beta.4.** Beta.3 released the optional HD profiles and Builder pack management. Beta.4 bundled the separate Builder helper in the Windows ZIP.
- **v0.9.15-beta.** Added Vulkan failure details to Support Reports. A fresh-profile Training check passed on Windows 11 AMD. Earlier Betas added dated support logs, improved mouse and controller behavior, and verified direct card clicks in Deck Building → Edit on supported screens.
- **Windows 10 profile and save baseline.** A disposable profile preserved its import, VMU, settings and bindings through migration. Fresh-process reload and backup restore passed, and a corrupt backup was rejected before touching the target. v0.9.7-beta upgrade, incomplete-package rejection and rollback passed. A stopped RecompLauncher compilation could be retried, and the existing VMU loaded. Physical power-loss recovery and interruption across a logical multi-write save remain unverified.
- **Alpha setup and gameplay.** The [Windows source Alpha 0.1.0-alpha.1](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.1.0-alpha.1) passed a clean-build smoke test. Windows setup preview 2 passed a fresh-folder build on the test PC. Alpha 4 rebuilt from an Alpha 3 profile, preserved the import, save, settings and bindings, and reloaded into playable Training. Other Alpha checks covered Deck Building, starter confirmation and fresh-launch VMU persistence.
- **English development build.** Three reported loading transitions passed. The Digiplanet intro rendered correctly, and the five starting-deck rows displayed their English color names. The visual checks covered selected screens and card faces.
- **Campaign checkpoints.** The scripted Yeluk save-and-reload route passed. Recorded Harkoon and Ashuza wins included assisted runs. An unassisted Vestas win saved and reopened into Ashuza. Vice at Murg resumed in place and reached a defeat screen on Windows 10 with FSR 1 Off. Later campaign gates, victory rewards for that Vice route, and the ending still need direct evidence.
- **Display and controls.** Earlier Windows 10 checks verified cursor visibility and Alt+Tab behavior, Training Field pointing and hand scrolling in 16:9 Expanded, and attacker and blocker hover in both 4:3 Original and 16:9 Expanded. These checks covered specific screens, configurations, and input devices.

See [project status](STATUS.md) for more test details, [VMU write integrity](VMU-INTEGRITY.md) for save safeguards, and the [Windows installation guide](INSTALL-WINDOWS.md) for current setup instructions.

[Included in v0.9.20-beta · Tutorial Videos](TUTORIAL-VIDEO-ENHANCEMENT.md)
