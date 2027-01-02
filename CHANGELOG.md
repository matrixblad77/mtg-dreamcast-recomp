# Changelog

## v0.9.21-beta · Offline trophies

- Added 24 native trophies, including the existing Practice Pays Off. **Trophies are local only. No cloud sync.** Both launch methods use the same rules.
- Adjusted long trophy rows to wrap on narrow windows.
- Added a replay check for the original Harkoon reward sequence after a controlled duel ending.

- Checked the complete trophy set from an empty test profile, including Platinum ordering, repeat prevention and manual transfer to the portable client. Some conditions used simulated game states.

- Added a combined Training regression for five awards, interrupted play, both deck counters and restart. Verified delayed card and stone recognition against historical campaign saves with controlled timing.

- Verified Color Scholar across restarts with out-of-order lessons and a repeated video. Added regression checks for disabling trophies mid-video and reloading the saved results.

- Verified the first combat damage popup and standalone travel to Murg. Added regression checks for all five destination codes and for interrupted travel during the title demo.

- Fixed a missed combat hit when the opponent lost life before the game cleared its damage queue. This affects First Strike of the Journey and the flying damage tracked for Over Their Heads.
- Verified first land and spell popups at 2× through RecompLauncher and retained both awards on standalone restart.

- Verified the first lesson and deck edit unlocks through standalone game controls. Saving the changed White deck showed the Paper and Plans bronze badge once.
- Connected 24 of 24 native trophies. Ready for Rematch now requires Training wins against two different opposing decks. It uses a separate progress counter. The shared trophy profile survives ordinary VMU saves and restarts.
- The Right Reply now tracks opposing creature removal through spell resolution and a subsequent win. A Journey's End checks activation of the ending after the final Tower battle. Platinum checks the other 23 award receipts.
- Mapped all 23 campaign encounters and 15 Mana Stone rewards. The first stage of a regional boss cannot award its stone. Follow delayed rewards through the same result, including long dialogue. Adjusted mid-duel notifications to leave the bottom help text visible.
- Earlier in this milestone, connected 11 additional readers for a total of 20. Three Ways to Win tracks different single-color main decks across sessions in the same profile. Its counter appears in the Trophies tab. New readers also cover deck edits, town travel, card plays, combat and turns. Full play verification is ongoing.
- Added the default-on Trophies control in Settings → General. Disabling requires confirmation and preserves earned trophies.
- Connected four more trophies to native game events. The additions track completed tutorial videos, a confirmed starter deck and the full Mana Stone collection. All 24 conditions pass isolated logic tests. Existing Training receipts still count. [Verification matrix](docs/TROPHY-VERIFICATION.md)

Older mouse setting names describe their respective releases. The current animated blue cursor and town pointing are part of **In-game mouse controls**; see the [Windows guide](docs/INSTALL-WINDOWS.md#mouse-options).

## v0.9.20-beta

- All five About Magic lessons now default to English text-to-speech narration translated from the Japanese voice-over. The embedded English subtitles may use different wording.
- Choose Original Dreamcast under Esc → General → Tutorial Videos and restart to hear the original Japanese audio.
- The standalone Builder and RecompLauncher include the same five replacements. Missing files trigger fallback to the imported originals.

## v0.9.19-beta

- Give the single Port A card initial focus with the blue cursor enabled. Moving the mouse still points freely. Confirming a load remains a separate action.
- Restore missing lettering in deck names and the discard prompt. Open the Latin alphabet first in Register Deck and Rename. Allow keyboard entry alongside mouse and controller input. The development build preserved a renamed deck across a restart.
- Clarify where to find the existing Windows support logs. You can attach a matching log to a [GitHub issue](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose).

- **Standalone player** — Paste `%LOCALAPPDATA%\MTG Dreamcast Recomp\Support Reports` into File Explorer’s address bar and press Enter.
- **RecompLauncher** — Open the installed game folder, then open `recompdata\Support Reports`.

For a crash, review `last-failed-play-report.log` and check its UTC time. For a freeze, copy `last-play-report.log` before relaunching. Drag the matching file into the issue description if you want to share it. [Reporting instructions](docs/INSTALL-WINDOWS.md#reporting-problems)

### Mouse settings

- Remove experimental hover cycling between Edit, Rename and Delete. Existing profiles may retain the obsolete preference, which has no effect. Direct card clicks in Edit, wheel navigation and adaptive prompts remain available.

## Documentation since v0.9.18-beta

- Close Input & Navigation Polish for the verified beta routes using existing mouse, keyboard and controller records. [Verification and deferred work](docs/STATUS.md#input--navigation-polish-closure)

## Graphics and presentation in v0.9.18-beta

- The expanded Training coin flip keeps its widescreen framing. Towns, the map and card panels keep their original proportions.
- Standard (FIFO) remains the default. Try Mailbox if you notice uneven motion. V-Sync Off (Immediate) can tear. Apply and restart to change presentation. Unsupported modes fall back to FIFO. The frame cap and game timing stay independent.
- Experimental FXAA and SMAA start Off. Preserve Card Clarity skips recognized card views. Full Game includes cards on direct renders and can soften text. Uploaded frames and PC overlays bypass filtering. SMAA needs a matching output shape. FSR 1 takes priority.
- At 1080p, try 2× first or 3× with headroom. The decode cache saved 17.1% of interpreter time across 16 expensive calls. Short Windows 10 checks still showed occasional spikes. New graphics features are untested on AMD.

Keep your existing profile and imported data. Back up saves before updating. In RecompLauncher use Finish the Update when prompted. The optional texture packs remain separate.

For problems, include the steps, graphics settings and the relevant JSON from Support Reports after checking it for private information. Never attach disc files, saves or personal data.

## Windows v0.9.15-beta

- Record the Vulkan operation and result after a graphics failure in Support Reports.
- Passed a fresh-profile Windows 11 AMD Training and audio check and a Windows 10 preparation check that preserved the copied VMU and settings.

## Windows v0.9.14-beta

- Add disabled Dreamcomp settings for possible future HD textures and AI-upscaled tutorials with English narration. The original media remains active.

## Documentation

- Record the completed Windows 10 profile migration, VMU reload backup restore, and interrupted-update recovery checks. [Verification details](docs/STATUS.md#profile-and-save-verification)

## Windows v0.9.13-beta

- Stop playback and record a graphics error when Vulkan reports device loss or a failed frame submission. Normal swapchain resize recovery remains available.

- Add small, shareable `.log` files that include the session start in UTC, the last game checkpoint and aggregate audio counters. The Windows player no longer creates a Dreamcomp memory dump when it crashes.

## Windows v0.9.12-beta

- Fix free cursor movement and preserve wheel selection in the opening-hand, Hand and Field Info menus.
- Add a confirmed settings reset under General. Keep the imported game, saves, trophies, mods and custom button bindings.

## Windows v0.9.11-beta

- Combine mouse navigation, the blue cursor and town pointing. Use those defaults when the settings file is missing and preserve existing files.
- Add mouse targeting to the world map from Magic Heart and the Field card Command menu. Fix the opening hand's Info-only Command menu and route the wheel to card commands.

## Windows v0.9.10-beta

- Put the main mouse and cursor controls first and move town and experimental deck pointing under Advanced pointing.
- Enable the animated cursor and town pointing for new profiles. Keep the Windows arrow Off and preserve existing profiles.
- Give held controller input priority over mouse movement, clicks and the wheel. Release it and move the mouse to switch back.
- Rename Attract Demo to Play title-screen demo. It still defaults to Off and keeps the same saved setting.

## Windows v0.9.9-beta

- Add **General → Attract Demo**, Off by default and independent of Auto-skip startup. The animated cursor follows the mouse in the demo, and left-click exits.
- Let left-click acknowledge both notices after loading a save and proceed to town.
- Restore free cursor movement in town after Training, the opening hand, the Deck Construction picker and the deck editor.
- Keep the Windows arrow hidden during gameplay when using the animated blue cursor. Retain the Windows arrow in Settings and the F9 toggle.

## Windows v0.9.8-beta

- Group mouse controls and independent targeting options in Mouse & Cursor. Widen settings tab hit areas and wrap the tab row when space is tight.
- Scroll between card rows and click cards directly in Deck Building → Edit. Route the wheel across side-by-side save choices and protect mouse clicks from a full scroll queue.
- Click to leave the attract demo or open the title menu after About Magic. Browse the supported hand carousel with the wheel or side arrows. F9 temporarily switches the Windows arrow.
- Use the blue cursor in Magic Heart when Free blue cursor and town targeting are both enabled. Fix the blue-cursor memory-card picker and wheel movement between Yes and No at the Training invitation.
- Clear pending mouse actions when the pointer leaves the game or the window loses focus. Keep the optional Windows pointer available in Settings and supported prompts.

## Windows v0.9.7-beta

- Stage changed VMU images before replacement and prevent simultaneous writers to the same card, including tested Windows path aliases. [Write safeguards and tests](docs/VMU-INTEGRITY.md)
- Fix mouse-wheel selection in the About Magic exit prompt.
- Qualified standalone and RecompLauncher Easy Setup on Windows 10 x64, including actual RecompLauncher Play on NVIDIA Vulkan. Verified VMU writes and reload, upgrade and incomplete-package rejection, rollback, and v0.9.6-beta compatibility.
- The Windows ZIP excludes the two Microsoft runtime DLLs. Install the [Microsoft Visual C++ v14 x64 Redistributable](https://aka.ms/vc14/vc_redist.x64.exe) separately if it is not already installed. Qualification of this ZIP on Windows 11 remains pending.

## Windows v0.9.6-beta

- Added a dedicated Trophies tab with popup and sound switches above the Practice Pays Off list.
- Tightened the settings header so Trophies and Quit fit side by side in a small window. Quit still asks for confirmation.

## Windows v0.9.5-beta

- Renamed Controls → Mouse options to **Mouse & Cursor** and grouped basic settings, experimental pointing, and bindings. Saved settings and defaults carry over.

## Windows v0.9.4-beta

- Moved **Auto-skip startup** to **Settings → General** and marked it **Next start**. It defaults to Off. The About Magic tutorials still play.
- Windows 10 verification of the exact ZIP rebuilt from a retained import without the source GDI. The disposable VMU, bindings and imported files were unchanged. The startup switch was Off under General, saved as On, and took effect on restart at Press Start.

## Windows v0.9.3-beta

- Added **Auto-skip startup** to bypass the visible logos and movies on the way to Press Start. The option defaults to Off. About Magic still plays the original tutorials.
- Extended experimental blue cursor hover into the wide areas of Expanded Training’s Field view. Clicks there leave the current view open. The hand wheel still scrolls left and right.
- Corrected the RecompLauncher Library, artwork and manual Update instructions.

- Post-release Windows 10 verification covered default and remapped Training navigation and remapped Deck Building navigation with an 8BitDo Ultimate in Xbox mode. Bumper bindings created in Controls carried over after restart in both modes. The published download is unchanged.

- Post-release campaign testing verified save and reload after an assisted Element win, the Forest mana stone, and the Fellores opening hand.

- Post-release campaign testing verified Fellores’ ten rewards, the second Forest mana stone and the new Forest boss opening after save and reload. The result test used an assisted win.

- Post-release campaign testing verified the Lydar Forest boss rewards and rematch after saving and reloading an assisted win.

- Post-release campaign testing verified Saji’s ten rewards, the first Camat stone, and Kasheem’s opening hand after an assisted win and reload.

- Post-release campaign testing verified that Kasheem’s ten rewards and Camat’s second stone survive reload after an assisted win. The Camat boss duel opened.

- Post-release campaign testing verified the Camat boss rewards and rematch after saving and reloading an assisted win.

## Windows v0.9.2-beta

- Added experimental pointer recognition for Select Attackers and Declare Blockers. Windows 10 hover checks passed on both pickers in 4:3 Original and 16:9 Expanded. The block target screen was checked in 4:3. Field motion and hand scrolling also passed. Free blue cursor remains experimental and off by default.

## Windows v0.9.1-beta

- Improved wheel reversal in Player’s Hand. Reversing direction drops pending detents from the previous direction and preserves queued clicks.
- With experimental Free blue cursor enabled, keep the Windows pointer visible on game screens that do not yet support direct blue-cursor movement.
- Verified the exact experimental Windows x64 ZIP on Windows 10. The local build, startup cursor, opening-movie skip, save reload, hand-wheel reversal and Settings mouse controls passed.

- Verified battlefield pointing and hand-wheel navigation in 16:9 Expanded. At Beginning of Combat, hovering highlighted the opponent’s creature and the player’s land. A separate click opened the card command menu.

- Extended the optional blue cursor to battlefield cards in the Field view. Point to a card and click separately to open it. The mouse wheel still scrolls the hand.

- Extended the rotating blue cursor to Press Start. Added click-to-skip for opening movies and an Off-by-default auto-skip option.

- Extended the experimental free blue cursor to the title choices and memory-card picker. Retained the mouse position across supported screen changes and verified loading a disposable save on Windows 10.

- In Training, fixed mouse selection of Info and wheel routing in the hand's Command popup. Added an experimental free blue cursor for the hand Command popup, the main duel Command menu, and the Load Save confirmation.

- Prototyped optional mouse pointing in the Deck Building Edit, Rename and Delete selector. Hover changes the highlight. Confirm remains separate.

## Windows v0.9.0-beta

- Prototyped optional mouse-motion highlighting in Magic Heart’s Command menu. The option defaults to Off. Verified after a live resize and in 16:9 Expanded on Windows 10. The published ZIP passed default-Off and live Apply checks. Confirmed the Lydar Forest and Camat Island encounter choices stay independent of mouse motion.

## Windows v0.8.1-beta

- Added the Windows pointer show/hide option. Verified both settings and the blue cursor after Alt+Tab in the exact Windows x64 release ZIP.

## Windows v0.8.0-beta

- Added Practice Pays Off as the first offline trophy. The popup and chime have separate controls.
- Verified that an upgrade to the v0.8.0-beta review package retains an earned local trophy, two disposable VMUs, settings, bindings and the imported disc. The upgrade builds with the GDI unavailable.

## Windows Beta v0.7.0-beta

- Added a live FPS and game-speed counter in Graphics.
- Added optional experimental FSR 1 upscaling. It defaults to Off.
- Added Training Read text and Back prompts, and fixed missed short keyboard taps on Confirm and Back.
- Clarified that RecompLauncher Easy Setup expects an already-patched English v1.2 disc.

## Windows Beta v0.6.0-beta

- Training’s Pass, Skip and Cancel prompts display the assigned keyboard, mouse or Xbox controls. Dreamcast mode restores the console artwork.
- Added Skip (X) to mouse remapping. Hold a mouse Back button to stop an active skip.

## Windows Beta v0.5.0-beta

- Added an adaptive Exit badge in Deck Building. Auto follows keyboard, mouse and Xbox inputs, including remapped controls. Dreamcast mode restores the original.
- Added horizontal wheel movement in Player’s Hand and the Deck Building action selector. Town retains vertical scrolling.
- Added direct Yes clicks to the new-save and load confirmations. Preserved the profile layout and VMU format.

## Windows Beta v0.4.0-beta

Adds optional RecompLauncher Easy Setup alongside the standalone wizard. On Windows 10, first import, build and Play passed in the launcher client. A test update rebuilt and played from the retained import with the GDI and tracks unavailable. The save and settings were preserved. [Release notes and download](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.4.0-beta)

## 0.1.0-alpha.1 candidate

- Verified image-backed boot, VMU creation and reload, Deck Building, Training, and automatic demo.
- Corrected stale BOOT dispatch where disc modules replace its code.
- Corrected movie texture row stride in the Digiplanet intro.
- Displayed English color names on the five starter-deck rows.

## After Alpha 0.1.0-alpha.1

- Display Player's Hand with a space in the duel's hand header. Verified in Training using a locally rebuilt executable.
- Added a Windows setup wizard preview with GDI verification and a guided patching workflow.

## December 4 development update

- Windows Setup Preview 2 corrected fresh-folder build failures on the test PC.
- Added the checklist-based progress dashboard, existing Alpha screenshots and an updated roadmap.
- Current engineering priority is one-time game-data import and a portable Windows player build.

## Disc-import engineering checkpoint

- Tested a read-only prototype that checks GDI layout and track integrity. Next comes a storage backend with equivalent reads.
- Identified the runtime libraries for future Windows packaging. The current Alpha setup continues to build from source.

## Imported-disc prototype and Training update

- Matched every stored sector of an English game dump against the regular GDI reader. The experimental build reached the title screen and played the automatic demo using imported data with the originals unavailable. The current release still uses GDI.
- The project owner completed a full Training match without issues. The gallery now shows Training gameplay, the town menu and deck construction.

## Imported save reload and Training

- The experimental imported-data build reloaded a saved town and passed Training startup with the original image and tracks unavailable. This covers entry into the match and interactive Card Text. The published Alpha continues to use GDI.

## Imported new-save round trip

- Created a new save in the experimental imported-data build, confirmed the starter deck and reloaded the same save in a fresh process. The original disc files were unavailable for both runs. The current public Alpha still uses GDI.

## Clean rebuild from imported data

- The experimental package passed SHA-256 verification on all six tracks. Dreamcomp then rebuilt the Windows executable from scratch using game data from the package alone. The original image and tracks were unavailable throughout. The public Alpha still uses GDI.

## Windows setup package selection

- The development wizard now verifies an existing imported package before building and opening Dreamcomp. The package workflow passed with the original files unavailable, and the GDI fallback was verified separately. The public download continues to use the GDI workflow.

## One-time import in development setup

- The development wizard now creates the local game-data package and its verification record together. Setup reopened the new copy while the original files were unavailable and separately verified the GDI fallback. The public Alpha download still uses GDI.

## Combined Windows import setup

- A blank-folder test on the existing Windows PC passed import, build and reopening while the original files were unavailable. The GDI fallback also passed. A separate clean Windows installation is still a release check. The public Alpha download remains unchanged.

## Independent Windows test preparation

- Prepared a source-only test kit for validating setup on a clean Windows installation.

## Clean Windows Sandbox verification

- Set up the build tools in a fresh Windows 10 Sandbox and built the game from a new source folder. Setup verified all six imported tracks and completed the build while the GDI and tracks were unavailable.
- The runtime checks resumed in the same guest after the build. Dreamcomp opened the imported selection, the game completed a 300-frame startup with zero traps, and the GDI fallback reopened after the disc files were unlocked. At that point the separate hardware test was still pending.

## Full Training duel from imported data

- The development build completed a scripted Training duel with the GDI and six tracks unavailable. The White starter played a Plains and lost in combat, and the game continued to the rewards screen. This run used accelerated, muted playback and exited with zero guest traps. The current Alpha download uses GDI.

## Normal-speed Training with audio

- The development build replayed a full Training duel from imported data at normal speed with Windows audio active and all original disc files locked. It reached Cards Obtained and exited with zero guest traps. The audio log recorded zero underruns and ten dropped blocks totaling about 0.12 seconds.

## Traced Training audio replay

- Repeated the match from imported data at normal speed with audio tracing on. The original disc files were locked throughout. The replay reached Cards Obtained and recorded zero guest traps, audio drops or audio underruns. The earlier drops did not recur and their timing remains unknown.

## Campaign and tutorial from imported data

- The Yeluk campaign duel against Harkoon reached a loss and the rewards screen in an accelerated, muted run.
- The first subtitled tutorial played at normal speed and returned to its menu with zero audio drops or underruns. Both checks used imported data with the original disc files locked and ended with zero guest traps and zero save writes.

## Uninterrupted Windows Sandbox verification

- One fresh Windows 10 Sandbox installed its tools, imported and verified six tracks, built the game, and booted from the imported copy while all seven source files were locked. Dreamcomp opened with the verified import and reopened with the GDI after the locks were released. The 300-frame boot reported zero guest traps and zero save writes.

## Compiler-free portable Windows Sandbox test

- A local prebuilt ZIP opened Dreamcomp and booted from the verified imported copy in a fresh offline Windows Sandbox with no compilers or SDKs. All seven source files stayed locked. The 300-frame boot read 371 sectors and reported zero guest traps and zero save writes. The Sandbox lacked the Vulkan support needed to open the game window. Windowed startup on a separate Windows PC remains open.
- The same ZIP ran in a game window on the project PC for 1,024 frames with the GDI and six tracks locked. It reported zero guest traps, save writes, audio drops or underruns at 15% volume.

## Second-PC test preparation

- Prepared a portable-player test for a second Windows PC without developer tools. The project PC rehearsal opened the game from the launcher's Start Game button using the imported copy. All seven source files were locked. It reached 1,024 frames with zero guest traps and zero save writes. The later qualification is recorded below.

## First-time portable import

- A local portable development ZIP created and verified its first import without a separate Python installation or build tools. The importer checked six tracks and 505,220 sectors. It refused to replace the existing import on a repeat attempt. Start Game opened the game window from the new copy with the GDI and all six tracks locked. The 1,024-frame startup had zero guest traps, save writes, audio drops or underruns at 15% volume.

## Portable ZIP replacement

- On the project Windows PC, the import-capable portable ZIP replaced the earlier player-only ZIP in the same folder. Start Game found the existing imported data, reloaded the disposable save into town, and kept 15% volume and 1x render scale. The GDI and all six tracks stayed locked. The game-data package, verification record, VMU and settings matched their original checksums. This was a package update with the same game executable.

## Imported display check

- Tested the imported copy on the project Windows PC with the GDI and all six tracks locked. The normal 16:9 request kept the 4:3 picture, with readable town menus and the Plains Card Text panel. The forced 16:9 render widened the same picture and stretched the menus, card graphics and mana icon. The verified fullscreen fallback kept the original proportions with side bars. True 16:9 remains in development.

## Optional stretch and player roadmap

- Added an optional Stretch choice to the development Graphics menu. Keep proportions remains the default. Default, selected Stretch and remembered Stretch passed on the project PC from imported data with the GDI and six tracks locked. The Training rendering capture is saved for later camera work. True widescreen remains on hold.
- Added the ordered roadmap for portable setup, mouse and keyboard, and both trophy tracks.

## In-game mouse navigation

- The development build adds mouse navigation on the first player slot. Left click confirms the highlighted choice, right click goes back and the wheel moves the highlight. It can be switched off in Controls. The imported-data test scrolled from Leave Town to Training, opened Training, moved between Card Text and Flavor Text, opened the Plains card text and backed out, with the GDI and all six tracks locked. Separate keyboard and virtual controller runs opened Training.

## Deck Building controls and trophy scope

- The mouse passed Deck Building from imported data with the GDI and six tracks locked. It opened Deck Building and selected Edit. Mouse, keyboard and a virtual controller each navigated to Ardent Militia's card details and backed out to the card menu. The 40-card deck and the disposable save stayed unchanged.
- Planned a compact local and launcher trophy set with regular progression and replayable challenges.

## Windows install choices and trophy ideas

- Documented the release ZIP in Explorer, PowerShell, Command Prompt and Git Bash, along with Git checkout and source ZIP routes. The three shell download and extraction tests produced the same Windows setup EXE.
- Drafted 24 possible offline and launcher trophies, with most unlocked through regular play and a few replayable challenges.

## First verified Training victory

- A player-controlled Training duel with the stock White starter deck reached **YOU WIN!** on the development Windows build. Armored Pegasus dealt the final five damage, leaving the opponent at zero life and the player at seven. The build used imported game data with the GDI and six tracks locked. The Alpha and saves were preserved. The test time limit ended the process after the win screen. The reward save and trophy trigger still need verification.

## Player setup and project name

- Renamed the public repository to `mtg-dreamcast-recomp`. Both the new download URL and the old redirect returned the same verified Alpha installer ZIP. Release tags continue to identify the testing stage and version.
- Put first-time setup and versioned downloads near the top of the public README. Recorded the graphics test order and the planned corner trophy badge and chime.

## Second-PC test preparation and graphics capability

- Prepared a one-step first-import and startup test for a second Windows PC. The test uses a disposable profile, with the original disc files locked after import. The later qualification is recorded below.
- Queried the graphics card and found 2×, 4× and 8× support for the tested color and depth attachments on the RTX 2080 Super. The result helps scope the upcoming anti-aliasing work.

## Independent Windows 11 player qualification

On a separate compiler-free Windows 11 PC, first import and game-window startup passed with the GDI and all six tracks locked after import. Dreamcomp Start Game reached 1,024 guest frames and read 892 sectors, with zero guest traps, VMU writes, audio drops or underruns. The PC used Windows 11 Home 26200.9974, a Core i7-9700K, 32 GB RAM and a Radeon RX 9070 XT with driver 32.0.32029.2010. This qualifies import and startup. Full campaign, every game mode and broader hardware compatibility remain open.

The Windows player is still a private candidate. The native executable contains copied bytes from the patched game and redistribution clearance is unresolved. The public Alpha download remains the source-build setup.

## Graphical import prototype and setup guides

The private x64 setup EXE opened the Windows picker, imported and verified the English v1.2 six-track set, opened Dreamcomp on the verified copy, and remembered the import after reopening. An engine with no linked translated game object rendered from imported data with the original files locked and exceeded the 1,024-frame run's time limit. The public release remains the source Alpha.

Added the [English translation patching guide](docs/INSTALL-ENGLISH-TRANSLATION.md) and the [source acquisition guide](docs/INSTALL-SOURCE.md) for Git, GitHub Desktop and source ZIP users.

## Local native build prototype

The Windows build prototype generates the game executable locally using an imported copy and prebuilt engine files. On the development PC it opened the game and ran 1,024 startup frames with the GDI and six tracks locked, with zero guest traps or save writes. It currently uses installed developer libraries. The [Windows setup guide](docs/WINDOWS-SETUP.md) describes the available source Alpha.

## Clean offline bundled Windows build

In a clean offline Windows Sandbox the development candidate imported and verified the disc, generated and retained the game's C++ locally, and built and started the player using its bundled tools. It completed 300 startup frames with the selected GDI and all six tracks locked and recorded zero game-code traps. The graphical click-through and release package review remain open. The public download remains the source-build preview.

## Windows setup and reopen check

The exact candidate passed Browse, import, build and launcher reopen in Windows Sandbox. The rendered startup check ran on regular Windows using that same locally built executable. Both launches reached the title with all seven original-format files unavailable, and the second opened after closing and restarting setup. The public download is still the source-build preview while release notices and corresponding source are prepared.

## Windows player package prepared for review

The setup now uses plain-language buttons and hover hints. The local Windows x64 review ZIP includes third-party notices, pinned source references and a source snapshot for the reusable engine and libraries. Package and source integrity checks passed. The public download is still the source-build preview while the new package is reviewed.

## Source rebuild and clean Windows setup check

The first independent rebuild caught a missing FreeType configuration file in the source archive. The corrected archive built successfully, and the rebuilt game passed 300 startup frames from imported data with the disc files locked. The exact review ZIP passed graphical import, build and reopen in an offline Windows Sandbox. Rendered gameplay in a clean hardware Vulkan environment remains open.

## Windows Player Preview 0.1.0-alpha.2

Published the graphical Windows setup with bundled build tools for a one-time import and local native build. Windows 10 graphical startup and an independent source rebuild passed. Independent hardware Vulkan testing of this exact ZIP on Windows 11 remains open. Setup Preview 2 is still available. [Release and installation steps](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.1.0-alpha.2)

## Optional Japanese-disc setup

The next setup preview adds an optional Japanese-disc route. It asks before downloading the official English v1.2 patch, verifies the download or an existing local patch, and guides the player through Universal Dreamcast Patcher. The existing English GDI route is also available. The published `v0.1.0-alpha.2` continues to use the manual patch guide. Import and build work without Vulkan. The game launcher and gameplay require a Vulkan-capable graphics driver.

The Japanese-to-English patch and import round trip passed offline with a freshly patched GDI and all six tracks. The existing public Alpha 2 archive remains available.

A Windows 10 development check built and played from a freshly patched English import using the bundled tools. With the staged GDI and all six tracks unreadable, the automatic demo reached its main phase, a fresh launcher process booted from the cached build, and a separate scripted Training check played a Plains using a disposable save. The demo and fresh launch ran with audio and recorded zero drops, underruns or guest traps. Training was accelerated and muted. The released Alpha 2 archive remains unchanged, and this result does not extend to Windows 11.

## Windows Player Preview v0.2.0-alpha.1 review

On Windows 10 with an RTX 2080 Super, the exact v0.1.0-alpha.2 and v0.2.0-alpha.1 review ZIPs were extracted into separate folders. They reused the same disposable imported package and cached executable while the staged GDI and six tracks denied reads. Both runs loaded the same save into town at the stored 2× resolution. The package, six-track inventory, save, settings and cached build matched their original SHA-256 checksums. Both prereleases are available.

The downloader from the exact v0.2.0-alpha.1 review ZIP fetched the official English v1.2 patch from the translator’s GitHub release. It verified the 245,400,933-byte file against the expected SHA-256, left no partial file, and refused to overwrite it on retry. This check ran the wizard’s download code directly. The graphical confirmation and folder selection were outside this live test. The tested archive is now available as v0.2.0-alpha.1.

## Windows Player Preview v0.2.0-alpha.1 released

The reviewed Windows x64 package is available as a prerelease. It adds the optional English patch download and verification guide for original Japanese disc owners. The Windows 10 update test preserved the local import, saves and settings. Alpha 2 remains available. [Release and downloads](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.1)

The development setup displays an animated build indicator and names the three build stages. The compiler exposes stage changes rather than a reliable time-based percentage.

## Build progress verified in v0.2.0-alpha.2 review

On Windows 10, a fresh profile imported a complete English v1.2 test GDI, then the new setup’s Build game button ran the bundled compiler. The animated bar showed all three steps and remained responsive during 262 seconds of compilation. Setup cleared the bar at completion and opened Dreamcomp from the imported package. The v0.2.0-alpha.2 review ZIP contains the tested wizard. v0.2.0-alpha.1 remains available.

## Windows Player Preview v0.2.0-alpha.2 released

Published the exact reviewed ZIP with the verified three-stage build indicator. v0.2.0-alpha.1 remains available. Prioritized controls and graphics, with optional RecompLauncher Easy Setup and targeted gameplay checks after them. [Release and downloads](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.2)

## Development controls and fast-forward

The Windows development build saves keyboard and controller mappings through Dreamcomp Controls. Its adjustable hold-to-fast-forward shortcut defaults to F8 or R3 when free. A disposable-save check exercised virtual R3 at 3x and a remapped keyboard key at 4x, then returned to normal speed on release. The controller route reached Training dialogue. Both runs recorded zero guest traps, audio drops, audio underruns or VMU writes. The released Alpha is unchanged.

## Development mouse remapping and sensitivity

The Windows 10 development test saved a right-click Confirm mapping and 200% wheel sensitivity through Dreamcomp. Two half-detent SDL wheel events selected Training, and the remapped right click entered its dialogue. The copied VMU stayed unchanged, with zero guest traps or VMU writes. The tested mouse feature is menu navigation.

## Windows Player Preview v0.2.0-alpha.3 released

Published the reviewed Windows x64 ZIP with keyboard and controller remapping, adjustable hold-to-fast-forward, and mouse remapping with wheel sensitivity. The previous Alpha remains available. [Release notes and download](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.3)

## Experimental Training widescreen

A Windows development build widened the Training battlefield without changing the original proportions. Title and town menus kept their centered 4:3 framing. The experiment remains separate from the released player.

## 16:9 Graphics option in development

The development build keeps 4:3 as the default and adds 16:9 for verified battlefields. The attract demo and Yeluk campaign battle show additional scenery at the sides, and menus and card panels preserve their original proportions. Stretch is a separate option. The setup also supports a resizable window and exact starting window dimensions.

## Windows Player Preview v0.2.0-alpha.4 released

The verified Windows x64 ZIP adds 16:9 for supported battles, optional Stretch, and exact starting window dimensions. Original 4:3 remains the default. A clean extraction built locally from imported data and ran the no-input demo on Windows 10. [Release notes and download](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.4)

## Alpha 3 to Alpha 4 upgrade verified

On Windows 10, Alpha 4 setup built from an existing Alpha 3 import while the source disc files were unavailable. The saved profile and old build were preserved. The same save reloaded and played Training.

## Alpha 4 campaign round trip

The published Alpha 4 build completed the Harkoon result and rewards, saved on its disposable VMU, and opened Vestas after a fresh-process reload. That run ended in a loss.

## Alpha 4 Harkoon victory and reload

On Windows 10 a disposable test lowered Harkoon's life before an in-game hit. The game recorded the win, awarded cards, and saved. The published Alpha 4 player reloaded the same save and showed the post-victory campaign dialogue. The newly unlocked Harkoon rematch reached its playable opening hand. Unassisted and later campaign progression remain open.

## Alpha 4 Vestas victory and Ashuza unlock

An input-only test build played Vestas with the stock White deck and won under normal duel rules. The published Alpha 4 player reloaded the disposable save and reached Ashuza's opening hand. The run used Windows 10.

## Windows Beta (v0.3.0-beta)

The local build places the bundled C++ runtime libraries beside the player. A Windows 10 build and headless launch passed with only Windows system folders on PATH. The release ZIP passed first-time graphical import, Build, Play and reopen on Windows 10 with Vulkan and Windows-only PATH. [Release notes and download](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.3.0-beta)
