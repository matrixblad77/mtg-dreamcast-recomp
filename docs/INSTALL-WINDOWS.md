# Install the Windows player

The current Windows x64 testing prerelease is **v0.9.13-beta**. The Windows ZIP excludes the two Microsoft runtime DLLs. Install the [Microsoft Visual C++ v14 x64 Redistributable](https://aka.ms/vc14/vc_redist.x64.exe) separately if it is not already installed. Play requires a Vulkan-capable graphics driver. Use your own English-patched v1.2 GDI and keep all six tracks nearby for the first import. If you have the Japanese original, [prepare a separate English copy](INSTALL-ENGLISH-TRANSLATION.md).

**Use GDI for this Setup.** Both the standalone Windows wizard and RecompLauncher Easy Setup require the English v1.2 `.gdi` descriptor and its six track files. CHD files are unsupported for import.

## File Explorer

[Download Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.13-beta/Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip). In File Explorer, right-click the ZIP and choose **Extract All**. Open `MTG-Player.exe` from the extracted folder.

## PowerShell

Run from a writable folder. These commands download the same ZIP and open the same graphical setup.

```powershell
$url = 'https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.13-beta/Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip'
Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile 'Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip'
Expand-Archive -LiteralPath 'Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip' -DestinationPath 'MTG-Player-v0.9.13-beta'
Start-Process -FilePath '.\MTG-Player-v0.9.13-beta\MTG-Player.exe'
```

## Command Prompt

```bat
curl.exe -fL "https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.13-beta/Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip" -o "Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip" && mkdir "MTG-Player-v0.9.13-beta" && tar.exe -xf "Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip" -C "MTG-Player-v0.9.13-beta" && start "" "MTG-Player-v0.9.13-beta\MTG-Player.exe"
```

## Git Bash on Windows

```bash
curl -fL 'https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.9.13-beta/Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip' -o 'Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip' &&
unzip -q 'Magic-The-Gathering-Recomp-v0.9.13-beta-Windows-x64.zip' -d 'MTG-Player-v0.9.13-beta' &&
./MTG-Player-v0.9.13-beta/MTG-Player.exe
```

## Finish setup

Select **Choose game disc**, pick the English `.gdi`, then select **Build game**. The bar shows the current build step. Compiling is step 2 of 3 and can take several minutes. Open the game launcher and choose **Start Game**. Later launches use the imported copy. Import and build work without Vulkan. The launcher and gameplay require a Vulkan-capable graphics driver. The bundled player does not require the Vulkan SDK.

## Optional RecompLauncher setup

Until the game has a catalog listing, add it manually.

1. Open **Library → Add a Recomp** in RecompLauncher.
2. Paste `https://github.com/matrixblad77/mtg-dreamcast-recomp`.
3. Choose the artwork and accept to add the game to your library.
4. Open the game entry and follow Easy Setup. Select your already-patched English v1.2 `.gdi` with all six tracks beside it.
5. When a new Beta is available, open the game in your library and select **Update**.

If you have the Japanese original, [apply the English v1.2 patch to a separate copy](INSTALL-ENGLISH-TRANSLATION.md) before using Easy Setup. Open `MTG-Player.exe` from the standalone ZIP for guided patch setup.

RecompLauncher keeps its own import, save and settings in `recompdata` inside its game folder. Back up that folder before an update. The standalone player’s profile remains in Local AppData.

### Catalog and artwork

For a future catalog submission, use **Magic: The Gathering (Sega Dreamcast, 2001, Japan)** as the original game and the Windows Beta release from this repository. RecompLauncher’s published Beta procedure lets its maintainers enable an open Beta for a specified GitHub prerelease. [Catalog submission](https://recomplauncher.com/submit?platform=pc) · [RecompLauncher Beta guidance](https://github.com/elripalda/RecompLauncher/blob/main/docs/DEVELOPERS.md#betas)

Use artwork for the 2001 Dreamcast release. If automatic lookup gives a different game, use the correct image manually. The catalog form asks for a square icon and at least one actual gameplay screenshot, with optional wide grid, backdrop and transparent logo. Use original or cleared files. The project’s existing [Training gameplay screenshot](../assets/screenshots/training.png) illustrates the type of in-game capture. [Artwork requirements](https://recomplauncher.com/submit?platform=pc)

## Skip the opening logos and movies

From **v0.9.4-beta**, press **Esc** inside the running game and choose **General → Auto-skip startup → On**, then **Apply** and restart. The default is Off. In **v0.9.3-beta**, look under **Controls → Mouse options**, below **Free blue cursor**. About Magic is still available for the tutorial videos.

The beta plays the original tutorial videos from the English v1.2 patch. [Optional tutorial video research](TUTORIAL-VIDEO-ENHANCEMENT.md)

## Back up and restore saves

1. Close the game and Setup. In File Explorer, copy the entire `%LOCALAPPDATA%\MTG Dreamcast Recomp` folder to a dated backup. If you use a different profile location, copy that folder instead. Keep the VMU, settings, controller bindings, imported game, and any `Local trophies` subfolders together.
2. To restore, copy the backup into a new folder beside the current profile while the game and Setup are still closed. Wait for the copy to finish and compare it with the backup. If the copy reports an error, leave the current profile in place.
3. Rename the current profile to a different name so you can roll back. Rename the finished copy to the original profile name. If that rename fails, put the original profile name back before starting the game.
4. Launch the player and use **Continue** to check the restored VMU. Keep the backup and the previous profile until you confirm the restore. Keep the previous Beta ZIP available for recovery.

Normal VMU saving is independent of trophy eligibility. Back up the whole profile to preserve locally earned trophies as well as VMU saves. Cheat eligibility and save states are planned. The project excludes rewind.

## Reporting problems

Include the release tag and the steps to reproduce the problem.

Windows beta v0.9.13 and later keep a small text report in the profile's **Support Reports** folder.

- Standalone player: paste `%LOCALAPPDATA%\MTG Dreamcast Recomp\Support Reports` into File Explorer.
- RecompLauncher: open the installed game folder, then `recompdata\Support Reports`.

- **Crash or unexpected exit:** Attach `last-failed-play-report.log` if its UTC start time matches the failed session. It keeps the most recent failure even after a later successful launch.
- **Slowdown, audio, or input problem:** Attach `last-play-report.log` from the affected session.
- **Freeze or forced close:** Copy `last-play-report.log` before launching again. If the launcher could not record the exit, the failure log may be missing or may describe an earlier session.

The report is plain text. It includes the session start date and time in UTC, release version, launch route, last checkpoint, aggregate frame and audio counters, and exit category when available. The game keeps reports locally until you choose to share them. Attach the matching log and include the reproduction steps. [Report a problem on GitHub](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues)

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

Open **Esc → Controls → Mouse & Cursor**. **In-game mouse controls** enables left-click Confirm, right-click Back, the wheel, the original blue cursor and town pointing. It starts On for fresh profiles and after a settings reset. Existing preferences stay in place until you change the combined setting. Choose **Apply** and restart after changing it or any mouse bindings.

**Show Windows arrow** starts Off. Settings still uses the Windows arrow, and **F9** temporarily toggles it during play. **Point at deck actions (experimental)** starts Off and only affects hover on Edit, Rename and Delete.

In the opening hand, use the wheel or side arrows to change cards. Click Info in Hand and Field card menus, or scroll between their commands. Click a location on the world map after leaving Magic Heart. Click **Magic Heart** to return to town. Held controller input takes priority. Move the mouse after releasing the controller to switch back.

To reset game preferences, choose **Settings → General → Restore default settings**, confirm, and restart. Your saves, imported game data, trophies, mods, and custom button bindings are kept.

Under **Settings → General**, turn **Play title-screen demo** On and apply to restore the idle title-screen match. It defaults to Off. **Auto-skip startup** separately controls opening logos and movies.

## Game view and window size

In **Graphics**, use **Game view** to select **4:3 Original** (default) or **16:9 Expanded**. Supported battles show more of the field. Menus keep their original proportions. **Picture fit → Stretch** is optional. Drag the window edges to resize, or set an exact startup size with `window_size = 1120x650` in the player settings. Internal resolution remains a separate option.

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
