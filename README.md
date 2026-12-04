# Magic: The Gathering · Dreamcast Recompilation

A Windows source Alpha of the 2001 Dreamcast game, using the English v1.2 fan translation as the first supported build input. Dreamcomp recompiles the main executable, runs disc-loaded modules through its interpreter, and provides the launcher and settings overlay.

[**Download Windows Setup Preview 2**](https://github.com/matrixblad77/mtg-dreamcast-recomp-alpha/releases/download/v0.1.0-alpha.1/mtg-windows-setup-preview-2.zip) · [Alpha release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp-alpha/releases/tag/v0.1.0-alpha.1) · [Manual build](docs/ALPHA.md) · [Report an issue](https://github.com/matrixblad77/mtg-dreamcast-recomp-alpha/issues/new/choose)

## Try the Windows Alpha

1. Extract the entire Windows Setup ZIP to a writable folder.
2. Open `MTG-Alpha-Setup.exe`, review the [build requirements](docs/WINDOWS-SETUP.md), and select your own English-patched v1.2 GDI. If you have the original Japanese GDI, the guide walks through patching a separate copy.
3. Choose **Build game**, then **Open launcher** when it finishes. Keep the GDI and its tracks together and available during play.

The wizard builds the executable on your PC and requires the developer tools listed in the guide. The prebuilt player with one-time import is in development and has passed local launch and update tests. Setup does not supply the game or the English patch. Use a legally obtained copy of the game.

## What you can play today

You can start a new game, pick a starter deck, save and return to town, edit a deck, and play Training. The project owner completed a full Training match without issues. Other players' reports are welcome, especially on different PCs and controllers. Campaign and wider compatibility testing are still in progress.

| Alpha check | Observed result |
|---|---|
| Deck Building | Opened the 40-card deck and reached Edit. |
| Training | Passed loading and the coin toss, then opened a card’s rules panel. |
| Automatic demo | Started without input and played a land. |
| Save and reload | Created a VMU save, chose a starter deck and reloaded into town on a fresh launch. |
| Intro and deck names | Verified the Digiplanet animation and all five starting-deck colors. |

Verified on Windows 10 Pro 64-bit build 19045, Core i5-7600K, GeForce RTX 2080 Super and 32 GB RAM. The current display preserves original 4:3. Dreamcomp provides window mode, internal render scaling and an in-game settings overlay.

## Screenshots

<table>
<tr>
<td><img src="assets/screenshots/training.png" width="300" alt="Training match in the main phase with a Mountain on the battlefield"><br>Training match</td>
<td><img src="assets/screenshots/town-menu.png" width="300" alt="Town menu with Deck Building, Card Collection, Training and Options"><br>Town menu</td>
<td><img src="assets/screenshots/deck-building.png" width="300" alt="Deck construction screen with the Edit action selected"><br>Deck Building</td>
</tr>
</table>

## Progress

![Project dashboard with Windows Alpha milestones and checklist percentages](docs/assets/progress.svg)

**Historical freeze checks:** 3/3 passed on the English source Alpha. The [development status](docs/STATUS.md) explains what has been tested and what still needs work. See the [changelog](CHANGELOG.md) for recent results.

## What’s next

- **Now** Finish portable setup checks and plan mouse remapping after successful town, card detail and Deck Building tests.
- **Next** Test optional RecompLauncher Easy Setup and start with one verified event for both local and launcher trophies.
- **Later** Return to true widescreen once the camera can widen without stretching text. Continue native module work, deck sharing and English polish.

[Full player roadmap](docs/ROADMAP.md)

## Credits

**AstralLee (AstraleAmalthea)** created the English fan translation used as the baseline. [Translation project and v1.2 patch](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

- [Dreamcomp](https://github.com/danielgomesvieira2000/dreamcomp) and [dream-recomp](https://github.com/phobos665/dream-recomp) provide the porting framework, translator and runtime.
- [SDL](https://github.com/libsdl-org/SDL), [RmlUi](https://github.com/mikke89/RmlUi) and [libchdr](https://github.com/rtissera/libchdr) provide framework components.
- [Universal Dreamcast Patcher](https://github.com/DerekPascarella/UniversalDreamcastPatcher) is a separate tool for applying the translation. [Flycast](https://github.com/flyinghead/flycast) supplied a reference for visual comparisons.

The project’s original port code is covered by [GPL-2.0](LICENSE). Magic: The Gathering and the original game assets belong to their respective rights holders. The project is unofficial and AI-assisted.
