# Player roadmap

## What works today

- The Windows x64 Beta imports English v1.2, builds the game locally, and reopens from imported data. The source-build setup remains available.
- Tested gameplay includes Deck Building, Training, the no-input demo, save and reload, a sampled campaign duel, and the first tutorial video. The original 4:3 display remains the baseline.

- v0.5.0-beta adds a binding-aware Deck Building Exit prompt, horizontal wheel navigation in the hand and action selector, and direct save confirmation clicks.

- Optional RecompLauncher Easy Setup has been available since v0.4.0-beta. First import, Play and an update with the GDI unavailable passed in the Windows 10 client.

## Next five milestones

1. **Open the Beta to more players.** Keep the Windows ZIP, simple Setup, reporting instructions and RecompLauncher Easy Setup in sync. Prepare the catalog request and verify the artwork matches the 2001 Dreamcast game.
2. **Play more of the campaign under normal rules.** Continue from the post-Camat checkpoint through later areas. Check the ending and representative saves, rewards and recovery. Use previous assisted checks as evidence for the result and save paths.
3. **Fix player-reported blockers first.** Reproduce slower game speed with the FPS counter and audio observations. Target real control, display, loading and save regressions as testers find them.
4. **Polish common setup and gameplay.** Verify supported graphics and controller options, fix confusing text, and assess CHD imports alongside the verified English v1.2 GDI.
5. **Expand trophies and content tools as gameplay stabilizes.** Verify eligible unlocks and build editable deck and localization formats in stages. [Trophy ideas](TROPHY-IDEAS.md)

## Beta qualification and coverage

The published Beta passed first import, build, play and reopen on Windows 10. Wider Windows hardware and representative later campaign play remain open. Owners can contribute their normal gameplay tests while development focuses on controls and graphics. The separate Windows 11 check can wait until the owner is ready. Optional graphics upgrades, trophies and mods can continue after beta begins.

### Recorded tests

1. **Passed on Windows 10.** Alpha 4 setup rebuilt from an Alpha 3 profile and preserved the import, save, settings and bindings. The same save reloaded and reached playable Training.
2. **PASS for the scripted Yeluk save-and-reload route.** Harkoon reached the rewards screen, the committed VMU reloaded into Magic Heart, and Vestas reached playable gameplay. **PASS** for the assisted Harkoon victory, save reload, post-victory dialogue and the newly unlocked Mana Stones rematch. **PASS** for an unassisted Vestas win, VMU save and Ashuza opening after reload. **PASS** for the assisted Ashuza win, reward reload and Element opening. A pre-win comparison already opened the same Forest route. **NEEDS MANUAL TEST** for later campaign gates.
3. Confirm install, upgrade, reload, and the advertised controls and display modes on another supported Windows PC. Windows 11 testing remains deferred.

Optional upscaling, trophies, and mods can continue during beta. Each distributed Beta update increments the main version. Use a patch increment for fixes and a minor increment for feature releases while the project remains in Beta.

Use a plain version tag such as `v1.0.0` and a clear asset name such as `MTG-Dreamcast-Recomp_Windows-x64_v1.0.0.zip` for the stable release.

## Tutorial video enhancement (owner media preparation in progress)

The project owner is preparing five in-game tutorial videos, `TUTOR A1.SFD` through `TUTOR A5.SFD`, with AI-upscaled visuals and AI-generated English narration based on the original Japanese voice recordings. Existing English subtitles may not match the new narration word-for-word or timing-for-timing; exact alignment is not required. This work is not integrated into the game or current Beta.

After the owner supplies the completed files and authorizes integration, Codex should check the media format and Dreamcomp playback path, integrate the five converted videos into the user's local game data, and add a persistent tutorial-video setting. The intended default is the enhanced English presentation; the alternate keeps the original English-patched Dreamcast-quality video with English subtitles only and no Japanese voice-over. Preserve the current tutorial playback path. Integration and release inclusion are not guaranteed until compatibility and in-game playback are verified. See the [tutorial video enhancement plan](TUTORIAL-VIDEO-ENHANCEMENT.md).

## Now

1. **Keyboard and controller.** Reuse the 8BitDo Xbox-mode checks for Training and Deck Building, including saving remaps through Controls and restarting the player. Check other controller models or layouts when testers report issues. Mouse confirm, back and scroll have passed checks in town, Deck Building and card details.
2. **Original 4:3 and true widescreen.** Keep the verified 4:3 fallback while testing scene framing and menu legibility at 16:9.
3. **Standalone release.** The bundled v0.5.0-beta player includes 16:9 for supported battlefields, optional Stretch and custom window sizing. Keep Windows 11 testing deferred.

**Mouse cursor visibility.** The Windows pointer can appear alongside the blue game cursor. The gameplay visibility switch passed Windows 10 testing for both settings and Alt+Tab in the published v0.8.1-beta ZIP. Experimental mouse-motion highlighting passed in Yeluk’s Command menu after resizing and in 16:9 Expanded. Lydar Forest and Camat Island kept their encounter controls. Yeluk pointing shipped as an opt-in setting in v0.9.0-beta after exact-package tests. A second town Command layout remains unverified. A separate Deck Building action-carousel pointer preference passed targeted Windows 10 checks in development. Training hand Command now has direct Info clicks. The free blue cursor prototype covers the title menu, the active memory-card slot, and verified duel and save confirmation menus. Press Start supports the experimental cursor and the opening movies can be skipped. Training Field inspection uses the live battlefield card targets. Training Field pointing and hand scrolling passed in 16:9 Expanded, including Field inspection during Beginning of Combat. Attacker and blocker hover passed in 4:3 Original and 16:9 Expanded on Windows 10. Expanded Field hover reaches the sides. Collect feedback from more physical controllers and target the remaining mouse gaps that testers encounter. Keep wheel navigation for cards in hand and show the Windows pointer where native pointing is still being added.

## Longer-term details

1. **True widescreen.** Extend 16:9 coverage to additional battlefields and transitions. Verify 16:10 and 21:9 separately before offering them. Keep original 4:3 available.
2. **Graphics quality.** Check internal render scale and 2×/4× anti-aliasing first. The test RTX 2080 Super reports 2×, 4× and 8× support for the tested attachments. Keep 16× as an option only on compatible hardware after renderer validation. Measure the optional FSR 1 filter and check card text, menus and subtitles. Evaluate DLSS Super Resolution once suitable motion and depth data are available.
3. **Possible future work: native-module translation — no commitment.** This would require substantial additional AI-assisted engineering and verification. Current development effort is focused on campaign coverage, trophy-event observations and Windows compatibility, so it may not be feasible to undertake. The interpreter fallback continues to run disc-loaded code. This is not an active milestone, promised player-facing feature, or Beta/stable-release requirement.
4. **Deck sharing and English polish.** Start with decks made from existing cards. Review translation changes in-game, preserve the fan translation baseline, and investigate card, art and booster mods after the formats are understood.
5. **Illustrated player guide (later).** Write a human-reviewed, AI-assisted walkthrough covering first setup, controls, Training and a first duel. Keep a GitHub-readable guide and a downloadable tutorial PDF in sync, with original or expressly cleared artwork.
