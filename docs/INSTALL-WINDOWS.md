# Install the Windows player

The current Windows x64 testing prerelease is **v0.9.21-beta**. The Windows ZIP excludes the two Microsoft runtime DLLs. Install the [Microsoft Visual C++ v14 x64 Redistributable](https://aka.ms/vc14/vc_redist.x64.exe) separately if it is not already installed. Play requires a Vulkan-capable graphics driver. Use your own English-patched v1.2 GDI and keep all six tracks nearby for the first import. If you have the Japanese original, [prepare a separate English copy](INSTALL-ENGLISH-TRANSLATION.md).

**Use GDI for this Setup.** Both the standalone Windows wizard and RecompLauncher Easy Setup require the English v1.2 `.gdi` descriptor and its six track files. CHD files are unsupported for import.

## File Explorer

[Download Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.21-beta/Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip). In File Explorer, right-click the ZIP and choose **Extract All**. Open `MTG-Player.exe` from the extracted folder.

## HD Texture Packs

### Open the Builder from a RecompLauncher installation

1. Install or update to an available release that bundles the helper. Packages from **v0.9.16-beta.4** onward include it. The helper arrives beside `MTG-Player.exe` and the `recompdata` folder.
2. Close the game, then double-click `MTG-Open-Builder.cmd` and choose **HD textures…**. No separate helper download or manual copying is required.
3. Use RecompLauncher **Play** to start the game. If RecompLauncher shows **Finish the Update**, complete that one-time verification. The update can relink from compatible compiled game data without importing or translating again.

### Open the Builder from a standalone installation

Close the game and open `MTG-Player.exe` directly from the folder where you extracted the standalone Windows ZIP. Choose **HD textures…** after your initial import and build are complete. Standalone users can use this existing entry point for pack management.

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

## PowerShell

Run from a writable folder. These commands download the same ZIP and open the same graphical setup.

```powershell
$url = 'https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.21-beta/Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip'
Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile 'Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip'
Expand-Archive -LiteralPath 'Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip' -DestinationPath 'MTG-Player-v0.9.21-beta'
Start-Process -FilePath '.\MTG-Player-v0.9.21-beta\MTG-Player.exe'
```

## Command Prompt

```bat
curl.exe -fL "https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.21-beta/Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip" -o "Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip" && mkdir "MTG-Player-v0.9.21-beta" && tar.exe -xf "Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip" -C "MTG-Player-v0.9.21-beta" && start "" "MTG-Player-v0.9.21-beta\MTG-Player.exe"
```

## Git Bash on Windows

```bash
curl -fL 'https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.21-beta/Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip' -o 'Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip' &&
unzip -q 'Magic-The-Gathering-Recomp-v0.9.21-beta-Windows-x64.zip' -d 'MTG-Player-v0.9.21-beta' &&
./MTG-Player-v0.9.21-beta/MTG-Player.exe
```

## Finish setup

Select **Choose game disc**, pick the English `.gdi`, then select **Build game**. The bar shows the current build step. Compiling is step 2 of 3 and can take several minutes. Open the game launcher and choose **Start Game**. Later launches use the imported copy. Import and build work without Vulkan. The launcher and gameplay require a Vulkan-capable graphics driver. The bundled player does not require the Vulkan SDK.

## RecompLauncher catalog setup

**Magic: The Gathering is now listed in the RecompLauncher catalog.** Open the [game’s catalog page](https://recomplauncher.com/game/mtg-dreamcast-recomp) to add it to your RecompLauncher library, then follow Easy Setup.

For the first import, select your already-patched English v1.2 `.gdi` with all six track files beside it. CHD files are not supported for import. If you have the Japanese original, [apply the English v1.2 patch to a separate copy](INSTALL-ENGLISH-TRANSLATION.md) first. The standalone ZIP’s `MTG-Player.exe` also provides guided patch setup.

When a new Beta is available, open the game in your RecompLauncher library and select **Update**. RecompLauncher keeps its own import, save and settings in `recompdata` inside its game folder. Back up that folder before an update. The standalone player’s profile remains in Local AppData.

## Skip the opening logos and movies

From **v0.9.4-beta**, press **Esc** inside the running game and choose **General → Auto-skip startup → On**, then **Apply** and restart. The default is Off. In **v0.9.3-beta**, look under **Controls → Mouse options**, below **Free blue cursor**. About Magic is still available for the tutorial videos.

**Tutorial Videos** · Press **Esc → General → Tutorial Videos**. Choose **Enhanced English** (default, English AI narration) or **Original Dreamcast** (Japanese audio), select **Apply**, then restart the game. [Details](TUTORIAL-VIDEO-ENHANCEMENT.md)

## Back up and restore saves

1. Close the game and Setup. In File Explorer, copy the entire `%LOCALAPPDATA%\MTG Dreamcast Recomp` folder to a dated backup. If you use a different profile location, copy that folder instead. Keep the VMU, settings, controller bindings, imported game, and any `Local trophies` subfolders together.
2. To restore, copy the backup into a new folder beside the current profile while the game and Setup are still closed. Wait for the copy to finish and compare it with the backup. If the copy reports an error, leave the current profile in place.
3. Rename the current profile to a different name so you can roll back. Rename the finished copy to the original profile name. If that rename fails, put the original profile name back before starting the game.
4. Launch the player and use **Continue** to check the restored VMU. Keep the backup and the previous profile until you confirm the restore. Keep the previous Beta ZIP available for recovery.

**Trophies are local only. No cloud sync.** Close the player and copy the whole Local trophies folder beside settings.ini, including empty directories. RecompLauncher backs up the VMU separately. Normal VMU saving is independent of trophy eligibility. Back up the whole profile to preserve locally earned trophies as well as VMU saves. Cheat eligibility and save states are planned. The project excludes rewind.

## Reporting problems

Include the release tag and the steps to reproduce the problem.

Windows beta v0.9.13 and later keep a small text report in the profile's **Support Reports** folder.

- Standalone player: paste `%LOCALAPPDATA%\MTG Dreamcast Recomp\Support Reports` into File Explorer.
- RecompLauncher: open the installed game folder, then `recompdata\Support Reports`.

- **Crash or unexpected exit:** Attach `last-failed-play-report.log` if its UTC start time matches the failed session. It keeps the most recent failure even after a later successful launch.
- **Slowdown, audio, or input problem:** Attach `last-play-report.log` from the affected session.
- **Freeze or forced close:** Copy `last-play-report.log` before launching again. If the launcher could not record the exit, the failure log may be missing or may describe an earlier session.

The report is plain text. It includes the session start date and time in UTC, release version, launch route, last checkpoint, aggregate frame and audio counters, and exit category when available. The game keeps reports locally until you choose to share them. You can report a problem without a log. If you want to include one, review it first, then drag the matching file into the GitHub issue description. Include the beta version and the steps that led to the problem. Issues are public. Keep personal information, save files and disc images out of attachments. [Report a problem on GitHub](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues)

## Updating an earlier Windows Player Preview

Close the player and setup. Extract the new ZIP to a new folder and open its setup. Standalone uses the existing Windows per-user profile and reuses a cached executable when the build recipe matches. If the recipe changes, Setup can rebuild from the existing import. Keep both the profile backup and earlier ZIP available.

## Previous setups

[Windows v0.3.0-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.3.0-beta) and [Alpha 4](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.4) remain available.

[Windows Player Preview v0.2.0-alpha.2](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.2) remains available.

[Windows Player Preview v0.2.0-alpha.1](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.1) remains available.

[Windows Player Preview v0.1.0-alpha.2](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.1.0-alpha.2) remains available.

[Setup Preview 2](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.1.0-alpha.1) remains available for the original source-build workflow. [Older setup instructions](WINDOWS-SETUP.md)

## Source and development builds

See the [Windows source guide](INSTALL-SOURCE.md) for the matching beta source package, Git checkout and legacy build instructions.

## Controls and editable bindings

Open **Controls** in Dreamcomp, choose **Edit Profile**, then select the keyboard or controller profile. A control can have two bindings. Select a binding box and press the key or controller input you want to use. Changes are saved automatically. Use **Reset to defaults** on the profile you want to reset.

On Windows, the default bindings file is `%APPDATA%\dream-recomp\dream-recomp\bindings.txt`. The menu creates it after the first change. Close the game and launcher before editing. Keep the `[keyboard]` and `[gamepad]` sections intact. For example, place `a = key:K` under `[keyboard]` and `a = button:x` under `[gamepad]`. A `.2` suffix selects the second slot. An empty primary value clears that binding.

### Fast-forward

In Controls, **Fast-forward** appears in both binding profiles. Hold **F8** or **R3** by default, and release it to return to normal speed. A binding assigned to a game action takes priority. Use the **Fast-forward** speed button in the Controls footer to cycle 2x, 3x, and 4x. Audio is muted while speeding up and resumes on release.

For a profile configured by hand, set `fast_forward_speed = 3` above the device sections. Use `fast_forward = key:F8` under `[keyboard]` and `fast_forward = button:rightstick` under `[gamepad]`. An advanced profile can point `DREAMCOMP_BINDINGS_FILE` to a separate bindings file.

### Mouse options

Open **Esc → Controls → Mouse & Cursor**. **In-game mouse controls** enables left-click Confirm, right-click Back, the wheel, the original animated blue cursor and town pointing on supported screens. There are no separate blue-cursor or town-pointing switches. It starts On for fresh profiles and after a settings reset. Existing preferences stay in place until you change the combined setting. Choose **Apply** and restart after changing it or any mouse bindings.

**Show Windows arrow** starts Off. Settings still uses the Windows arrow, and **F9** temporarily toggles it during play. Current source ignores the obsolete **Point at deck actions** preference. Use the wheel or directional controls to move between Edit, Rename and Delete.

In the opening hand, use the wheel or side arrows to change cards. Click Info in Hand and Field card menus, or scroll between their commands. Click a location on the world map after leaving Magic Heart. Click **Magic Heart** to return to town. Held controller input takes priority. Move the mouse after releasing the controller to switch back.

To reset game preferences, choose **Settings → General → Restore default settings**, confirm, and restart. Your saves, imported game data, trophies, mods, and custom button bindings are kept.

Under **Settings → General**, turn **Play title-screen demo** On and apply to restore the idle title-screen match. It defaults to Off. **Auto-skip startup** separately controls opening logos and movies.

## Game view and window size

In **Graphics**, use **Game view** to select **4:3 Original** (default) or **16:9 Expanded**. Supported battles show more of the field. Menus keep their original proportions. **Picture fit → Stretch** is optional. Drag the window edges to resize, or set an exact startup size with `window_size = 1120x650` in the player settings. Internal resolution remains a separate option.

Choose **Graphics → Presentation Mode** and restart after Apply. Standard (FIFO) is the default and fallback. Mailbox can improve pacing. Immediate allows tearing. The frame limit remains independent. **Anti-Aliasing** starts Off. Choose FXAA or SMAA and Apply. Leave FSR 1 Off for AA. Preserve Card Clarity skips recognized card views. Full Game includes cards on direct renders and may soften text. [Graphics guide](GRAPHICS-QUALITY-AND-PRESENTATION.md)

### Quick FPS and game-speed check

1. Open the **Beta version you are testing** the way you normally play and use a disposable save. Record its release tag and use the same version for both readings. In **Graphics**, choose **Game view → 4:3 Original**, **Resolution → Original**, **Window mode → Windowed**, and **Picture fit → Keep proportions**. Turn **FPS counter** on and **FSR 1 (experimental)** off. Select **Apply** and return to the game.
2. Enter **Training** and wait until you can act on your first turn. Keep the window focused and let it run for about 15 seconds with no input or fast-forward. Record both numbers on the FPS counter and whether audio sounds normal, choppy, or slow. If you cannot get into Training, use the title screen before the demo starts and label the scene.
3. If you normally use different graphics settings or a different monitor, repeat the same scene after changing **one** thing. Keep the other settings and the window size the same. A baseline alone is useful.
4. Share the launch method, monitor and refresh rate if known, and both results. Example: `Training, RecompLauncher, 60 Hz, windowed. Baseline 60 FPS / 1.00×, audio normal. With Resolution at 2×: 38 FPS / 0.74×, audio choppy.`

**FPS** counts presented frames. **1.00×** means the game is running at its usual speed. Consistently low FPS with speed near 1.00× points to uneven or less frequent presentation. Speed below 1.00× means gameplay itself is running slowly. These readings help identify what to investigate next.

FSR 1 is an optional scaling filter that applies when the game image is enlarged. Both FSR and the FPS counter default to Off.

## Button prompts and mouse navigation

Choose **Controls → Button prompts → Auto** to follow the last input you used. Choose **Xbox**, **Keyboard & mouse**, or **Dreamcast** to set a preference. Prompts show the assigned controls for Deck Building Exit and Training Pass, Skip, Cancel, Read text and Back.

Scroll up for Left and down for Right in Player’s Hand and the Deck Building action selector. Town still scrolls vertically. Click **Yes** directly in the save creation and load confirmations.

To use the mouse for skipping in Training, set a button to **Skip (X)** in **Controls → Mouse & Cursor** (**Mouse options** in the previous Beta), apply the change and reopen the game. Hold a mouse button assigned to **Back (B)** to stop an active skip.
