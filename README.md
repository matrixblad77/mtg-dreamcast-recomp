# Magic: The Gathering · Dreamcast Recompilation

An unofficial native Windows x64 port of the 2001 Dreamcast game. Setup uses your own English v1.2 game disc to generate and build the native player on your PC. The player uses Dreamcomp for graphics, audio, controllers and VMU saves. An emulator installation is unnecessary.

[**Download v0.4.0-beta for Windows x64**](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.4.0-beta/Magic-The-Gathering-Recomp-v0.4.0-beta-Windows-x64.zip) · [Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.4.0-beta) · [Previous Beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.3.0-beta)

**EARLY BETA — TESTING IN PROGRESS.** Standalone Setup and optional RecompLauncher are available in the same ZIP. The release was tested on Windows 10 with hardware Vulkan.

[Install and play](#install-and-play) · [Current milestones](#current-milestones) · [What still needs work](#what-still-needs-work) · [Report a problem](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)

## Install and play

**What you need.** A Windows x64 PC with a Vulkan-capable graphics driver, plus your own English v1.2 GDI and all six tracks. If you have the Japanese v1.011 original, use Setup’s English patch guide to prepare a separate copy.

1. Extract the entire ZIP and open **MTG-Player.exe**.
2. Select the English v1.2 **.gdi** with its six tracks beside it.
3. Choose **Build game**, then **Start Game** in Dreamcomp. The first build takes several minutes. Later launches use the local import.

**Prefer RecompLauncher?** In Developer tools, use **Add a build** and select the extracted folder. Easy Setup accepts an already-patched English v1.2 GDI. RecompLauncher keeps its own import, save and settings in a separate profile. [Windows Setup, RecompLauncher and command-line instructions](docs/INSTALL-WINDOWS.md)

<p><img src="assets/screenshots/yeluk-16x9.png" width="760" alt="Yeluk campaign duel with more battlefield visible beside the original HUD in 16:9 mode"><br>Yeluk campaign duel with 16:9 Expanded enabled.</p>

## Current milestones

| Milestone | What has been completed |
| --- | --- |
| **Native Windows player** | The main game runs as a Windows executable generated locally from the Dreamcast program. Disc-loaded code uses interpreter fallback in the port. |
| **Original loading freeze fixed** | **3 of 3 checks passed.** Deck Building reaches Edit, Training reaches a playable duel, and the title-screen demo starts unattended. |
| **Gameplay and saves** | Starter deck selection, deck editing, new VMU saves, and reload passed. A full Training match reached the result screen. In campaign testing, a Vestas win under normal duel rules survived save and reload, and Ashuza reached its opening hand on Alpha 4. |
| **One-time disc import** | Windows Setup verifies and copies an English v1.2 GDI and six tracks. The Beta built, played and reopened from this retained copy with the disc files unavailable. The optional English patch guide supports owners of the original Japanese v1.011 disc. |
| **Controls and fast-forward** | Keyboard, controller and mouse actions can be remapped. Left click confirms, right click goes back, and the mouse wheel navigates supported menus. Hold F8 or R3 by default for adjustable fast-forward at 2×, 3×, or 4×. |
| **Graphics and presentation** | Original 4:3 is the default. 16:9 Expanded shows more of supported Training and campaign battlefields. The interface and card panels retain their proportions. Stretch, custom window sizing, borderless fullscreen and internal resolution scaling are available. The Digiplanet intro rendering fix and English starter-deck labels passed targeted checks. |
| **Optional RecompLauncher** | Available in v0.4.0-beta. First import, local build and Play passed in the client. A test update rebuilt from the retained import and preserved the save and settings with the original disc files unavailable. |

![Progress dashboard showing verified milestones and checklist percentages](docs/assets/progress.svg)

The dashboard percentages measure individual test checklists. Core startup, save and reload passed **3/3**. The original loading freeze checks passed **3/3**. Full native dispatch has passed **0/7** external-module checks so far.

## What’s in the Windows download

- **`MTG-Player.exe`** gives you a graphical disc import, local build and launch.
- **Bundled tools and runtime** handle compilation, graphics, audio, controls and VMU saves. The standard setup needs no separate development tools.
- **Documentation, notices and corresponding source** cover the Windows tools, supported game input and port code. After building, **Open code folder** shows the C++ generated on your PC.

Bring your own game disc. The game files, fan translation patch, generated game code and saves stay on your PC.

Back up the player profile and VMU before updates. Normal VMU saving is supported. Trophies, cheat eligibility and save states are planned. Rewind is excluded. Preview builds can have gameplay or compatibility issues. [Save backup and issue reporting](docs/INSTALL-WINDOWS.md#back-up-and-restore-saves)

## What still needs work

| Area | Remaining work |
| --- | --- |
| **Gameplay and compatibility** | Test later campaign paths, more tutorials and card effects, and more Windows PCs and physical controllers. The earlier Windows 11 result covered import and startup on a development package. |
| **Recompiler** | Verify native dispatch for each external executable module and keep testing the scenes that load and replace those modules. |
| **Graphics and input** | Extend 16:9 scene coverage, validate more aspect ratios and refine mouse behavior. Evaluate spatial FSR first. Temporal FSR and DLSS are research items. |
| **Trophies and save states** | Prove a duel-result signal and ship one offline trophy first. Test eligibility and state restores while keeping ordinary VMU saving independent. |
| **Text, mods and deck tools** | Review incomplete English labels, card text and embedded Japanese. Validate deck import and export before expanding to editable card, art and booster data. |

[Detailed roadmap](docs/ROADMAP.md) · [Verification history](docs/STATUS.md) · [Changelog](CHANGELOG.md)

## Screenshots

<table>
<tr>
<td><img src="assets/screenshots/training.png" width="300" alt="Training match in the main phase with a Mountain on the battlefield"><br>Training match</td>
<td><img src="assets/screenshots/town-menu.png" width="300" alt="Town menu with Deck Building, Card Collection, Training and Options"><br>Town menu</td>
<td><img src="assets/screenshots/deck-building.png" width="300" alt="Deck construction screen with the Edit action selected"><br>Deck Building</td>
</tr>
</table>

## Credits

**AstralLee (AstraleAmalthea)** created the English fan translation used as the baseline. [Translation project and v1.2 patch](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

- [Dreamcomp](https://github.com/danielgomesvieira2000/dreamcomp) and [dream-recomp](https://github.com/phobos665/dream-recomp) provide the porting framework, translator and runtime.
- [SDL](https://github.com/libsdl-org/SDL), [RmlUi](https://github.com/mikke89/RmlUi) and [libchdr](https://github.com/rtissera/libchdr) provide framework components.
- [Universal Dreamcast Patcher](https://github.com/DerekPascarella/UniversalDreamcastPatcher) is a separate tool for applying the translation. [Flycast](https://github.com/flyinghead/flycast) supplied a reference for visual comparisons.

The project’s original port code is covered by [GPL-2.0](LICENSE). Magic: The Gathering and the original game assets belong to their respective rights holders. The project is unofficial and AI-assisted.

[Report a problem](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)
