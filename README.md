# Magic: The Gathering · Dreamcast Recompilation

An unofficial Windows x64 recompilation of the 2001 Dreamcast game. The Windows Beta supports the English v1.2 fan translation and builds a native player locally from your own game disc.

[**Download Windows Beta 1**](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.2.0-beta.1/Magic-The-Gathering-Recomp-v0.2.0-beta.1-Windows-x64.zip) · [Release notes and older builds](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases)

**EARLY BETA — TESTING IN PROGRESS.** v0.2.0-beta.1 passed first import, build, launch and reopen on Windows 10 with hardware Vulkan. [Beta release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-beta.1) · [Previous Alpha 4](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.4)

## Project progress

![Progress dashboard showing verified milestones and checklist percentages](docs/assets/progress.svg)

| Area | Current state |
| --- | --- |
| **Original loading freeze** | **3 of 3 checks passed.** Deck Building opens, Training reaches a playable match, and the title-screen demo starts unattended. |
| **Gameplay and saves** | Starter deck selection, deck editing, new VMU saves, and save reload passed. A full Training match reached the result screen. The Yeluk route saved and reloaded into a second duel. An assisted campaign win unlocked a Harkoon rematch that loaded on Alpha 4 after a restart. An unassisted Vestas win saved, reloaded and opened Ashuza on Alpha 4. Later campaign progression remains open. |
| **Windows setup** | Import an English v1.2 GDI once, build locally, then start or rebuild from the imported copy. Setup can guide owners of a Japanese GDI through the optional English patch. |
| **Controls** | Remap keyboard, controller, and mouse inputs. Left click confirms, right click goes back, and F8 or R3 holds fast-forward at 2×, 3×, or 4× by default. |
| **Graphics** | Original 4:3, fullscreen and internal resolution scaling are available. Alpha 4 offers 16:9 for verified battlefields. Original 4:3 stays the default, with optional Stretch and custom window sizes. |
| **Coming later** | Wider game and PC testing, native coverage for more game modules, local trophies, and deck sharing. |

The percentages in the dashboard are completion counts for specific test checklists.

## Install and play

1. Extract the entire ZIP and open **MTG-Player.exe**.
2. Keep your GDI and its six tracks together. Choose the English v1.2 disc in Setup, or choose the Japanese-disc option to prepare the English version.
3. Select **Build game**. The first build takes several minutes. Open the game launcher and select **Start Game**. Later launches use the local import.

A **Vulkan-capable graphics driver** is required for the launcher and gameplay. See the [Windows installation guide](docs/INSTALL-WINDOWS.md) for PowerShell, Command Prompt, Git Bash, or source builds.

Back up the player profile and VMU before updates. Normal VMU saving is supported. Trophies, cheat eligibility and save states are planned. Rewind is excluded. Preview builds can have gameplay or compatibility issues. [Save backup and issue reporting](docs/INSTALL-WINDOWS.md#back-up-and-restore-saves)

## Screenshots

<table>
<tr>
<td><img src="assets/screenshots/training.png" width="300" alt="Training match in the main phase with a Mountain on the battlefield"><br>Training match</td>
<td><img src="assets/screenshots/town-menu.png" width="300" alt="Town menu with Deck Building, Card Collection, Training and Options"><br>Town menu</td>
<td><img src="assets/screenshots/deck-building.png" width="300" alt="Deck construction screen with the Edit action selected"><br>Deck Building</td>
</tr>
</table>

<p><img src="assets/screenshots/yeluk-16x9.png" width="640" alt="Yeluk battle in 16:9 with extra battlefield visible beside the original HUD"><br>Yeluk campaign battle with 16:9 Expanded enabled.</p>

## Credits

**AstralLee (AstraleAmalthea)** created the English fan translation used as the baseline. [Translation project and v1.2 patch](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

- [Dreamcomp](https://github.com/danielgomesvieira2000/dreamcomp) and [dream-recomp](https://github.com/phobos665/dream-recomp) provide the porting framework, translator and runtime.
- [SDL](https://github.com/libsdl-org/SDL), [RmlUi](https://github.com/mikke89/RmlUi) and [libchdr](https://github.com/rtissera/libchdr) provide framework components.
- [Universal Dreamcast Patcher](https://github.com/DerekPascarella/UniversalDreamcastPatcher) is a separate tool for applying the translation. [Flycast](https://github.com/flyinghead/flycast) supplied a reference for visual comparisons.

The project’s original port code is covered by [GPL-2.0](LICENSE). Magic: The Gathering and the original game assets belong to their respective rights holders. The project is unofficial and AI-assisted.

[Report a problem](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)
