# Magic: The Gathering · Dreamcast Recompilation

A community Windows port of the 2001 Dreamcast game. Bring your own game disc and use the English v1.2 fan translation for the supported build.

**Alpha testing · v0.1.0-alpha.1 · Windows x64**

[**Download Windows Setup Preview 2**](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.1.0-alpha.1/mtg-windows-setup-preview-2.zip) · [All versions](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases) · [Changelog](CHANGELOG.md) · [Report an issue](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)

## Install on Windows

[Prepare your English v1.2 disc](docs/INSTALL-ENGLISH-TRANSLATION.md) · [Git, GitHub Desktop, source ZIP and developer guide](docs/INSTALL-SOURCE.md)

| Method | Start here |
|---|---|
| **Windows setup EXE** | [Download Setup Preview 2](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.1.0-alpha.1/mtg-windows-setup-preview-2.zip), extract the ZIP, and open `MTG-Alpha-Setup.exe`. |
| **PowerShell, Command Prompt or Git Bash** | [Copy the commands for your shell](docs/INSTALL-WINDOWS.md). |
| **Git or source ZIP** | [Build from a checkout or the current source ZIP](docs/INSTALL-WINDOWS.md#git-source-checkout). |
| **Portable player in development** | The bundled local build and startup passed in a clean offline Windows Sandbox. Setup Preview 2 is the available download and uses the developer tools in the setup guide. |

Keep the English v1.2 GDI and its six tracks together. Choose **Build game**, then **Open launcher**. See the [build requirements and Japanese-disc patching steps](docs/WINDOWS-SETUP.md). New tested packages will appear on [GitHub Releases](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases) with their own version and notes.

## What you can play today

You can start a new game, pick a starter deck, save and return to town, edit a deck, and play Training. The project owner completed a full Training match without issues. Other players' reports are welcome, especially on different PCs and controllers. Campaign and wider compatibility testing are still in progress.

| Alpha check | Observed result |
|---|---|
| Deck Building | Opened the 40-card deck and reached Edit. |
| Training | Reached **YOU WIN!** in a development test from the imported copy. |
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

## Graphics settings

Keep the original 4:3 shape. Start at **Original** resolution and try **2×** internal resolution if play stays smooth. Window and fullscreen control how the game is displayed. Anti-aliasing and optional FSR and DLSS are tracked in the [graphics roadmap](docs/ROADMAP.md#later).

## Progress

![Project dashboard with Windows Alpha milestones and checklist percentages](docs/assets/progress.svg)

**Historical freeze checks:** 3/3 passed on the English source Alpha. The [development status](docs/STATUS.md) explains what has been tested and what still needs work. See the [changelog](CHANGELOG.md) for recent results.

## What’s next

- **Now** Resolve distribution for the independently qualified Windows player and continue mouse remapping.
- **Next** Test optional RecompLauncher Easy Setup and start the [24-trophy draft](docs/TROPHY-IDEAS.md) by connecting the verified Training win to the first unlock.
- **Later** Return to true widescreen once the camera can widen without stretching text. Continue native module work, deck sharing and English polish.

[Full player roadmap](docs/ROADMAP.md)

## Credits

**AstralLee (AstraleAmalthea)** created the English fan translation used as the baseline. [Translation project and v1.2 patch](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

- [Dreamcomp](https://github.com/danielgomesvieira2000/dreamcomp) and [dream-recomp](https://github.com/phobos665/dream-recomp) provide the porting framework, translator and runtime.
- [SDL](https://github.com/libsdl-org/SDL), [RmlUi](https://github.com/mikke89/RmlUi) and [libchdr](https://github.com/rtissera/libchdr) provide framework components.
- [Universal Dreamcast Patcher](https://github.com/DerekPascarella/UniversalDreamcastPatcher) is a separate tool for applying the translation. [Flycast](https://github.com/flyinghead/flycast) supplied a reference for visual comparisons.

The project’s original port code is covered by [GPL-2.0](LICENSE). Magic: The Gathering and the original game assets belong to their respective rights holders. The project is unofficial and AI-assisted.
