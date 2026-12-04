# Magic: The Gathering Dreamcast Recompilation

A native Windows source Alpha for the English-patched Dreamcast game. The project uses Dreamcomp's launcher and Vulkan renderer. You build the Windows executable locally from your own English-patched v1.2 GDI.

[Download the source Alpha](https://github.com/matrixblad77/mtg-dreamcast-recomp-alpha/releases/tag/v0.1.0-alpha.1) · [Windows install and build guide](docs/ALPHA.md) · [Report a bug](https://github.com/matrixblad77/mtg-dreamcast-recomp-alpha/issues/new/choose)

## Can I download an EXE?

The current download is source-only. The executable contains translated code generated from the supplied disc, so the release provides the original port source and instructions to generate it locally. After building, use the launch command in the guide, or run `build\game\magic-the-gathering-recomp.exe` to open the launcher. Select the English v1.2 `.gdi` descriptor and keep its track files beside it. The game reads that image during play.

## Guided Windows setup

[Download the Windows setup ZIP](https://github.com/matrixblad77/mtg-dreamcast-recomp-alpha/releases/download/v0.1.0-alpha.1/mtg-windows-setup-preview-2.zip). See the [Windows setup wizard preview](docs/WINDOWS-SETUP.md) for a graphical way to choose the GDI and start the build.

[Download the current source ZIP](https://github.com/matrixblad77/mtg-dreamcast-recomp-alpha/archive/refs/heads/main.zip) for the setup script. After installing the tools in the guide, pass the script your English v1.2 GDI in the x64 Visual Studio developer PowerShell. It builds the executable and opens the launcher. The tagged Alpha ZIP also supports the manual build steps.

## Verified progress

**Reported loading regressions: 3/3 passed (100%).** This percentage covers the three reproducible loading paths below. It does not estimate overall project completion.

| Exact Alpha check | Result |
|---|---|
| Deck Building | Loaded a town save, opened the 40-card deck and reached Edit. |
| Training | Passed Now Loading, completed the coin toss and opened a card-text view. |
| No-input demo | Started automatically and played a land. |
| New save and reload | Chose a starting deck, wrote the VMU and reopened the saved town in a fresh process. |
| Intro and starter labels | Verified the Digiplanet logo and all five starter-deck color names. |

Test system: Windows 10 Pro 64-bit build 19045, Intel Core i5-7600K, GeForce RTX 2080 Super, 32 GB RAM. Gameplay checks used the English-patched GDI and isolated VMU copies. A full campaign and other systems still need testing.

## Settings and planned work

The included Dreamcomp launcher and in-game overlay provide graphics, sound and control settings. The current port uses original 4:3 framing. Window mode and internal rendering scale are separate settings. Tested coverage is listed above, and the guide describes the current system requirements.

Project milestones include a separately verified Japanese profile, complete native overlays, one-time local game-data import, broader controller and graphics checks, additional translation review, and deck and mod tools. Widescreen expansion, additional upscalers, achievements and optional integrations require dedicated verification.

## Credits and dependencies

**This project would not have been possible in its current English-accessible form without the original English translation by AstralLee (AstraleAmalthea).** The translator's patch has its own download and instructions. [English translation project](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

- Dreamcomp supplies the runtime, launcher and translator. The setup guide pins the tested revision. [Dreamcomp](https://github.com/danielgomesvieira2000/dreamcomp)
- SDL3 supplies windowing, audio and input. RmlUi renders the launcher and overlay. [SDL](https://github.com/libsdl-org/SDL) · [RmlUi](https://github.com/mikke89/RmlUi)
- Dreamcomp uses libchdr for CHD support. This Alpha's published test path uses GDI. [libchdr](https://github.com/rtissera/libchdr)
- Flycast provided a Dreamcast reference for a few visual comparisons. [Flycast](https://github.com/flyinghead/flycast)

The port is released under GPL-2.0. See [LICENSE](LICENSE) and the [Dreamcomp third-party notices](https://github.com/danielgomesvieira2000/dreamcomp/blob/2f7b7c333e1600ba70c506b86ae1789edf8d5447/THIRD_PARTY_NOTICES.md).
