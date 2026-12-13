# Magic: The Gathering · Dreamcast Recompilation

An unofficial native Windows x64 port of the 2001 Dreamcast game, built with Dreamcomp.

**Game disc required for first-time setup/import only.** You need your own **English-patched v1.2 Dreamcast GDI** and all **six track files** in the same folder. After the initial import, the standalone player and RecompLauncher retain the local game data for subsequent launches and updates. If you have the original Japanese v1.011 GDI, follow the English patch guide to make a separate copy. [English patch guide](docs/INSTALL-ENGLISH-TRANSLATION.md)

**RecompLauncher Easy Setup requires an already-patched English v1.2 GDI.** Apply the patch first, then choose the patched GDI with all six tracks beside it. For guided patch setup, open `MTG-Player.exe` from the Windows ZIP. [Patch a copy of your Japanese disc](docs/INSTALL-ENGLISH-TRANSLATION.md)

**AstralLee (AstraleAmalthea)** created the English fan translation used as the baseline. [Translation project and v1.2 patch](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

[**Download v0.9.4-beta for Windows x64**](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.4-beta/Magic-The-Gathering-Recomp-v0.9.4-beta-Windows-x64.zip) · [Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.4-beta) · [Previous Beta (v0.9.3)](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.3-beta)

**EARLY BETA — TESTING IN PROGRESS.** Standalone Setup and optional RecompLauncher are available in the same ZIP. The release was tested on Windows 10 with hardware Vulkan. I plan to test the latest build on my Windows 11 PC on **December 20, 2026**, using AI-assisted test runs, but may test sooner. Earlier development builds showed slowdown on my Win11 PC with its **AMD Radeon RX 9070 XT**; it is not yet known whether the latest build has resolved this. Results will be added here after testing.

**Help test the Beta.** Start with a controller or keyboard using the default settings. Try Training, Deck Building, and a normal save and reload. To try direct mouse pointing, turn on **Free blue cursor (experimental)** in **Controls → Mouse options**. If you report an issue, include the Beta version, controller model or mouse settings, display mode, and what you were doing when it happened. [Report a problem](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)

[Install and play](#install-and-play) · [Beta features](#beta-features) · [Mouse settings](#mouse-settings) · [Current milestones](#current-milestones) · [What still needs work](#what-still-needs-work)

## Install and play

Play requires a Vulkan-capable graphics driver. Setup builds the native game on your PC from your disc files.

1. Extract the entire ZIP and open **MTG-Player.exe**.
2. Select the English v1.2 **.gdi** with its six tracks beside it.
3. Choose **Build game**, then **Start Game** in Dreamcomp. The first build takes several minutes. Later launches use the local import.

**Prefer RecompLauncher?** Open **Library → Add a Recomp**, paste the [public project URL](https://github.com/matrixblad77/mtg-dreamcast-recomp), choose the artwork, and accept. Select the game’s **Update** button when you want a new version. Easy Setup requires an already-patched English v1.2 GDI. The public catalog listing will be pending and once/if accepted I'll update here. [RecompLauncher and standalone setup details](docs/INSTALL-WINDOWS.md#optional-recomplauncher-setup)

<p><img src="assets/screenshots/yeluk-16x9.png" width="760" alt="Yeluk campaign duel with more battlefield visible beside the original HUD in 16:9 mode"><br>Yeluk campaign duel with 16:9 Expanded enabled.</p>

## Beta features

- **Gameplay and VMU saves** · Build and edit decks, play Training and campaign duels, and save and resume progress.
- **Display** · Original 4:3, 16:9 Expanded in supported battles, optional Stretch, borderless fullscreen, custom window sizes and internal resolution scaling.
- **Controls** · Remap keyboard, mouse and controller. An 8BitDo Ultimate in Xbox mode passed controller checks in v0.9.3-beta on Windows 10. Remaps made in Controls worked after restart in both Training and Deck Building. Scroll sideways across Player’s Hand or Deck Building actions and vertically in town. Click Yes directly in the save and load prompts. [Test coverage](docs/STATUS.md)
- **FPS and scaling** · Turn on **FPS counter** in Graphics to see frame rate and game speed. **FSR 1 (experimental)** is an optional filter for enlarged output. Both default to Off.
- **Button prompts** · Deck Building Exit and Training Pass, Skip, Cancel, Read text and Back show the assigned keyboard, mouse or Xbox controls. Choose **Controls → Button prompts → Dreamcast** for the original artwork.
- **Fast-forward** · Hold F8 or R3 by default. Choose 2×, 3× or 4× in Controls.
- **Offline trophy** · Win in Training and reach the reward screen to earn **Practice Pays Off**. VMU saves in the same game profile share the trophy.
- **Setup and launch** · Import once, then play or rebuild from your local copy. Use the standalone wizard or optional RecompLauncher.

**Skip the opening logos and movies.** In v0.9.4-beta, press **Esc** in the game, open **General → Auto-skip startup**, switch it **On**, choose **Apply**, and restart. In v0.9.3-beta, the switch is under **Controls → Mouse options**, below **Free blue cursor**. RecompLauncher users change it inside the game window.

**Looking for the tutorials?** Choose **About Magic** from the title menu after Press Start. The original name opens the video lessons, starting with **What is Magic?**.

## Mouse settings

Open **Controls → Mouse options**. In game, press **Esc** to open Settings first.

The options are easier to understand when tested separately: (I'll be redoing the settings options for this in future)

- **Mouse navigation** is the basic mouse-input switch. Keep it **On** for mouse clicks and wheel navigation, including all the pointing tests below.
- **Free blue cursor**, **Point at town menu items**, and **Point at deck actions** are separate experimental pointing behaviors. They are not all required together. For a clear test, enable only the one you are testing.
- **Show Windows pointer** controls whether the normal Windows arrow is also shown alongside the game cursor. It is a visibility preference, not a pointing mode.

### Recommended starting settings

For normal mouse navigation, and as the starting point before testing experimental features, use:

| Option | Set it to |
| --- | --- |
| Mouse navigation | **On** |
| Show Windows pointer | **Off** |
| Point at town menu items (experimental) | **Off** |
| Free blue cursor (experimental) | **Off** |
| Point at deck actions (experimental) | **Off** |
| Wheel sensitivity | **100%** |
| Left / right click | **Confirm (A) / Back (B)** |
| Wheel up / down | **Up / Down** |

This keeps the experimental pointing modes out of the way while you check basic mouse clicks and scrolling.

### Test Free blue cursor

Start with the settings above. Keep **Mouse navigation On**, turn **Free blue cursor (experimental) On**, and leave **Point at town menu items** and **Point at deck actions Off**. Keep **Show Windows pointer Off** for the least clutter while testing. Choose **Apply**.

Move the mouse to check whether the original blue game cursor follows it on supported screens. Moving the cursor only highlights or points; it does not automatically confirm a choice. Use **Left click / Confirm** separately to select. The normal Windows pointer can still be used as a fallback on screens where direct blue-cursor movement is not supported, and the wheel or directional controls remain available for navigation there. Free blue cursor does not make every screen mouse-pointable.

To compare behavior, turn **Free blue cursor Off** again and repeat the same steps. Change only that one setting between the two runs.

### Test the other pointing options separately

- **Point at town menu items:** Keep Mouse navigation On, turn this option On, and choose **Apply**. Test it in Yeluk, the town with Deck Building and Training. Pointing highlights a row in the Command menu; use Confirm separately to open it. For an isolated test, leave Free blue cursor and Point at deck actions Off.
- **Point at deck actions:** Keep Mouse navigation On, turn this option On, and choose **Apply**. In Deck Building, pointing highlights Edit, Rename or Delete; use Confirm separately to open the highlighted action. For an isolated test, leave Free blue cursor and Point at town menu items Off.

### Option reference

| Option | Default | What it does and when it applies |
| --- | --- | --- |
| Mouse navigation | On | Enables mouse buttons and wheel for Dreamcast actions in game. After changing it, choose **Apply** and restart the game. |
| Show Windows pointer | Off | Shows the Windows pointer alongside the blue game cursor. Apply for an immediate visibility change. The pointer can still appear in Settings, supported save/load prompts, when the game loses focus, or as a fallback on screens without direct blue-cursor support. |
| Point at town menu items (experimental) | Off | In Yeluk, pointing highlights a row in the Command menu. Requires Mouse navigation. Choose **Apply**; Confirm separately opens the highlighted row. |
| Free blue cursor (experimental) | Off | Moves the original blue cursor with the mouse on supported title, save and duel screens. Requires Mouse navigation. Choose **Apply**. On unsupported screens, use the available Windows pointer, game highlight, directional controls or wheel. Confirm separately to open a choice. |
| Point at deck actions (experimental) | Off | In Deck Building, pointing highlights Edit, Rename or Delete. Requires Mouse navigation. Choose **Apply**; Confirm separately opens the highlighted action. |
| Wheel sensitivity | 100% | Choose 50%, 100%, 150% or 200%. This controls scrolling, including on a trackpad. Apply and restart the game. |
| Left / right / middle click | Confirm (A) / Back (B) / Unassigned | Each input is remappable. Apply and restart the game after changing bindings. |
| Wheel up / down | Up / Down | Both directions are remappable. Player’s Hand and Deck Building’s Edit, Rename and Delete selector use Left and Right. Starting with v0.9.1-beta, quickly reversing the wheel drops queued steps in the previous direction. Town scrolls vertically with the default bindings. Apply and restart after changing bindings. |

With **Left click** mapped to Confirm, click **Yes** or **No** directly in the supported save creation and load prompts. In Training, you can map a mouse button to **Skip (X)**. Hold a button mapped to **Back (B)** to stop an active skip. **Controls → Button prompts** lets you pick Auto, Xbox, Keyboard & mouse, or Dreamcast artwork on supported screens.

## Current milestones

| Milestone | What has been completed |
| --- | --- |
| **Native Windows player** | The main game runs as a Windows executable generated locally from the Dreamcast program. Disc-loaded code uses interpreter fallback in the port. |
| **Original loading freeze fixed** | **3 of 3 checks passed.** Deck Building reaches Edit, Training reaches a playable duel, and the title-screen demo starts unattended. |
| **Gameplay and saves** | Starter deck selection, deck editing, new VMU saves, and reload passed. Training reached playable matches, and an assisted win verified saving and reloading all seven reward cards. In campaign testing, a Vestas win under normal duel rules survived save and reload, and Ashuza reached its opening hand on Alpha 4. An assisted Ashuza win on Beta 0.8 saved and reloaded all 14 rewards. Assisted Element and Fellores wins on Beta 0.9.3 verified saving both Forest stones and the rewards. Reloading after Fellores opened the Forest boss duel. A separate assisted boss win verified all 14 rewards after a restart and confirmed the rematch. On Camat Island, assisted wins against Saji and Kasheem saved ten rewards each and both blue stones. The Camat boss reached its opening hand after reload. A separate assisted boss win verified all 14 rewards and the rematch after restart. |
| **One-time disc import** | Windows Setup verifies and copies an English v1.2 GDI and six tracks. The Beta built, played and reopened from this retained copy with the disc files unavailable. The optional English patch guide supports owners of the original Japanese v1.011 disc. |
| **Graphics and presentation** | Verified 16:9 framing in Training, the attract demo and a Yeluk campaign duel. Card panels and menus retain their proportions. The Digiplanet intro rendering fix and English starter-deck labels passed targeted checks. Beta 0.7 adds the FPS counter and experimental FSR 1. |
| **Optional RecompLauncher** | Available in v0.4.0-beta. First import, local build and Play passed in the client. A test update rebuilt from the retained import and preserved the save and settings with the original disc files unavailable. |

![Progress dashboard showing verified milestones and checklist percentages](docs/assets/progress.svg)

The dashboard percentages measure individual test checklists. Core startup, save and reload passed **3/3**. The original loading freeze checks passed **3/3**. Full native dispatch has passed **0/7** external-module checks so far.

## What’s in the Windows download

- **`MTG-Player.exe`** gives you a graphical disc import, local build and launch.
- **Bundled tools and runtime** handle compilation, graphics, audio, controls and VMU saves. The standard setup needs no separate development tools.
- **Documentation, notices and corresponding source** cover the Windows tools, supported game input and port code. After building, **Open code folder** shows the C++ generated on your PC.

Bring your own game disc. The game files, fan translation patch, generated game code and saves stay on your PC.

Back up the player profile and VMU before updates. Normal VMU saving is supported. Trophies are stored in your game profile. Cheat eligibility and save states are future work. Rewind is excluded. Preview builds can have gameplay or compatibility issues. [Save backup and issue reporting](docs/INSTALL-WINDOWS.md#back-up-and-restore-saves)

## What still needs work

| Area | Remaining work |
| --- | --- |
| **Gameplay and compatibility** | Test later campaign paths, more tutorials and card effects, and more Windows PCs and physical controllers. The earlier Windows 11 result covered import and startup on a development package. |
| **Recompiler** | Verify native dispatch for each external executable module and keep testing the scenes that load and replace those modules. |
| **Graphics and input** | Extend 16:9 scene coverage and validate more aspect ratios. The Windows pointer visibility option shipped in v0.8.1-beta. Experimental Yeluk pointing shipped in v0.9.0-beta and defaults to Off. Deck Building pointing, Training Info clicks, and the free blue cursor from Press Start through the title and memory-card menus passed development tests. Development also adds optional opening-movie skip and mouse pointing in Training’s Field view, tested at 4:3 and 16:9, including Field inspection during combat. A click opens the card separately, and the wheel still scrolls the hand. Select Attackers and Declare Blockers passed Windows 10 hover checks in 4:3 Original and 16:9 Expanded. In Expanded Training’s Field view, hover now reaches the widened sides. Keep clicks in the original play area. Extend adaptive prompts. Compare experimental FSR 1 across more display sizes. Investigate a reported slowdown on one Windows 11 PC. Temporal FSR and DLSS are research items. [Quick FPS and game-speed check](docs/INSTALL-WINDOWS.md#quick-fps-and-game-speed-check) |
| **Trophies and save states** | Practice Pays Off shipped in v0.8.0-beta. Verify more win and reward events before adding trophies, and test eligibility before introducing save states. |
| **Text, mods and deck tools** | Review incomplete English labels, card text and embedded Japanese. Validate deck import and export before expanding to editable card, art and booster data. |

[Next five milestones](docs/ROADMAP.md#next-five-milestones) · [Verification history](docs/STATUS.md) · [Changelog](CHANGELOG.md)

## Screenshots

<table>
<tr>
<td><img src="assets/screenshots/training.png" width="300" alt="Training match in the main phase with a Mountain on the battlefield"><br>Training match</td>
<td><img src="assets/screenshots/town-menu.png" width="300" alt="Town menu with Deck Building, Card Collection, Training and Options"><br>Town menu</td>
<td><img src="assets/screenshots/deck-building.png" width="300" alt="Deck construction screen with the Edit action selected"><br>Deck Building</td>
</tr>
</table>

## Credits

- [Dreamcomp](https://github.com/danielgomesvieira2000/dreamcomp) and [dream-recomp](https://github.com/phobos665/dream-recomp) provide the porting framework, translator and runtime.
- [SDL](https://github.com/libsdl-org/SDL), [RmlUi](https://github.com/mikke89/RmlUi) and [libchdr](https://github.com/rtissera/libchdr) provide framework components.
- [Universal Dreamcast Patcher](https://github.com/DerekPascarella/UniversalDreamcastPatcher) is a separate tool for applying the translation. [Flycast](https://github.com/flyinghead/flycast) supplied a reference for visual comparisons.

The project’s original port code is covered by [GPL-2.0](LICENSE). Magic: The Gathering and the original game assets belong to their respective rights holders. The project is unofficial and AI-assisted.

[Report a problem](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)
