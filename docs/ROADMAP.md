# Player roadmap

## Now

1. **Easy standalone setup.** Independent Windows 11 first import and locked-disc startup passed. The graphical import prototype passed first import. Make the new local native build work without installed developer libraries, integrate it with the wizard, and check it on a clean Windows PC. Then validate an update between different player versions with saves intact and publish a versioned prerelease.
2. **Mouse and keyboard.** Mouse confirm, back and scroll have passed development checks in town, Deck Building and card details. Plan remapping and pointer selection while keeping keyboard and controller support.

## Next

1. **Optional RecompLauncher Easy Setup.** Use the same prebuilt player and local importer. Verify that setup can see all six tracks beside the GDI and that updates preserve saves. Standalone Dreamcomp launch stays available. [Easy Setup SDK guide](https://github.com/elripalda/RecompLauncher-SDK/blob/main/docs/guide.md)
2. **Local trophies and Recomp Achievements.** Use the verified Training victory and the earlier defeat to identify the game’s committed result, then use it for a local trophy and optional launcher integration. Draft around 24 trophies, with most from normal play, a few replayable challenges and no permanently missable trophies. See [Trophy ideas](TROPHY-IDEAS.md). Make local trophies work offline. Show a small corner badge with the trophy name and an original chime, with separate controls for sound and notifications. RecompLauncher achievements are in open beta for signed-in players of supported games. This port's trophy lists are planned. [RecompLauncher open beta release](https://github.com/elripalda/RecompLauncher/releases/tag/v0.95.0-beta.1)

## Later

1. **True widescreen.** Resume once a camera change shows more of the scene without stretching menus or card text. Verify 16:9 first, then 16:10 and 21:9 separately. Keep original 4:3 available.
2. **Graphics quality.** Check internal render scale and 2×/4× anti-aliasing first. The test RTX 2080 Super reports 2×, 4× and 8× support for the tested attachments. Keep 16× as an option only on compatible hardware after renderer validation. Prototype FSR 1 and check card text, menus and subtitles. Evaluate DLSS Super Resolution once suitable motion and depth data are available.
3. **More game coverage and native modules.** Verify more campaign fights, tutorials and card effects as features change. Translate disc-loaded modules and check them individually.
4. **Deck sharing and English polish.** Start with decks made from existing cards. Review translation changes in-game, preserve the fan translation baseline, and investigate card, art and booster mods after the formats are understood.
