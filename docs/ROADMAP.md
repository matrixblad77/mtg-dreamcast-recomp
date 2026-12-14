# Player roadmap

## What works today

- The Windows x64 Beta imports English v1.2, builds the game locally, and reopens from imported data. The source-build setup remains available.
- Tested gameplay includes Deck Building, Training, the no-input demo, save and reload, a sampled campaign duel, and the first tutorial video. The original 4:3 display remains the baseline.

- v0.5.0-beta adds a binding-aware Deck Building Exit prompt, horizontal wheel navigation in the hand and action selector, and direct save confirmation clicks.

- Optional RecompLauncher Easy Setup has been available since v0.4.0-beta. First import, Play and an update with the GDI unavailable passed in the Windows 10 client.

## Prioritized development plan

The Windows Beta is already published. Prioritize player-facing reliability, campaign completion and a credible Windows 11 check. Reuse completed test evidence and the current campaign checkpoint; do not restart the campaign or repeat passed tests without a specific regression reason.

1. **Stabilize the current Beta.** Address reproducible launch, save, audio, graphics, control and performance problems. The owner clarified that the apparent rendering interruption during the Vice test came from manual window-size/display-setting experimentation; it was not a confirmed game defect. Keep the display baseline stable during unrelated gameplay.
2. **Next owner session — campaign and trophy observations.** Resume from the latest campaign save and use a controller-led, normal-rule playthrough to continue toward the ending. While playing, record when draft trophy conditions occur, including the opponent/location, relevant card/action, result, rewards and save/reload changes when verified. This is evidence gathering for later trophy implementation, not a request to implement the full trophy list during the playthrough. Reuse previously verified campaign results and do not restart from the beginning.
3. **Next owner session — Windows 11 verification.** Separately test the current build on the owner's Windows 11 PC, focusing on the previously reported slowdown. Record the build, Windows/GPU driver, launch method, display settings, FPS, game speed and audio. Do not mix display-setting experiments into the controller campaign run.
4. **Qualify a stable Windows release.** After high-impact issues and the representative campaign route are addressed, verify fresh install/import, build, first launch, update preservation, core gameplay smoke tests, saves, controls and supported display modes. Retain standalone Windows Setup and optional RecompLauncher. The release does not require every card, every possible duel or unimplemented draft trophies.
5. **Implement additional trophies and other optional player features later.** Use the campaign observation notes and the existing 24-trophy draft to design targeted tests and implement trophies in a later, separately scoped effort. Deck import/export, localization tools, modding and additional graphics options can also follow when resources permit. [Trophy ideas and observation log](TROPHY-IDEAS.md)

### Resource-aware scope

Keep development in small, reviewable tasks. Prefer existing reports, the current campaign checkpoint, concise observation notes, deterministic scripts and focused tests over repeated full-game playthroughs. During the planned controller run, record useful trophy evidence as events happen without forcing replayable challenges. If an optional task becomes a major framework change or needs more testing than the project can reasonably support, document the findings and defer it rather than risking the working Beta.

## Beta qualification and coverage

The published Beta passed first import, build, play and reopen on Windows 10. Representative later campaign play and wider hardware coverage remain open. The Vice mission was completed and the next mission was reached after the owner restored display settings. The next owner session is planned to continue the campaign with a controller, record candidate trophy events, and separately verify the current build on Windows 11. These checks are planned, not yet complete.

### Recorded tests

1. **Passed on Windows 10.** Alpha 4 setup rebuilt from an Alpha 3 profile and preserved the import, save, settings and bindings. The same save reloaded and reached playable Training.
2. **PASS for the scripted Yeluk save-and-reload route.** Harkoon reached the rewards screen, the committed VMU reloaded into Magic Heart, and Vestas reached playable gameplay. **PASS** for the assisted Harkoon victory, save reload, post-victory dialogue and the newly unlocked Mana Stones rematch. **PASS** for an unassisted Vestas win, VMU save and Ashuza opening after reload. **PASS** for the assisted Ashuza win, reward reload and Element opening. A pre-win comparison already opened the same Forest route. **NEEDS MANUAL TEST** for later campaign gates.
3. Confirm install, upgrade, reload, and the advertised controls and display modes on another supported Windows PC. Windows 11 testing remains deferred.

Optional upscaling, trophies, and mods can continue during beta. Each distributed Beta update increments the main version. Use a patch increment for fixes and a minor increment for feature releases while the project remains in Beta.

Use a plain version tag such as `v1.0.0` and a clear asset name such as `MTG-Dreamcast-Recomp_Windows-x64_v1.0.0.zip` for the stable release. Stable-release qualification is based on player-facing reliability, installation, saves, representative gameplay and compatibility.

## Existing functionality and targeted follow-up

1. **Keyboard and controller.** Reuse the 8BitDo Xbox-mode checks for Training and Deck Building, including saving remaps through Controls and restarting the player. Check other controller models or layouts when testers report issues. Mouse confirm, back and scroll have passed checks in town, Deck Building and card details.
2. **Original 4:3 and true widescreen.** Keep the verified 4:3 fallback while testing scene framing and menu legibility at 16:9.
3. **Windows compatibility.** The current v0.9.5-beta remains the published early-Beta baseline. Keep the verified Windows 10 path intact and perform the planned Windows 11/Radeon check when the owner is ready.

**Mouse cursor visibility.** The Windows pointer can appear alongside the blue game cursor. The gameplay visibility switch passed Windows 10 testing for both settings and Alt+Tab in the published v0.8.1-beta ZIP. Experimental mouse-motion highlighting passed in Yeluk’s Command menu after resizing and in 16:9 Expanded. Lydar Forest and Camat Island kept their encounter controls. Yeluk pointing shipped as an opt-in setting in v0.9.0-beta after exact-package tests. A second town Command layout remains unverified. A separate Deck Building action-carousel pointer preference passed targeted Windows 10 checks in development. Training hand Command now has direct Info clicks. The free blue cursor prototype covers the title menu, the active memory-card slot, and verified duel and save confirmation menus. Press Start supports the experimental cursor and the opening movies can be skipped. Training Field inspection uses the live battlefield card targets. Training Field pointing and hand scrolling passed in 16:9 Expanded, including Field inspection during Beginning of Combat. Attacker and blocker hover passed in 4:3 Original and 16:9 Expanded on Windows 10. Expanded Field hover reaches the sides. Collect feedback from more physical controllers and target the remaining mouse gaps that testers encounter. Keep wheel navigation for cards in hand and show the Windows pointer where native pointing is still being added.

## Longer-term details

1. **True widescreen.** Extend 16:9 coverage to additional battlefields and transitions. Verify 16:10 and 21:9 separately before offering them. Keep original 4:3 available.
2. **Graphics quality.** Check internal render scale and 2×/4× anti-aliasing first. The test RTX 2080 Super reports 2×, 4× and 8× support for the tested attachments. Keep 16× as an option only on compatible hardware after renderer validation. Measure the optional FSR 1 filter and check card text, menus and subtitles. Evaluate DLSS Super Resolution once suitable motion and depth data are available.
3. **Additional native module translation — deferred possibility, not a commitment.** The interpreter fallback continues to support the disc-loaded code. Complete native translation may be reconsidered in the future, but there is no planned date, no promise and no guarantee this work will ever be undertaken. It is not a player feature or a Beta/stable-release requirement.
4. **Deck sharing and English polish.** Start with decks made from existing cards. Review translation changes in-game, preserve the fan translation baseline, and investigate card, art and booster mods after the formats are understood.
4. **Illustrated player guide (later).** Write a human-reviewed, AI-assisted walkthrough covering first setup, controls, Training and a first duel. Keep a GitHub-readable guide and a downloadable tutorial PDF in sync, with original or expressly cleared artwork.
