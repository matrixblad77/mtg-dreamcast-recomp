# Install the Windows Alpha

All options on this page use your own English-patched v1.2 Dreamcast GDI. Keep the descriptor and its six tracks together. If you have a Japanese v1.011 disc, follow the [patching steps](WINDOWS-SETUP.md) for a separate copy. The published Alpha builds locally. Install the [Windows build requirements](ALPHA.md#build-and-run) before choosing **Build game**.

| Choose this | What you use |
|---|---|
| **Explorer** | Download the release ZIP, choose **Extract All**, and double-click the setup EXE. |
| **PowerShell** | Download and extract the same release ZIP with Windows commands. |
| **Command Prompt** | Use Windows `curl.exe` and `tar.exe`. |
| **Git Bash on Windows** | Use `curl` and `unzip` from Git for Windows. |
| **Git source checkout** | Clone the repository for the PowerShell build helper and source edits. |

## Explorer

Download [Windows Setup Preview 2](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.1.0-alpha.1/mtg-windows-setup-preview-2.zip). In Explorer, right-click the ZIP, choose **Extract All**, then open `MTG-Alpha-Setup.exe` in the extracted folder. Keep the EXE beside the files it came with.

## PowerShell

Run from a writable folder you want to use for setup.

```powershell
$url = 'https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.1.0-alpha.1/mtg-windows-setup-preview-2.zip'
Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile 'MTG-Windows-Setup.zip'
Expand-Archive -LiteralPath 'MTG-Windows-Setup.zip' -DestinationPath 'MTG-Windows-Setup'
Start-Process -FilePath '.\MTG-Windows-Setup\MTG-Alpha-Setup.exe'
```

## Command Prompt

Run the Windows commands from a writable folder. The `&&` chain stops if a command fails.

```bat
curl.exe -fL "https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.1.0-alpha.1/mtg-windows-setup-preview-2.zip" -o "MTG-Windows-Setup.zip" && mkdir "MTG-Windows-Setup" && tar.exe -xf "MTG-Windows-Setup.zip" -C "MTG-Windows-Setup" && start "" "MTG-Windows-Setup\MTG-Alpha-Setup.exe"
```

## Git Bash on Windows

Use Git Bash from Git for Windows. The extracted setup and game run on Windows.

```bash
curl -fL 'https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/download/v0.1.0-alpha.1/mtg-windows-setup-preview-2.zip' -o 'MTG-Windows-Setup.zip' &&
unzip -q 'MTG-Windows-Setup.zip' -d 'MTG-Windows-Setup' &&
./MTG-Windows-Setup/MTG-Alpha-Setup.exe
```

## Finish the wizard

In **MTG Alpha Setup**, choose your English-patched `.gdi`, select **Build game**, and wait for the success message. Select **Open launcher** and use Dreamcomp's **Load Game** to pick the GDI on the first launch. Your game executable is built into the local `build/game` folder. Keep your existing save backed up when switching Alpha builds. [Windows setup wizard help](WINDOWS-SETUP.md)

## Git source checkout

After installing the build tools, run this in an x64 Visual Studio developer PowerShell. Change the example disc path to your own.

```powershell
git clone https://github.com/matrixblad77/mtg-dreamcast-recomp.git
Set-Location mtg-dreamcast-recomp
.\scripts\Setup-WindowsAlpha.ps1 -Disc 'D:\My Games\Magic English v1.2.gdi'
```

You can also [download the current source ZIP](https://github.com/matrixblad77/mtg-dreamcast-recomp/archive/refs/heads/main.zip), extract it and run the same PowerShell helper inside it. Use the [manual build guide](ALPHA.md#manual-setup) for the individual commands. The source helper fetches the pinned Dreamcomp dependency during setup.

## Compiler-free player

On a separate compiler-free Windows 11 PC, first import and game-window startup passed with the GDI and all six tracks locked after import. Dreamcomp Start Game reached 1,024 guest frames and read 892 sectors, with zero guest traps, VMU writes, audio drops or underruns. The PC used Windows 11 Home 26200.9974, a Core i7-9700K, 32 GB RAM and a Radeon RX 9070 XT with driver 32.0.32029.2010. This qualifies import and startup. Full campaign, every game mode and broader hardware compatibility remain open. The Windows player is still a private candidate. The native executable contains copied bytes from the patched game and redistribution clearance is unresolved. The public Alpha download remains the source-build setup.

## Graphical player under development

The new setup EXE opens the Windows GDI picker, checks the six files, and offers a separate file picker for a missing track. The importer verifies the English boot data, copies the tracks, and verifies the new local package before making it available. The intended install is to extract the full player ZIP and double-click the setup EXE. Game data, settings and the save card live outside the ZIP in a separate per-user folder so replacing the player can preserve them. The prototype is private. For the available download, use the source Alpha above. [Prepare English v1.2 files](INSTALL-ENGLISH-TRANSLATION.md)

## First session

Start with the original 4:3 shape. In Dreamcomp Graphics, Resolution **Original** is the baseline. Try **2×** internal resolution if the game has performance to spare. This controls rendering inside the game. Use the window or fullscreen setting to change where it is displayed.

For a first play check, open the game from the launcher, load or create a save, reach town, and try Deck Building or Training. If something blocks setup, report the release tag, Windows version, graphics card, and the step that stopped. Include the message shown by setup. Keep disc files and saves local. [Report a setup issue](https://github.com/matrixblad77/mtg-dreamcast-recomp/issues/new/choose)
