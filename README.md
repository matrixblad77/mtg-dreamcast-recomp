# Magic: The Gathering · Dreamcast Recompilation

An unofficial native Windows x64 port of the 2001 Dreamcast game, built with Dreamcomp.

**Game disc required for first-time setup/import only.** You need your own **English-patched v1.2 Dreamcast GDI** and all **six track files** in the same folder. After the initial import, the standalone player and RecompLauncher retain the local game data for subsequent launches and updates. If you have the original Japanese v1.011 GDI, follow the English patch guide to make a separate copy. [English patch guide](docs/INSTALL-ENGLISH-TRANSLATION.md)

**RecompLauncher Easy Setup requires an already-patched English v1.2 GDI.** Apply the patch first, then choose the patched GDI with all six tracks beside it. For guided patch setup, open `MTG-Player.exe` from the Windows ZIP. [Patch a copy of your Japanese disc](docs/INSTALL-ENGLISH-TRANSLATION.md)

**AstralLee (AstraleAmalthea)** created the English fan translation used as the baseline. [Translation project and v1.2 patch](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

[**Download v0.9.6-beta for Windows x64**](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.6-beta/Magic-The-Gathering-Recomp-v0.9.6-beta-Windows-x64.zip) · [Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.6-beta) · [Previous Beta (v0.9.5)](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.5-beta)

**EARLY BETA — TESTING IN PROGRESS.** Standalone Setup and optional RecompLauncher are available in the same ZIP. The release was tested on Windows 10 with hardware Vulkan. A separate Windows 11 test of the latest build is planned. Earlier development builds showed slowdown on a Windows 11 PC with its **AMD Radeon RX 9070 XT**; it is not yet known whether the latest build has resolved this. Results will be added here after testing.

**Help test the Beta.** Start with a controller or keyboard using the default settings. Try Training, Deck Building, and a normal save and reload. To try direct mouse pointing, turn on **Free blue cursor (experimental)** in **Controls → Mouse & Cursor**. If you report an issue, include the Beta version, controller model or mouse settings, display mode, and what you were doing when it happened. [Report a problem](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)

[Install and play](#install-and-play) · [Beta features](#beta-features) · [Tutorial video enhancement](#tutorial-video-enhancement) · [Mouse settings](#mouse-settings) · [Current milestones](#current-milestones) · [What still needs work](#what-still-needs-work)

## Install and play

Play requires a Vulkan-capable graphics driver. Setup builds the native game on your PC from your disc files.

1. Extract the entire ZIP and open **MTG-Player.exe**.
2. Select the English v1.2 **.gdi** with its six tracks beside it.
3. Choose **Build game**, then **Start Game** in Dreamcomp. The first build takes several minutes. Later launches use the local import.

**Prefer RecompLauncher?** Open **Library → Add a Recomp**, paste the [public project URL](https://github.com/matrixblad77/mtg-dreamcast-recomp), choose the artwork, and accept. Select the game’s **Update** button when you want a new version. Easy Setup requires an already-patched English v1.2 GDI. **RecompLauncher artwork:** the [SteamGridDB grid submission](https://www.steamgriddb.com/grid/889278) is awaiting verified review. I plan to use it for this project’s RecompLauncher artwork once approved. See the [SteamGridDB FAQ](https://www.steamgriddb.com/faq) for submission guidance. [RecompLauncher and standalone setup details](docs/INSTALL-WINDOWS.md#optional-recomplauncher-setup)

<p><img src="assets/screenshots/yeluk-16x9.png" width="760" alt="Yeluk campaign duel with more battlefield visible beside the original HUD in 16:9 mode"><br>Yeluk campaign duel with 16:9 Expanded enabled.</p>

## Beta features

- **Gameplay and VMU saves** · Build and edit decks, play Training and campaign duels, and save and resume progress.
- **Display** · Original 4:3, 16:9 Expanded in supported battles, optional Stretch, borderless fullscreen, custom window sizes and internal resolution scaling.
- **Controls** · Remap keyboard, mouse and controller. An 8BitDo Ultimate in Xbox mode passed controller checks in v0.9.3-beta on Windows 10. Remaps made in Controls worked after restart in both Training and Deck Building. Scroll sideways across Player’s Hand or Deck Building actions and vertically in town. Click Yes directly in the save and load prompts. [Test coverage](docs/STATUS.md)
- **FPS and scaling** · Turn on **FPS counter** in Graphics to see frame rate and game speed. **FSR 1 (experimental)** is an optional filter for enlarged output. Both default to Off.
- **Button prompts** · Deck Building Exit and Training Pass, Skip, Cancel, Read text and Back show the assigned keyboard, mouse or Xbox controls. Choose **Controls → Button prompts → Dreamcast** for the original artwork.
- **Fast-forward** · Hold F8 or R3 by default. Choose 2×, 3× or 4× in Controls.
- **Offline trophies** · Open **Settings → Trophies** to see **Practice Pays Off** and control trophy popups and sound. Win in Training and reach the reward screen to earn it. VMU saves in the same game profile share the trophy.
- **Setup and launch** · Import once, then play or rebuild from your local copy. Use the standalone wizard or optional RecompLauncher.

**Skip the opening logos and movies.** From v0.9.4-beta, press **Esc** in the game, open **General → Auto-skip startup**, switch it **On**, choose **Apply**, and restart. In v0.9.3-beta, the switch is under **Controls → Mouse options**, below **Free blue cursor**. RecompLauncher users change it inside the game window.

**Looking for the tutorials?** Choose **About Magic** from the title menu after Press Start. The original name opens the video lessons, starting with **What is Magic?**.

## Tutorial video project

**Side project in progress — not part of the current Beta or a near-term game milestone.** I’m working on AI enhancement for the five in-game tutorials (`TUTOR A1.SFD`–`A5.SFD`). The AI-generated English narration has been converted from the Japanese recordings and is being cleaned up; it has not yet been added to the videos. I’m also working on the video enhancement/upscaling. Because I don’t speak Japanese and the translation was done by AI, its accuracy is not guaranteed. The source videos already have hard-coded English subtitles from the English patch, so they will not match the new English narration exactly; that is expected.

If the finished files prove compatible, the preferred approach would be a normal in-game setting—not a separate mod—to choose the enhanced English videos or the original English-patched Dreamcast-quality videos with their original Japanese audio and hard-coded English subtitles. The English patch added subtitles; it did not replace or dub the Japanese voice track. Codex must first check whether the existing game-data import and playback path can support that cleanly; this is not promised. Base-game stability, testing and other planned features take priority. The media and setting are not integrated, and release inclusion is not guaranteed. See the [video project handoff](docs/TUTORIAL-VIDEO-ENHANCEMENT.md).

## Mouse settings

Press **Esc** or **Select** in-game, then open **Controls → Mouse & Cursor**. In v0.9.4-beta the same page is called **Mouse options**.

| What you want | Settings |
| --- | --- |
| **Click and scroll normally** | Leave **Mouse navigation On**. The three experimental pointing options can stay **Off**. |
| **Try the blue cursor** | Leave **Mouse navigation On**, turn **Free blue cursor (experimental) On**, and select **Apply**. Leave **Point at town menu items** and **Point at deck actions Off** for this test. |
| **Hide the Windows arrow during play** | Set **Show Windows pointer Off** and select **Apply**. The arrow can still appear in Settings, on clickable save prompts, when the window loses focus, or as a fallback on some screens. |

Start the blue cursor test at **Press Start**, the save picker, or a supported duel screen. Move the mouse to point, then use **Left click / Confirm** to select. Use the wheel or directional controls on screens where direct pointing is unavailable. To compare, switch only **Free blue cursor** back to **Off**.

**Other pointing tests.** With **Mouse navigation On**, enable either **Point at town menu items** for Yeluk’s Command menu or **Point at deck actions** for Edit, Rename, and Delete in Deck Building. For a test of either feature on its own, keep the other pointing options Off. Pointing highlights a choice. Confirm opens it.

**Mouse bindings.** By default, left click confirms, right click goes back, and the wheel navigates. In Player’s Hand and the Deck Building action picker, the wheel moves left and right. Apply and restart after changing Mouse navigation, wheel sensitivity, or bindings. [Full mouse and controller guide](docs/INSTALL-WINDOWS.md)

## Current milestones

| Milestone | What has been completed |
| --- | --- |
| **Native Windows player** | The main game runs as a Windows executable generated locally from the Dreamcast program. Disc-loaded code uses interpreter fallback in the port. |
| **Original loading freeze fixed** | **3 of 3 checks passed.** Deck Building reaches Edit, Training reaches a playable duel, and the title-screen demo starts unattended. |
| **Gameplay and saves** | Starter deck selection, deck editing, new VMU saves, and reload passed. Training reached playable matches, and an assisted win verified saving and reloading all seven reward cards. In campaign testing, a Vestas win under normal duel rules survived save and reload, and Ashuza reached its opening hand on Alpha 4. An assisted Ashuza win on Beta 0.8 saved and reloaded all 14 rewards. Assisted Element and Fellores wins on Beta 0.9.3 verified saving both Forest stones and the rewards. Reloading after Fellores opened the Forest boss duel. A separate assisted boss win verified all 14 rewards after a restart and confirmed the rematch. On Camat Island, assisted wins against Saji and Kasheem saved ten rewards each and both blue stones. The Camat boss reached its opening hand after reload. A separate assisted boss win verified all 14 rewards and the rematch after restart. |
| **One-time disc import** | Windows Setup verifies and copies an English v1.2 GDI and six tracks. The Beta built, played and reopened from this retained copy with the disc files unavailable. The optional English patch guide supports owners of the original Japanese v1.011 disc. |
| **Graphics and presentation** | Verified 16:9 framing in Training, the attract demo and a Yeluk campaign duel. Card panels and menus retain their proportions. The Digiplanet intro rendering fix and English starter-deck labels passed targeted checks. Beta 0.7 adds the FPS counter and experimental FSR 1. |
| **Optional RecompLauncher** | Available in v0.4.0-beta. First import, local build and Play passed in the client. A test update rebuilt from the retained import and preserved the save and settings with the original disc files unavailable. |
| **Offline trophy settings** | A dedicated Trophies tab shows Locked or Earned for Practice Pays Off. Popup and sound switches sit above the list. |

![Progress dashboard showing verified milestones and checklist percentages](docs/assets/progress.svg)

The dashboard percentages measure individual test checklists. Core startup, save and reload passed **3/3**. The original loading freeze checks passed **3/3**.

**Possible future work — native translation of the seven external `.BIN` modules:** These modules are loaded from the game data and currently run through the interpreter fallback. Translating them for native dispatch would require substantial additional AI-assisted engineering and verification, with costs in time, funding and development resources. Whether that work is undertaken depends on whether those resources are available. The interpreter fallback remains supported; this is not a committed milestone or release requirement.

## Testing and verification

Windows 10 tests cover building from retained game data, launching the player, and saving and reloading campaign progress in verified earlier encounters. A separate v0.9.4-beta test resumed the live Vice duel at Murg with FSR 1 Off and reached the game’s defeat screen. Vice’s win rewards and post-win reload remain unverified. [Verification history](docs/STATUS.md#murg-vice-live-duel-resume)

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
| **Recompiler** | Possible future translation of seven external `.BIN` modules that currently run through the interpreter fallback. It would require substantial additional AI-assisted engineering and verification, with costs in time, funding and development resources; whether it is undertaken depends on those resources being available. |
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
- **English fan translation:** [AstralLee (AstraleAmalthea)](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG) created the English fan translation and v1.2 patch used as this project’s baseline. This recompilation project would not have been possible without that foundational work.

The project’s original port code is covered by [GPL-2.0](LICENSE). Magic: The Gathering and the original game assets belong to their respective rights holders. The project is unofficial and AI-assisted.

[Report a problem](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)
