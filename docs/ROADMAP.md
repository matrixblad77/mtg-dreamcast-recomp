# Player roadmap

## Graphics controls and deferred compatibility work

- Evaluate whether to add a V-Sync On/Off option as a future **Graphics** setting; the game does not currently expose one. Keep the existing Frame Rate selector (Auto/60 FPS) and FPS counter in Graphics, not General. Consider frame-time/frame-pacing diagnostics and test tearing, input latency, refresh matching and game-speed/audio behavior before implementation. See [Graphics quality and presentation](GRAPHICS-QUALITY-AND-PRESENTATION.md).
- Retain the owner's intermittent NVIDIA display-driver recovery reports, including a Vulkan device-loss result at a fence wait, as a deferred graphics/driver compatibility investigation. The owner suspects an unused Xbox controller may auto-power-off after roughly 15 minutes, but this was not confirmed at incident time and is not established as a cause. Preserve the hypothesis for a future controlled test; do not let repeated speculative investigations interrupt HD texture completion.

## What works today

- [v0.9.15-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.15-beta) adds Vulkan failure details to Support Reports. A fresh-profile Training check passed on Windows 11 AMD.

- [v0.9.13-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.13-beta) adds dated support logs and stops playback on fatal Vulkan errors.

- [v0.9.12-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.12-beta) fixes card Info navigation and adds a confirmed settings reset.

- [v0.9.11-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.11-beta) combines the mouse settings and adds map and card Command cursor coverage.

- [v0.9.10-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.10-beta) simplifies mouse settings and gives held controller input priority. New profiles use the animated game cursor by default.

- [v0.9.9-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.9-beta) adds the optional idle demo setting and fixes mouse-only loading and animated-cursor movement in town after Training, the opening hand and Deck Building.

- The [Windows v0.9.8-beta mouse update](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.8-beta) groups settings and supports direct card clicks in Deck Building → Edit. Expanded mouse targeting remains specific to supported screens.

- The [public Windows v0.9.7-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.7-beta) includes staged VMU writes and per-card locking. Windows 10 checks passed for save and reload, blocked replacement and Windows alias locking. POSIX support, physical power-loss recovery and interruption across a logical multi-write save remain unverified. [Write safeguards and tests](VMU-INTEGRITY.md)

- Trophies has a dedicated settings tab with separate popup and sound switches and a Locked or Earned status for Practice Pays Off.

- The Windows x64 Beta imports English v1.2, builds the game locally, and reopens from imported data. The source-build setup remains available.
- Tested gameplay includes Deck Building, Training, the no-input demo, save and reload, a sampled campaign duel, and the first tutorial video. The original 4:3 display remains the baseline.

- v0.5.0-beta adds a binding-aware Deck Building Exit prompt, horizontal wheel navigation in the hand and action selector, and direct save confirmation clicks.

- **RecompLauncher catalog listing.** The project is now listed in the [public RecompLauncher catalog](https://recomplauncher.com/game/mtg-dreamcast-recomp). Easy Setup has been available since v0.4.0-beta. First import, Play and an update with the GDI unavailable passed in the Windows 10 client.

## Completed milestone

**Windows 10 profile and save baseline passed.** A disposable profile kept its import, VMU, settings and bindings through migration. Fresh-process save reload passed, including the recorded campaign checkpoints. A verified backup restored into a separate folder and loaded successfully in v0.9.6-beta. The restore check also rejected a corrupt backup before touching the target. v0.9.7-beta upgrade, incomplete-package rejection and rollback passed. A separate test stopped RecompLauncher Setup during compilation, retried successfully, and loaded the existing VMU. [Verification details](STATUS.md#profile-and-save-verification)

<a id="next-five-milestones"></a>

## Next milestones

1. **Continue community Beta testing.** Collect reports from standalone and RecompLauncher catalog users.
2. **Fix player-reported blockers first.** Reproduce slower game speed with the FPS counter and audio observations. Target real control, display, loading and save regressions as testers find them.
3. **Polish common setup and gameplay.** Verify supported graphics and controller options, fix confusing text, and assess CHD imports alongside the verified English v1.2 GDI.
4. **Expand trophies and content tools as gameplay stabilizes.** Verify eligible unlocks and build editable deck and localization formats in stages. [Trophy ideas](TROPHY-IDEAS.md)

## Beta qualification and coverage

Windows 10 x64 qualification passed for v0.9.7-beta. Standalone setup and optional RecompLauncher Easy Setup passed, including actual NVIDIA hardware Vulkan Play. VMU save and reload, write protection, locking, upgrade, failed-package protection, rollback and v0.9.6-beta save compatibility passed. Windows 11 qualification of v0.9.7-beta remains pending. [Windows test scope](STATUS.md#v097-beta-windows-qualification) Campaign playtest matches are paused. Existing evidence remains available for focused checks. Later campaign areas, the ending and a separate Windows 11 compatibility check remain outside current coverage.

### Recorded tests

1. **Passed on Windows 10.** Alpha 4 setup rebuilt from an Alpha 3 profile and preserved the import, save, settings and bindings. The same save reloaded and reached playable Training.
2. **PASS for the scripted Yeluk save-and-reload route.** Harkoon reached the rewards screen, the committed VMU reloaded into Magic Heart, and Vestas reached playable gameplay. **PASS** for the assisted Harkoon victory, save reload, post-victory dialogue and the newly unlocked Mana Stones rematch. **PASS** for an unassisted Vestas win, VMU save and Ashuza opening after reload. **PASS** for the assisted Ashuza win, reward reload and Element opening. A pre-win comparison already opened the same Forest route. **NEEDS MANUAL TEST** for later campaign gates.
3. Confirm install, upgrade, reload, and the advertised controls and display modes on another supported Windows PC. Windows 11 testing remains deferred.
4. **Completed with a player loss.** The live Vice duel at Murg resumed in place and reached the game’s defeat screen on Windows 10 with FSR 1 Off. Victory rewards and post-win persistence still need direct evidence. [Vice verification](STATUS.md#murg-vice-live-duel-resume)

Optional upscaling, trophies, and mods can continue during beta. Each distributed Beta update increments the main version. Use a patch increment for fixes and a minor increment for feature releases while the project remains in Beta.

Use a plain version tag such as `v1.0.0` and a clear asset name such as `MTG-Dreamcast-Recomp_Windows-x64_v1.0.0.zip` for the stable release.

## Tutorial video research

Optional enhancements to the tutorial videos are being explored separately. The beta continues to use the tutorial videos from the English v1.2 patch. [Tutorial video research](TUTORIAL-VIDEO-ENHANCEMENT.md)

## Now

**HD Texture Enhancement — In Progress.** The external partial 1080p 4× Sharp and 4K 8× Sharp profiles each contain 302 verified replacements for the same 302 runtime hashes. All 19 Batch 7 illustrations passed runtime testing at both scales, bringing the total to 69 AI-enhanced standalone card illustrations. Hammer of Bogardan continues to use its approved 4× result in both profiles, with the 8× fallback smoke-tested. Three non-AI full card faces and three additional non-AI UI textures are also integrated. Continue discovery with card art, creatures, spell effects, and duel visuals. Game-wide texture coverage remains unmeasured. [Texture development status](STATUS.md#hd-texture-enhancement)

1. **Keyboard and controller.** Reuse the 8BitDo Xbox-mode checks for Training and Deck Building, including saving remaps through Controls and restarting the player. Check other controller models or layouts when testers report issues. Mouse confirm, back and scroll have passed checks in town, Deck Building and card details.
2. **Original 4:3 and true widescreen.** Keep the verified 4:3 fallback while testing scene framing and menu legibility at 16:9.
3. **Standalone Beta.** Keep the [setup guide](INSTALL-WINDOWS.md) aligned with the current v0.9.15-beta download and verify upgrade paths as reports come in.

**Mouse cursor visibility.** The Windows pointer can appear alongside the blue game cursor. The gameplay visibility switch passed Windows 10 testing for both settings and Alt+Tab in the published v0.8.1-beta ZIP. Experimental mouse-motion highlighting passed in Magic Heart’s Command menu after resizing and in 16:9 Expanded. Lydar Forest and Camat Island kept their encounter controls. Town pointing shipped as an opt-in setting in v0.9.0-beta after exact-package tests. A second town Command layout remains unverified. A separate Deck Building action-carousel pointer preference passed targeted Windows 10 checks in development. Training hand Command now has direct Info clicks. The free blue cursor prototype covers the title menu, the active memory-card slot, and verified duel and save confirmation menus. Press Start supports the experimental cursor and the opening movies can be skipped. Training Field inspection uses the live battlefield card targets. Training Field pointing and hand scrolling passed in 16:9 Expanded, including Field inspection during Beginning of Combat. Attacker and blocker hover passed in 4:3 Original and 16:9 Expanded on Windows 10. Expanded Field hover reaches the sides. Collect feedback from more physical controllers and target the remaining mouse gaps that testers encounter. Keep wheel navigation for cards in hand and show the Windows pointer where native pointing is still being added.

## Longer-term details

1. **Widescreen presentation and transition polish.** Extend 16:9 coverage carefully and verify scene transitions. The owner observed a brief black-side-bar flash during the coin-flip/start-of-match transition in 16:9 Expanded; it lasts about a second before the correct 16:9 view returns and has not yet been independently reproduced. Investigate viewport/aspect-ratio handoff without regressing supported scenes. Review whether selected HUD elements should use more of the wider layout while retaining comfortable safe margins, original proportions and the 4:3 fallback. Verify 16:10 and 21:9 separately before offering them. [Graphics quality and presentation plan](GRAPHICS-QUALITY-AND-PRESENTATION.md)
**Full-card Info presentation (future screen-quality requirement).** Improve the close-up Info view for **every card available in the game**, not only selected examples. Display the complete real card face—artwork, exact name, mana symbols/cost, type line, rules text, power/toughness and other applicable elements—with clean, readable text and no avoidable pixelation. Audit source assets, text/data resources, runtime mapping, render targets, sampling and layout. Preserve the card's portrait proportions; use the wider 16:9 canvas around it rather than stretching the card. Never use AI-generated or guessed lettering. Prefer exact game text/data rendered cleanly and treat artwork/frame enhancement separately. Validate the full card inventory plus representative difficult layouts and long text. Keep the original view if a faithful improvement cannot be verified. [Graphics quality and presentation plan](GRAPHICS-QUALITY-AND-PRESENTATION.md)
2. **Graphics quality and anti-aliasing (future investigation).** Audit the renderer and compare supported MSAA sample counts with post-process FXAA and SMAA. Check edge quality, sharpness of card text and HUD, visual artifacts, memory use and performance before choosing an approach. Keep FSR 1 experimental and optional until controlled comparisons support a stronger recommendation. Assess DLSS Super Resolution only after confirming that the renderer can provide the required accurate depth, motion vectors, frame jitter and integration resources; this is a feasibility question, not a promised feature. [Graphics quality and presentation plan](GRAPHICS-QUALITY-AND-PRESENTATION.md)
3. **Possible future work: native-module translation — no commitment.** This would require substantial additional AI-assisted engineering and verification. Current development effort is focused on campaign coverage, trophy-event observations and Windows compatibility, so it may not be feasible to undertake. The interpreter fallback continues to run disc-loaded code. This is not an active milestone, promised player-facing feature, or Beta/stable-release requirement.
4. **Deck sharing and English polish.** Start with decks made from existing cards. Review translation changes in-game, preserve the fan translation baseline, and investigate card, art and booster mods after the formats are understood.
5. **Illustrated player guide (later).** Write a human-reviewed, AI-assisted walkthrough covering first setup, controls, Training and a first duel. Keep a GitHub-readable guide and a downloadable tutorial PDF in sync, with original or expressly cleared artwork.
6. **Repository presentation refresh (later).** Consider an original project logo/wordmark and compact README header, plus a small, curated set of gameplay and settings images. Keep the page clean, scannable and accessible; use any owner-supplied visual reference as inspiration rather than copying it. Use only original or properly cleared artwork.
