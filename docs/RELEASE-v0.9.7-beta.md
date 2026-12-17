# Magic: The Gathering Dreamcast Recomp v0.9.7-beta

Windows x64 testing prerelease. The Windows ZIP excludes the two Microsoft runtime DLLs. Install the [Microsoft Visual C++ v14 x64 Redistributable](https://aka.ms/vc14/vc_redist.x64.exe) separately if it is not already installed. Playing requires a Vulkan-capable driver. Windows 10 x64 qualification is complete for the tested setup, startup and save paths. Windows 11 qualification of this build is pending.

## Install or update

1. Close the game. Keep the previous ZIP and back up your player profile before upgrading.
2. Extract `Magic-The-Gathering-Recomp-v0.9.7-beta-Windows-x64.zip` into a fresh folder and open `MTG-Player.exe`. Alternatively use RecompLauncher Easy Setup.
3. For first setup, supply your own English-patched v1.2 Dreamcast GDI with all six tracks beside it. The local import is reused for later starts. The [Windows guide](https://github.com/matrixblad77/mtg-dreamcast-recomp/blob/v0.9.7-beta/docs/INSTALL-WINDOWS.md) covers installation, backup and rollback.

## Changes and verified coverage

- Mouse-wheel selection works on the About Magic exit prompt.
- VMU saves use staged replacement and per-card locking. Verified cases include save and fresh-process reload, blocked replacement, and Windows alias locking.
- A disposable upgrade and incomplete-package rejection preserved the import and profile. Rollback reopened the profile on v0.9.6-beta, which also loaded a new save made by the candidate.
- Standalone first setup and optional RecompLauncher Easy Setup passed on Windows 10. Actual client Play reached the title screen on NVIDIA hardware Vulkan. Separate clean Windows tests covered offline graphical Play with software Vulkan.

Later campaign areas, the ending, Windows 11 qualification, physical power-loss recovery and interruption across a logical multi-write save remain outside this coverage.

## Downloads

- `Magic-The-Gathering-Recomp-v0.9.7-beta-Windows-x64.zip`
- `Magic-The-Gathering-Recomp-v0.9.7-beta-Corresponding-Source.zip` for the matching source and rebuild instructions
- `SHA256SUMS.txt` to verify both ZIPs

The release requires your own disc data. The English translation patch is supplied separately by its creator.
