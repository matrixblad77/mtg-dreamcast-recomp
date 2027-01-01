# Optional textures in Windows Player Setup

WindowsPortablePlayer.cs is the existing v0.9.15 PlayerSetup form with an HD textures button. Compile it together with HDPanel.cs as the x64 Windows GUI MTG-Player.exe. The installed application invokes BuilderHD.py with its bundled Python. There is no separate installer. Use the portable installation's prepared recompdata profile when present, otherwise the standalone local profile.

## Windows release build

Use the matching extracted Corresponding Source ZIP as the source directory. The checkout's tools directory contains packaging code and release overlays. The source archive contains the framework tree, build inventories, shader headers and recipe used by the build. Follow its CORRESPONDING-SOURCE.md instructions with the pinned public game-free v0.9.15-beta Windows SDK ZIP, SDL3 and Vulkan headers, and an unused output path.

Rebuild.py verifies the source inventory and SDK before compiling. The version in the source tree's port/src/mtg_port_version.cpp supplies the native version, Builder product version and Windows ZIP name. The package requires MTG-Player.exe, recomplauncher.json and MTG-Open-Builder.cmd at the ZIP root. Keep beta.py for historical staging only.

## Historical private package flow

Use a new, empty staging directory at the same depth as the local catalog test under .regress. Run package.py there with the verified baseline catalog and manifests in the sibling catalog-hd folder. It verifies source file membership, lengths, runtime index and digests. Store the existing PNGs, pack.index and read-ahead.txt at their normal paths. Include manifest.json (relative filename to byte size and SHA-256) and pack.json (ID, profile, version, compatibility and mapping count). Never publish these outputs without clearance.

The archive is ZIP64-capable with stored entries. Numbered parts are byte ranges up to 1,800 MiB each. Select the full ZIP or .001 with all parts beside it. The Builder verifies individual and combined digests, extracts only allowlisted paths and retains the parts. The runtime reads extracted indexes and images without modification.

For the review build, compile the form into the staging folder and run beta.py with the private catalog test's meta.json copied into staging. It wraps the previously qualified game-free runtime, adds the Builder scripts, import fingerprints, pinned manifests and archive metadata and verifies the ZIP. Only distribute a reviewed application and corresponding source. Never ship the extracted test installation.

## Trust and recovery

The review supports the tested English import's six track hashes and compatible native recipes. Import verification is local, with no encryption or DRM. To support more revisions, qualify their track sets first. The GitHub release check looks for the pinned variant in the first 100 published releases of the project. A new pack version requires an updated trusted Builder catalog. The repository currently offers no public packs. Only matching bytes install, even on resume. Stop requests are cooperative between phases, files and download chunks. Final installation finishes its transaction.

Working files stay live through staging. Same-volume swaps preserve prior folders and recover an interrupted rename on the next check. Backups consume space. Use one installation at a time with the game closed.

Design references: [JFG format](https://github.com/VibinToast/JetForceGemini-Recompiled/blob/main/docs/TEXTURE_PACKS.md), [release installer](https://github.com/VibinToast/JetForceGemini-Recompiled/blob/main/src/jfg/jfg_pack_install.cpp), [runtime](https://github.com/VibinToast/JetForceGemini-Recompiled/blob/main/src/jfg/jfg_texture_packs.cpp) and [pack repository](https://github.com/VibinToast/JetForceGemini-HD_TexturePack). MTG retains its own hashed PNG index and does not consume RTZ.

## Windows v0.9.19-beta

The release's Corresponding Source ZIP includes the complete build tree and rebuild instructions. The files in `windows-port/` mirror its handwritten `port/src/` headers and C++ sources. The root CMake project targets a different framework revision.

For comparison with v0.9.18-beta, `deck-input.patch` records the changes relative to the previous source archive's `dreamcomp/` directory. These changes are already applied in the v0.9.19-beta archive.

## Tutorial Videos in v0.9.20-beta

Run this checkout's Rebuild.py with the verified v0.9.20-beta Corresponding Source and the SDK and include paths above. Keep tutorial_videos.h, tutorial-videos.json and TutorialVideos/TUTOR/A1.SFD through A5.SFD beside the script. The script applies the menu and runtime changes to build copies, verifies the five hashes and adds the files to the Windows inventory beside mtg.toml. Use an empty output location. Finish ZIP verification before starting a local import or link. Both launch modes resolve the same installation config. Keep masters and original movies outside the package.
