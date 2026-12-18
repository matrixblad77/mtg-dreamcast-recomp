# Archived Windows source Alpha 0.1.0-alpha.1

This guide records the original direct-GDI source workflow. See [Get the source on Windows](INSTALL-SOURCE.md) for the current beta source and rebuild instructions.

Build the port locally from your own English-patched v1.2 Dreamcast GDI for HDR-0116. Keep the GDI and all its track files together. The game reads that image at runtime. If you start with the Japanese disc, apply your own compatible v1.2 patch to a separate copy with Universal Dreamcast Patcher before setup. A separate Japanese native build profile is still in development.

## Build and run

Install Python, Git, CMake 3.24 or later, Ninja, Visual Studio 2022 Build Tools with the C++ and Clang tools, and the Vulkan SDK. Open an x64 Visual Studio developer PowerShell and confirm that `clang-cl`, `llvm-rc`, and `glslc` are on PATH. Extract the source into a writable folder and open that folder in the shell.

### Guided setup

If you downloaded the tagged Alpha ZIP, use the manual steps below. To use this helper, [download the current source ZIP](https://github.com/matrixblad77/mtg-dreamcast-recomp/archive/refs/heads/main.zip). Change the example path to your own GDI.

```powershell
.\scripts\Setup-WindowsAlpha.ps1 -Disc 'D:\Games\Magic\Magic - The Gathering EngT.gdi'
```

The script gets the pinned Dreamcomp dependency, installs its local SDL3 dependency, verifies and extracts the boot file, builds the port and opens the launcher. Allow time for the first build. For later launches, run `.\scripts\Setup-WindowsAlpha.ps1 -RunOnly`. Pass `-Disc` again if you moved your image. Use `-BuildOnly` to build without opening the launcher.

### Manual setup

Run these commands from the port source directory. Change the example GDI path to your own descriptor.

```powershell
git clone --recursive https://github.com/danielgomesvieira2000/dreamcomp.git dreamcomp
git -C dreamcomp checkout 2f7b7c333e1600ba70c506b86ae1789edf8d5447
git -C dreamcomp submodule update --init --recursive
foreach ($name in 'linear-texture-stride.patch', 'vmu-integrity.patch') {
    $patch = (Resolve-Path "patches/dreamcomp/$name").Path
    git -C dreamcomp apply --ignore-space-change --check $patch
    git -C dreamcomp apply --ignore-space-change $patch
}
python dreamcomp/tools/dc.py deps
python dreamcomp/tools/dc.py doctor
python dreamcomp/tools/dc.py setup . --disc 'D:\Games\Magic\Magic - The Gathering EngT.gdi'
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl -DWITH_LZMA_ASM=OFF
cmake --build build --target mtg_boot --parallel 4
python dreamcomp/tools/dc.py run .
```

Use the built-in Dreamcomp launcher. Keep the development interpreter enabled for code loaded from disc modules. Regular saves use the Dreamcast memory card under the per-user Dreamcomp settings folder. Back up that card before testing an update.

## Test coverage and known issues

Historical Windows 10 tests exercised the title menu, new VMU creation and reload, Deck Building, Training, and the automatic demo. The owner separately reported testing multiple modes, settings, and navigation without another loading freeze. The Digiplanet video was checked at three previously corrupted frames. These checks cover the recorded routes. A full campaign, broader hardware coverage, Japanese builds, and native compilation of every overlay remain open.

Before filing a bug, record the source revision, Windows and GPU model, game version, exact menu or card, and whether the issue repeats. Use the local gameplay capture script for repeatable captures. Share a short redacted log excerpt. Keep disc data, save images, captured game art, and personal paths out of public reports.

**The original English translation by AstralLee (AstraleAmalthea) made this project possible in its current English-accessible form.** Dreamcomp and contributors provide the recompilation framework, launcher, and runtime. This source preview distributes original port code under GPL-2.0. Build output is generated locally from the owner's disc.
