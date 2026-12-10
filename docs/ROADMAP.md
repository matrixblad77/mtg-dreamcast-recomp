# Player roadmap

## What works today

- The Windows x64 Alpha imports English v1.2, builds the game locally, and reopens from imported data. The source-build setup remains available.
- Tested gameplay includes Deck Building, Training, the no-input demo, save and reload, a sampled campaign duel, and the first tutorial video. The original 4:3 display remains the baseline.

## Next four development milestones

The build indicator is in review. The published download remains v0.2.0-alpha.1. Pick up the separate Windows 11 hardware check when the owner is ready.

1. **Gameplay and modules.** Verify more campaign duels, card effects and tutorials. Use those runs to validate native module dispatch one module at a time.
2. **Controls and timing.** Add controller and keyboard remapping, then verify adjustable fast-forward and optional save states with audio and VMU checks.
3. **Display and graphics.** Test true 16:9 with readable cards, menus and video. Verify window modes and internal resolution, then evaluate FSR 1, FSR 2/3 and DLSS against renderer requirements.
4. **Trophies and cheats.** Start with an offline Training trophy and an optional chime. Give cheat play an isolated copy and restore trophy eligibility when the player reloads their clean checkpoint. Evaluate RecompAchievements once local unlocks work.

## Now

1. **Easy standalone setup.** The bundled v0.2.0-alpha.1 player is available. The patch and update checks passed on Windows 10. The build indicator is in review and Windows 11 testing is deferred.
2. **Mouse and keyboard.** Mouse confirm, back and scroll have passed development checks in town, Deck Building and card details. Plan remapping and pointer selection while keeping keyboard and controller support.

## Next

1. **Optional RecompLauncher Easy Setup.** Use the same prebuilt player and local importer. Verify that setup can see all six tracks beside the GDI and that updates preserve saves. Standalone Dreamcomp launch stays available. [Easy Setup SDK guide](https://github.com/elripalda/RecompLauncher-SDK/blob/main/docs/guide.md)
2. **Local trophies and Recomp Achievements.** Use the verified Training victory and the earlier defeat to identify the gameâ€™s committed result, then use it for a local trophy and optional launcher integration. Draft around 24 trophies, with most from normal play, a few replayable challenges and no permanently missable trophies. See [Trophy ideas](TROPHY-IDEAS.md). Make local trophies work offline. Show a small corner badge with the trophy name and an original chime, with separate controls for sound and notifications. RecompLauncher achievements are in open beta for signed-in players of supported games. This port's trophy lists are planned. [RecompLauncher open beta release](https://github.com/elripalda/RecompLauncher/releases/tag/v0.95.0-beta.1)

## Later

1. **True widescreen.** Resume once a camera change shows more of the scene without stretching menus or card text. Verify 16:9 first, then 16:10 and 21:9 separately. Keep original 4:3 available.
2. **Graphics quality.** Check internal render scale and 2Ã—/4Ã— anti-aliasing first. The test RTX 2080 Super reports 2Ã—, 4Ã— and 8Ã— support for the tested attachments. Keep 16Ã— as an option only on compatible hardware after renderer validation. Prototype FSR 1 and check card text, menus and subtitles. Evaluate DLSS Super Resolution once suitable motion and depth data are available.
3. **More game coverage and native modules.** Verify more campaign fights, tutorials and card effects as features change. Translate disc-loaded modules and check them individually.
4. **Deck sharing and English polish.** Start with decks made from existing cards. Review translation changes in-game, preserve the fan translation baseline, and investigate card, art and booster mods after the formats are understood.
