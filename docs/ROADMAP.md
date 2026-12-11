# Player roadmap

## What works today

- The Windows x64 Alpha imports English v1.2, builds the game locally, and reopens from imported data. The source-build setup remains available.
- Tested gameplay includes Deck Building, Training, the no-input demo, save and reload, a sampled campaign duel, and the first tutorial video. The original 4:3 display remains the baseline.

## Next four development milestones

1. **Controls and timing.** Start with keyboard and controller remapping and adjustable fast-forward. Add mouse remapping, scroll sensitivity and pointer sensitivity where each applies. Verify optional save states with audio, timing, VMU and trophy eligibility checks. The project excludes rewind.
2. **Display and graphics.** Keep the original 4:3 mode and validate true 16:9 without stretching menus, card text or video. Check window modes and internal resolution, then evaluate upscaling against the renderer's inputs.
3. **RecompLauncher Easy Setup.** Test optional setup using the same Windows package and verified local import. Check all six tracks, first build, reopen and updates that preserve saves. Keep the standalone installer and Dreamcomp launcher available. [RecompLauncher SDK](https://github.com/elripalda/RecompLauncher-SDK/blob/main/docs/guide.md)
4. **Gameplay and modules.** Use player reports to guide targeted campaign, card and tutorial tests. Continue native module verification and regression tests when a change affects gameplay.

## From alpha to beta

Beta is the next testing stage once first install, updates and save reload hold up on more Windows PCs, the main controls and advertised display modes are dependable, and representative campaign play has no known progression blocker. Owners can contribute their normal gameplay tests while development focuses on controls and graphics. The separate Windows 11 check can wait until the owner is ready. Optional graphics upgrades, trophies and mods can continue after beta begins.

### Beta qualification

1. **Passed on Windows 10.** Alpha 4 setup rebuilt from an Alpha 3 profile and preserved the import, save, settings and bindings. The same save reloaded and reached playable Training.
2. **PASS for the scripted Yeluk save-and-reload route.** Harkoon reached the rewards screen, the committed VMU reloaded into Magic Heart, and Vestas reached playable gameplay. **PASS** for the assisted Harkoon victory, save reload, post-victory dialogue and the newly unlocked Mana Stones rematch. **PASS** for an unassisted Vestas win, VMU save and Ashuza opening after reload. **NEEDS MANUAL TEST** for later campaign gates.
3. Confirm install, upgrade, reload, and the advertised controls and display modes on another supported Windows PC. Windows 11 testing remains deferred.

Optional upscaling, trophies, and mods can continue during beta. Each distributed Beta update increments the main version. Use a patch increment for fixes and a minor increment for feature releases while the project remains in Beta.

Use a plain version tag such as `v1.0.0` and a clear asset name such as `MTG-Dreamcast-Recomp_Windows-x64_v1.0.0.zip` for the stable release. Zelda64Recomp puts the project, version and platform in its Windows ZIP. Ship of Harkinian puts its release name and platform in the ZIP and the numeric version on the release page. [Zelda64Recomp v1.2.2](https://github.com/Zelda64Recomp/Zelda64Recomp/releases/tag/v1.2.2) · [Ship of Harkinian 9.3.2](https://github.com/HarbourMasters/Shipwright/releases/tag/9.3.2)

## Now

1. **Keyboard and controller.** Reuse the existing input settings and test remapping first. Mouse confirm, back and scroll have passed checks in town, Deck Building and card details.
2. **Original 4:3 and true widescreen.** Keep the verified 4:3 fallback while testing scene framing and menu legibility at 16:9.
3. **Standalone release.** The bundled v0.2.0-alpha.4 player is available with 16:9 for supported battlefields, optional Stretch and custom window sizing. Keep Windows 11 testing deferred.

## Next

1. **Optional RecompLauncher Easy Setup.** Use the same standalone Windows setup and local importer. Verify that setup can see all six tracks beside the GDI and that updates preserve saves. Standalone Dreamcomp launch stays available. [Easy Setup SDK guide](https://github.com/elripalda/RecompLauncher-SDK/blob/main/docs/guide.md)
2. **Local trophies and Recomp Achievements.** Use the verified Training victory and the earlier defeat to identify the game’s committed result, then use it for a local trophy and optional launcher integration. Draft around 24 trophies, with most from normal play, a few replayable challenges and no permanently missable trophies. See [Trophy ideas](TROPHY-IDEAS.md). Make local trophies work offline. Show a small corner badge with the trophy name and an original chime, with separate controls for sound and notifications. RecompLauncher achievements are in open beta for signed-in players of supported games. This port's trophy lists are planned. [RecompLauncher open beta release](https://github.com/elripalda/RecompLauncher/releases/tag/v0.95.0-beta.1)

## Longer-term details

1. **True widescreen.** Extend 16:9 coverage to additional battlefields and transitions. Verify 16:10 and 21:9 separately before offering them. Keep original 4:3 available.
2. **Graphics quality.** Check internal render scale and 2×/4× anti-aliasing first. The test RTX 2080 Super reports 2×, 4× and 8× support for the tested attachments. Keep 16× as an option only on compatible hardware after renderer validation. Prototype FSR 1 and check card text, menus and subtitles. Evaluate DLSS Super Resolution once suitable motion and depth data are available.
3. **More game coverage and native modules.** Verify more campaign fights, tutorials and card effects as features change. Translate disc-loaded modules and check them individually.
4. **Deck sharing and English polish.** Start with decks made from existing cards. Review translation changes in-game, preserve the fan translation baseline, and investigate card, art and booster mods after the formats are understood.
