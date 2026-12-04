# Development status

![Windows Alpha progress dashboard](assets/progress.svg)

## How progress is counted

Each percentage is the number of verified passing items divided by the number of required items in that checklist, rounded to the nearest whole percent. There is no aggregate completion score. Areas without a defined checklist or comparable coverage are marked **Not yet measured**. The [status data](progress.json) holds the checklist IDs and passing items.

| Checklist | Verified |
|---|---|
| Core Alpha smoke | **3/3 (100%)**. Title menu, new VMU save, and fresh-process reload. |
| Historical loading freeze | **3/3 (100%)**. Deck Building reached Edit, Training passed the coin toss and opened Card Text, and the no-input demo played a land. |
| Native external modules | **0/7 (0%)**. Seven known `MODULE/*.BIN` files. A pass requires native dispatch for the module and a verified loading/execution test without the fallback masking missing code. The Alpha uses the interpreter for disc-loaded code. |

The freeze percentage applies to the three historical routes on the English v1.2 source Alpha. Save reload is tracked separately. Campaign completion, per-card behavior and broad hardware compatibility are still open.

## Milestones and to-do

| Status | Milestone |
|---|---|
| Verified on one Windows PC | Source Alpha boots, title menu responds, a new VMU persists across launches, and the three historical freezes pass regression checks. |
| Verified on one Windows PC | Windows setup preview 2 built the Alpha from a fresh folder using the wizard’s build script. The project owner separately completed an entire Training match without issues. |
| In progress | The experimental imported-data build booted, played the automatic demo, created and reloaded a new save and reached interactive Training with the originals unavailable. A fresh Windows rebuild from the verified package also passed. |
| Verified in development | The combined Windows setup passed a blank-folder test. It created the local copy, built the game, and reopened it with the originals unavailable. The GDI fallback passed separately. |
| Verified in a clean Windows Sandbox | Fresh tools and dependencies, six-track import and clean build, opening the imported package and a 300-frame startup with the disc files locked, and the GDI fallback. The runtime checks resumed after the build in the same guest. |
| Verified in one uninterrupted Windows Sandbox run | A fresh guest installed the tools, imported six tracks and built the game. It booted from the imported copy and opened Dreamcomp while the source files were locked. GDI fallback passed after releasing the locks. |
| Verified on one Windows PC | The imported-data build completed a full Training duel at normal speed with Windows audio active and the original files locked. It showed the post-duel rewards with zero guest traps. Audio recorded zero underruns and ten dropped blocks. |
| Verified on one Windows PC | An audio-traced replay completed the same Training match at normal speed with the disc files locked. It recorded zero drops and zero underruns. Timing for the earlier drops remains unknown. |
| Verified on one Windows PC | The imported-data build completed the Yeluk campaign duel against Harkoon through the rewards screen. The run was accelerated and muted. |
| Verified on one Windows PC | The first subtitled tutorial played at normal speed and returned to its menu with zero audio drops or underruns. Both checks ran with the original disc files locked. |
| Verified in a fresh Windows Sandbox | A local prebuilt ZIP opened Dreamcomp and booted from imported data without compilers, with the GDI and all six tracks locked. The Sandbox could not open the Vulkan game window. |
| Verified on one Windows PC | The same portable ZIP opened a game window from imported data with the GDI and six tracks locked. Startup reached 1,024 frames with clean audio at 15% volume. |
| Ready to test | A separate Windows PC without developer tools still needs to run the portable ZIP. The new test checks Start Game, locked disc files and a disposable save. |
| Verified on one Windows PC | The local portable development ZIP created its first verified import and opened the game window with the GDI and six tracks locked. Its repeat import left the existing copy in place. |
| Verified on one Windows PC | Replacing the player-only ZIP with the import-capable ZIP kept the verified import, reloaded the same disposable save and preserved settings with the GDI and tracks locked. Both ZIPs used the same executable. |
| Upcoming | Check a separate Windows PC and future updates that change the executable. Broader campaign and tutorial coverage remains open. |
| Upcoming | Identify and verify native overlay dispatch. The current interpreter keeps sampled modes playable. |
| Planned | Ship a prebuilt portable Windows ZIP and evaluate an installer with the same data import. |
| Verified on one Windows PC | With imported data and the disc files locked, original 4:3 kept town menus and the Plains Card Text panel readable. Forcing 16:9 stretched the picture. The supported fullscreen fallback keeps the original proportions with side bars. |
| Planned | Implement and validate true 16:9 camera framing and menu layout. Verify remapping, upscaling, fast-forward and save states individually. |
| Planned | Verify duel outcomes for built-in trophies and optional RecompAchievements. Evaluate optional RecompLauncher Easy Setup separately. |
| Later | Human-reviewed translation polish, an existing-card deck format, and additional mod tools after the game formats are understood. |

See the [changelog](../CHANGELOG.md) for completed work and the [Windows setup guide](WINDOWS-SETUP.md) for the current Alpha.

## Next five project goals

1. **Portable Windows Alpha.** Import the disc once, then keep game data, saves and settings through player updates.
2. **Reliable gameplay.** Cover more of the campaign, tutorials, decks and card effects, including longer audio and save checks.
3. **More native game code.** Verify each disc-loaded module on its own so fewer parts need the interpreter.
4. **Better PC controls and display.** Finish remapping and controller checks, then validate true 16:9 while keeping original 4:3.
5. **Deck mods and translation polish.** Start with decks using existing cards and review English text in the game.
