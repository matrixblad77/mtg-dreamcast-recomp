# Magic: The Gathering · Dreamcast Recompilation

An unofficial native Windows x64 port of the 2001 Dreamcast game, built with Dreamcomp.

**AI-assisted project:** *AI is used extensively throughout development, including software engineering, research, documentation, and HD texture enhancement. AI-assisted changes and texture results are reviewed as part of the project’s testing and quality-control process.*

<p><a href="https://recomplauncher.com/game/mtg-dreamcast-recomp"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a></p>

**Now listed in the RecompLauncher catalog.**

**Builder included with RecompLauncher updates.** Windows packages from **v0.9.16-beta.4** onward include the helper. Install or update to a package containing it when RecompLauncher offers one. Close the game, then double-click `MTG-Open-Builder.cmd` beside `MTG-Player.exe` in the installed game folder. Choose **HD textures…** to manage your packs. No separate helper download or manual copying is required. Use RecompLauncher **Play** to start the game.

**RecompLauncher Easy Setup requires an already-patched English v1.2 GDI.** Apply the patch first, then choose the patched GDI with all six tracks beside it. For guided patch setup, open `MTG-Player.exe` from the Windows ZIP. [Patch a copy of your Japanese disc](https://github.com/matrixblad77/mtg-dreamcast-recomp/blob/main/docs/INSTALL-ENGLISH-TRANSLATION.md)

**Windows 11 with AMD graphics.** On one PC, v0.9.15-beta passed a fresh-profile Training check with clear audio. An earlier v0.9.14-beta diagnostic run passed Demo Play. [Compatibility results](docs/STATUS.md#windows-11-amd-testing)

**Game disc required for first-time setup/import only.** You need your own **English-patched v1.2 Dreamcast GDI** and all **six track files** in the same folder. After the initial import, the standalone player and RecompLauncher retain the local game data for subsequent launches and updates. If you have the original Japanese v1.011 GDI, follow the English patch guide to make a separate copy. [English patch guide](docs/INSTALL-ENGLISH-TRANSLATION.md)

**AstralLee (AstraleAmalthea)** created the English fan translation used as the baseline. [Translation project and v1.2 patch](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

[**Download v0.9.21-beta for Windows x64**](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.21-beta/Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip) · [Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.21-beta) · [Previous beta (v0.9.20-beta)](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.20-beta)

**New in v0.9.21-beta** · Earn 24 [native trophies](docs/TROPHY-VERIFICATION.md) offline. **Trophies are local only. No cloud sync.** Trophy cloud support may be added in the future.

**WINDOWS 10 X64 BETA.** Install the [Microsoft Visual C++ v14 x64 Redistributable](https://aka.ms/vc14/vc_redist.x64.exe) separately if it is not already installed.

**Help test the Beta.** Start with a controller or keyboard using the default settings. Try Training, Deck Building, and a normal save and reload. For mouse controls, see [Mouse and controller settings](#mouse-and-controller-settings). If you report an issue, include the Beta version, controller model or mouse settings, display mode, and what you were doing when it happened. [Find the support logs](docs/INSTALL-WINDOWS.md#reporting-problems) · [Report a problem](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)

## Reporting a crash or freeze

You can [open a GitHub issue](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose) with the beta version, what happened and the steps to reproduce it. A log is optional.

- **Standalone player** — Paste `%LOCALAPPDATA%\MTG Dreamcast Recomp\Support Reports` into File Explorer’s address bar and press Enter.
- **RecompLauncher** — Open the installed game folder, then open `recompdata\Support Reports`.

For a crash, look for `last-failed-play-report.log`. Check that the UTC start time matches your session. For a freeze or forced close, copy `last-play-report.log` **before starting the game again**. If there’s no matching log, you can still report the problem.

Review the file, then drag it into the issue description to attach it. GitHub issues are public. Please leave out saves, disc files and personal information. [What the reports contain](docs/INSTALL-WINDOWS.md#reporting-problems)

[Install and play](#install-and-play) · [Beta features](#beta-features) · [Tutorial videos](#tutorial-videos) · [Mouse and controller settings](#mouse-and-controller-settings) · [Current milestones](#current-milestones) · [Gameplay and settings previews](#gameplay-and-settings-previews) · [What still needs work](#what-still-needs-work)

## Install and play

Play requires a Vulkan-capable graphics driver. Setup builds the native game on your PC from your disc files.

1. Extract the entire ZIP and open **MTG-Player.exe**.
2. Select the English v1.2 **.gdi** with its six tracks beside it.
3. Choose **Build game**, then **Start Game** in Dreamcomp. The first build takes several minutes. Later launches use the local import.

<p><img src="assets/screenshots/training-fsr1-16x9.png" width="760" alt="Training opening hand rendered with Expanded 16:9 and experimental FSR 1"><br>Training opening hand with Expanded 16:9 and experimental FSR 1.</p>

## HD Texture Packs

Both optional packs include card illustrations, full Card Info faces, enhanced mana symbols and other game textures. The 2,701 verified replacements are counted across profiles. Neither the [Windows application](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.21-beta/Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip) nor the [Corresponding Source](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.21-beta/Magic-The-Gathering-Recomp-v0.9.21-beta-Corresponding-Source.zip) contains the packs.

| Profile | Recommended display | Replacements | Manual download |
| --- | --- | ---: | --- |
| 4× Sharp | 1080p | 1,385 | [Single ZIP](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.16-beta.3/MTG-HD-4x-Sharp-v1.0.0.zip) |
| 8× Sharp | 4K | 1,316 | [Part .001](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.16-beta.3/MTG-HD-8x-Sharp-v1.0.0.zip.001) and [part .002](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.16-beta.3/MTG-HD-8x-Sharp-v1.0.0.zip.002) |

**New players** — Extract the Windows ZIP, open `MTG-Player.exe` and build from your own supported English v1.2 GDI with all six tracks beside it.

**Updating from v0.9.15-beta** — Back up your profile. In RecompLauncher choose **Update → Play → Finish the Update → Build Now** when prompted. Let the first local compilation finish. A valid existing import and translation are reused.

1. Close the game. Open the updated Builder and choose **HD textures…**.
2. Select a profile and click **Check release & install**. Allow verification to finish. If interrupted, retry with the same profile.
3. In **Graphics**, choose the installed profile or **Original** and restart the game. Both packs can coexist. Pack changes need no separate installer or game rebuild.

**Manual fallback** — Keep the original filenames. For 8× put **both parts** in one folder. Choose **Install / update from file…** and select the 4× ZIP or the 8× `.001` file. The Builder joins and verifies the parts automatically.

To check a download yourself, open Command Prompt in the download folder, run `certutil -hashfile "filename" SHA256` with the actual filename and compare the result with [beta.3 HD pack checksums](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.16-beta.3/SHA256SUMS.txt). Check each split part individually.

## Beta features

- **Gameplay and VMU saves** · Build and edit decks, play Training and campaign duels, and save and resume progress. This beta guards VMU writes against failed replacements and concurrent writers.
- **Display** · Original 4:3, 16:9 Expanded in supported battles (including the corrected Training coin-flip transition), optional Stretch, borderless fullscreen, custom window sizes and internal resolution scaling.
- **Controls** · Remap keyboard, mouse and controller. An 8BitDo Ultimate in Xbox mode passed controller checks in v0.9.3-beta on Windows 10. Remaps made in Controls worked after restart in both Training and Deck Building. Scroll sideways across Player’s Hand or Deck Building actions and vertically in town. Click Yes directly in the save and load prompts. [Test coverage](docs/STATUS.md)
- **FPS and scaling** · Turn on **FPS counter** in Graphics to see frame rate and game speed. **FSR 1 (experimental)** is optional spatial upscaling for enlarged output. Both default to Off.
- **Anti-aliasing (experimental)** · Choose **FXAA** or **SMAA** under **Graphics → Anti-Aliasing**; both default to Off. **Preserve Card Clarity** skips recognized card views and filters supported 16:9 battlefields. **Full Game** also filters direct game renders, including cards and menus, and may soften printed text. FSR 1 takes priority and bypasses anti-aliasing. [Coverage and limitations](docs/GRAPHICS-QUALITY-AND-PRESENTATION.md#anti-aliasing-in-v0918-beta)
- **Presentation mode** · Choose **Standard (FIFO)**, **Mailbox** or **V-Sync Off (Immediate)** in Graphics. FIFO is the default and fallback. Apply and restart to change modes; Immediate may cause screen tearing.
- **Rendering optimization** · Instruction decode caching reduces repeated interpreter decode work. Testing measured 17.1% less interpreter time across 16 expensive calls; this is not a guaranteed 17.1% increase in overall FPS or game speed.
- **Button prompts** · Deck Building Exit and Training Pass, Skip, Cancel, Read text and Back show the assigned keyboard, mouse or Xbox controls. Choose **Controls → Button prompts → Dreamcast** for the original artwork.
- **Fast-forward** · Hold F8 or R3 by default. Choose 2×, 3× or 4× in Controls.
- **Tutorial Videos** · Switch between English narration and the original Japanese voice-over under **General**.
- **Offline trophies** · Open **Settings → Trophies** for requirements, progress, popups and sound. Earning is on by default. Turn it off in **General** to pause progress and keep existing awards. Your Practice Pays Off unlock carries over. [See all 24 trophy badges and unlock requirements](docs/TROPHIES.md).
- **Setup and launch** · Import once, then play or rebuild from your local copy. Use the standalone wizard or install the game from the RecompLauncher catalog.

**Skip the opening logos and movies.** From v0.9.4-beta, press **Esc** in the game, open **General → Auto-skip startup**, switch it **On**, choose **Apply**, and restart. In v0.9.3-beta, the switch is under **Controls → Mouse options**, below **Free blue cursor**. RecompLauncher users change it inside the game window.

**Play title-screen demo.** Find it under **Settings → General**. It defaults to Off. Set it to **On** and choose **Apply** if you want the demo to start while the title screen waits at **Press Start**. Left-click exits the demo.

## Tutorial videos

Open **About Magic** from the title menu to watch the five lessons. **Enhanced English** is the default. Prefer the original Japanese voice-over? Press **Esc → General → Tutorial Videos → Original Dreamcast**, choose **Apply**, then restart the game. Both options keep the English subtitles.

**A note from me**

I upscaled all five videos, then scaled them back down to 320×240 to fit the Dreamcast video format. I did my best to keep the picture clear, but some details may still look a little blurry.

I translated the original Japanese voice-over into English and used text-to-speech for the new narration. The English subtitles are baked into the picture and come from a separate translation, so what you hear may differ from what you read. Pick whichever version you enjoy most.

[Installation and fallback](docs/TUTORIAL-VIDEO-ENHANCEMENT.md)

## Mouse and controller settings

**Added in v0.9.19-beta.** Deck registration and Rename support keyboard entry alongside mouse and controller input. The experimental **Point at deck actions** option has been removed. Use the wheel or directional controls to choose Edit, Rename or Delete. The free blue cursor remains available. On Windows, switching from the blue mouse cursor to a physical controller on Port A / Socket 1 opened the load confirmation and loaded a disposable save into town.

Open **Esc → Controls → Mouse & Cursor**. **In-game mouse controls** is On for fresh profiles and after a settings reset. It enables clicks, wheel navigation, the original animated blue cursor and town pointing on supported screens. The cursor and town pointing are not separate settings. Existing profiles keep their choices. To enable the combined setting on an older profile, turn it On, choose **Apply** and restart.

Use **Esc → General → Restore default settings** to reset game preferences in one step. Confirm and restart. Saves, imports, trophies, mods, and custom button bindings stay in place.

**Show Windows arrow** starts Off. **F9** temporarily toggles the Windows arrow. Controller input takes priority while held. Move the mouse after releasing the controller to switch back. [Installation and controls](docs/INSTALL-WINDOWS.md#mouse-options)

## Current milestones

| Milestone | What has been completed |
| --- | --- |
| **Native Windows player** | The main game runs as a Windows executable generated locally from the Dreamcast program. Disc-loaded code uses interpreter fallback in the port. |
| **Original loading freeze fixed** | **3 of 3 checks passed.** Deck Building reaches Edit, Training reaches a playable duel, and the title-screen demo starts unattended. |
| **Gameplay and saves** | Starter deck selection, deck editing, new VMU saves, and reload passed. Training reached playable matches, and an assisted win verified saving and reloading all seven reward cards. In campaign testing, a Vestas win under normal duel rules survived save and reload, and Ashuza reached its opening hand on Alpha 4. An assisted Ashuza win on Beta 0.8 saved and reloaded all 14 rewards. Assisted Element and Fellores wins on Beta 0.9.3 verified saving both Forest stones and the rewards. Reloading after Fellores opened the Forest boss duel. A separate assisted boss win verified all 14 rewards after a restart and confirmed the rematch. On Camat Island, assisted wins against Saji and Kasheem saved ten rewards each and both blue stones. The Camat boss reached its opening hand after reload. A separate assisted boss win verified all 14 rewards and the rematch after restart. |
| **Profile and save protection** | Passed on Windows 10 with disposable profiles. An upgrade preserved the import, VMU, settings and bindings. A restored backup loaded successfully. Setup recovered after an interrupted build and loaded the existing VMU. [Verification details](docs/STATUS.md#profile-and-save-verification) |
| **One-time disc import** | Windows Setup verifies and copies an English v1.2 GDI and six tracks. The Beta built, played and reopened from this retained copy with the disc files unavailable. The optional English patch guide supports owners of the original Japanese v1.011 disc. |
| **Mouse and controller** | Verified mouse-only save loading, animated cursor movement in the opening hand and after Training, town pointing, deck picking and editing, card Info navigation, and D-pad priority while moving the mouse. Cursor movement and town pointing are included in In-game mouse controls; other screens still need coverage. |
| **HD Texture Enhancement** | **Complete for the approved public pack scope.** 4× Sharp: 1,385 verified replacements; 8× Sharp: 1,316. Builder download and installation passed; total game-wide coverage remains unmeasured. |
| **Graphics & Presentation** | **v0.9.18-beta scope complete.** Corrected the 16:9 Training coin-flip transition, added instruction decode caching, FIFO/Mailbox/Immediate presentation and experimental FXAA/SMAA with card-clarity protection. Targeted Windows 10 checks passed; broader performance and AMD qualification remain open. Earlier checks verified 16:9 framing in Training, the demo and Yeluk, the Digiplanet intro, English starter labels, FPS counter and experimental FSR 1. [Measurements](docs/GRAPHICS-QUALITY-AND-PRESENTATION.md) |
| **RecompLauncher catalog and Easy Setup** | The project is now listed in the [public RecompLauncher catalog](https://recomplauncher.com/game/mtg-dreamcast-recomp). Easy Setup has been available since v0.4.0-beta. First import, local build and Play passed in the client. A test update rebuilt from the retained import and preserved the save and settings with the original disc files unavailable. |
| **Offline trophy settings** | A dedicated Trophies tab shows Locked or Earned for all 24 trophies. Popup and sound switches sit above the list. |

![Progress dashboard showing scoped milestones and verification status](docs/assets/progress.svg)

**100% complete** means the listed milestone scope is delivered. Broader gameplay and compatibility testing continues.

The dashboard percentages measure individual test checklists. Core startup, save and reload passed **3/3**. The original loading freeze checks passed **3/3**.

**Possible future work — native translation of the seven external `.BIN` modules:** These modules are loaded from the game data and currently run through the interpreter fallback. Translating them for native dispatch would require substantial additional AI-assisted engineering and verification, with costs in time, funding and development resources. Whether that work is undertaken depends on whether those resources are available. The interpreter fallback remains supported; this is not a committed milestone or release requirement.

## Testing and verification

Windows 10 tests cover building from retained game data, launching the player, and saving and reloading campaign progress in verified earlier encounters. A separate v0.9.4-beta test resumed the live Vice duel at Murg with FSR 1 Off and reached the game’s defeat screen. Vice’s win rewards and post-win reload remain unverified. [Verification history](docs/STATUS.md#murg-vice-live-duel-resume)

**Loading-transition frame pacing.** The graphics investigation also examined frame-time spikes around scene changes. It separated CPU scheduling delays from the guest disc-loading interval observed on town exit, where the previous image was repeated. The measurements and remaining limitations are documented in [Graphics quality and presentation](docs/GRAPHICS-QUALITY-AND-PRESENTATION.md#presentation-and-frame-pacing).

## What’s in the Windows download

- **`MTG-Player.exe`** gives you a graphical disc import, local build and launch.
- **Bundled tools and runtime** handle compilation, graphics, audio, controls and VMU saves. The standard setup needs no separate development tools.
- **Documentation, notices and separately downloadable corresponding source** cover the Windows tools, supported game input and port code. After building, **Open code folder** shows the C++ generated on your PC.

Bring your own game disc. The game files, fan translation patch, generated game code and saves stay on your PC.

Back up the player profile and VMU before updates. Normal VMU saving is supported. Trophies are stored in your game profile. Cheat eligibility and save states are future work. Rewind is excluded. Preview builds can have gameplay or compatibility issues. [Save backup and issue reporting](docs/INSTALL-WINDOWS.md#back-up-and-restore-saves)

## What still needs work

| Area | Remaining work |
| --- | --- |
| **Gameplay and compatibility** | Test later campaign paths, more tutorials and card effects, and more Windows PCs and physical controllers. The earlier Windows 11 result covered import and startup on a development package. |
| **Recompiler** | Possible future translation of seven external `.BIN` modules that currently run through the interpreter fallback. It would require substantial additional AI-assisted engineering and verification, with costs in time, funding and development resources; whether it is undertaken depends on those resources being available. |
| **Graphics** | Broader hardware and sustained frame-pacing checks, especially AMD; remaining scene coverage and optional further AA/upscaling research. v0.9.18-beta shipped the scoped graphics milestone. [Graphics settings and measurements](docs/GRAPHICS-QUALITY-AND-PRESENTATION.md) |
| **Input & Navigation Polish** | Complete for the verified beta routes. Wider cursor and prompt coverage is deferred. Expanded Training Field hover reaches the widened sides. Use the original play area for clicks there. [Verification and limits](docs/STATUS.md#input--navigation-polish-closure) |
| **Offline trophies** | Continue testing campaign timing and card effects in ordinary play. [Verification matrix](docs/TROPHY-VERIFICATION.md) |
| **Text, mods and deck tools** | Review incomplete English labels, card text and embedded Japanese. Validate deck import and export before expanding to editable card, art and booster data. |

[Next milestones](docs/ROADMAP.md#development-milestones) · [Verification history](docs/STATUS.md) · [Changelog](CHANGELOG.md)

## Gameplay and settings previews

**Animated game cursor.** See it roam around Magic Heart, then click both arrows in Player’s Hand to change the selected card.

<p><img src="assets/screenshots/mouse-navigation.gif" width="560" alt="The blue cursor moves around Magic Heart, then clicks the right and left arrows to switch cards in the opening hand"></p>

[Watch or download the full mouse demo as MP4](https://raw.githubusercontent.com/matrixblad77/mtg-dreamcast-recomp/main/assets/screenshots/mouse-navigation.mp4)

<details>
<summary>Deck editing and settings in motion</summary>

<table>
<tr>
<td><img src="assets/screenshots/deck-editor-cursor.gif" width="470" alt="The blue cursor crosses the card grid and selects a card, opening its action menu"><br>Deck editor cursor and card selection</td>
<td><img src="assets/screenshots/settings-tour.gif" width="470" alt="The Mouse and Cursor, General and Graphics settings pages"><br>Mouse, General and Graphics settings</td>
</tr>
</table>

</details>

**Graphics and controls.** Expanded 16:9 and FSR 1 are optional. Start with Original 4:3 for a first playtest.

<table>
<tr>
<td><img src="assets/screenshots/yeluk-16x9.png" width="470" alt="Yeluk campaign duel with more battlefield visible beside the original HUD in 16:9 mode"><br>Yeluk campaign duel in Expanded 16:9</td>
<td><img src="assets/screenshots/settings-mouse-cursor.png" width="470" alt="Earlier Mouse and Cursor settings interface"><br>Mouse &amp; Cursor settings (earlier interface)</td>
</tr>
</table>

<details>
<summary>More gameplay screens</summary>

<table>
<tr>
<td><img src="assets/screenshots/training.png" width="300" alt="Training match in the main phase with a Mountain on the battlefield"><br>Training match</td>
<td><img src="assets/screenshots/town-menu.png" width="300" alt="Town command menu with Deck Building, Card Collection, and Training"><br>Town menu</td>
<td><img src="assets/screenshots/deck-building.png" width="300" alt="Deck construction screen with the Edit action selected"><br>Deck Building</td>
</tr>
</table>

</details>

## Credits

- [Dreamcomp](https://github.com/danielgomesvieira2000/dreamcomp) and [dream-recomp](https://github.com/phobos665/dream-recomp) provide the porting framework, translator and runtime.
- [SDL](https://github.com/libsdl-org/SDL), [RmlUi](https://github.com/mikke89/RmlUi) and [libchdr](https://github.com/rtissera/libchdr) provide framework components.
- [Universal Dreamcast Patcher](https://github.com/DerekPascarella/UniversalDreamcastPatcher) is a separate tool for applying the translation. [Flycast](https://github.com/flyinghead/flycast) supplied a reference for visual comparisons.
- **English fan translation:** [AstralLee (AstraleAmalthea)](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG) created the English fan translation and v1.2 patch used as this project’s baseline. This recompilation project would not have been possible without that foundational work.

The project’s original port code is covered by [GPL-2.0](LICENSE). Magic: The Gathering and the original game assets belong to their respective rights holders. The project is unofficial.

[Find the support logs](docs/INSTALL-WINDOWS.md#reporting-problems) · [Report a problem](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)
