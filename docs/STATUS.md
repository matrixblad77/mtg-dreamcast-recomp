# Development status

## Deferred NVIDIA display-driver recovery report

During private owner testing on the NVIDIA system, two intermittent game closures coincided with Windows display-driver recovery. One retained incident also recorded Vulkan `VK_ERROR_DEVICE_LOST` at `vkWaitForFences`. Later launches and transitions sometimes succeeded. The trigger has not been established; fullscreen, 16:9, texture profile, mouse input and the affected screen have not been proven to be causes.

The owner later noted that an Xbox controller was connected but unused during testing and believes it may automatically power off after roughly 15 minutes. This is an unconfirmed hypothesis only: it was not verified that the controller powered off at either incident timestamp, and no evidence currently links controller power-down to Vulkan device loss. Record controller connection/activity state in a future controlled reproduction, comparing active, idle and disconnected states with the same graphics baseline.

No speculative Vulkan synchronization change was made. Preserve the existing support/Windows event evidence and revisit this in a focused graphics/driver compatibility task. This is not a claim that the issue is fixed or that every NVIDIA configuration is affected.

## RecompLauncher catalog listing

Magic: The Gathering is now listed in the [public RecompLauncher catalog](https://recomplauncher.com/game/mtg-dreamcast-recomp). Catalog availability is separate from per-version client qualification; the Windows 11 AMD test notes below continue to track the outstanding v0.9.15-beta client-launch check.


## Windows 11 AMD testing

- **v0.9.15-beta diagnostic package.** The owner played Training and reported clear audio and stable gameplay. The isolated-profile support report recorded a normal exit after 9,328 guest frames, with zero reported audio drops or underruns. The diagnostic called the same preparation and Play scripts as Easy Setup. A launch through the RecompLauncher client remains pending.
- **v0.9.14-beta diagnostic package.** Fresh-profile Title and Menu and Demo Play checks passed with clear audio and normal exits. Earlier existing-profile runs recorded graphics device loss and audible crackling. The passing runs do not identify the cause or qualify all AMD configurations.

## v0.9.13-beta stability and support logs

Windows 10 checks covered dated play and failure logs, forced termination, simulated fatal Vulkan errors and a 300-frame clean startup and exit with a disposable VMU unchanged. The Windows 11 freeze report remains open. [Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.13-beta)

## v0.9.12-beta card menus and settings reset

Windows 10 hands-on testing passed Info selection, free cursor movement and scrolling in the opening hand, Hand and Field. The earlier hands-on checks also passed map movement, return to Magic Heart and the reset confirmation. Scripted checks exercised the card-detail routes with an unchanged disposable VMU and covered cancel, confirm and write failure for the settings reset.

[Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.12-beta)

## v0.9.11-beta mouse follow-up

Windows 10 scripted checks reached the world map after leaving Magic Heart, the opening hand's Info-only menu, the Hand Command menu and the Field Command menu. Live navigation checks covered native pointer positioning, direct hit targets and wheel routing. SDL virtual gamepad checks covered held D-pad and stick input, release, and idle drift. Broader map and campaign layouts remain open.

[Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.11-beta)

## v0.9.10-beta mouse and controller defaults

New Windows profiles use the animated cursor and town pointing by default. Windows 10 hands-on testing confirmed the expected settings and D-pad priority while moving the mouse. Releasing the controller returned control to the mouse. The demo switch is now labeled Play title-screen demo.

[Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.10-beta)

## v0.9.9-beta mouse follow-up

Windows 10 hands-on checks covered mouse-only save loading, Training transitions and return to town after resigning, free cursor movement and arrow selection in the opening hand, and Deck Building. Attract Demo stayed off with the setting Off. With it On, the demo started unattended, the original cursor followed the mouse, and left-click exited. The Windows arrow remained hidden during the reported gameplay transitions. The game's cursor can disappear during animations.

[Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.9-beta)

## v0.9.8-beta mouse navigation

The settings tabs wrap in narrow windows. In Deck Building → Edit, the wheel moves through card rows and the default left click opens the targeted card. Town and deck carousel pointing remain independently configurable. Hands-on Windows 10 checks covered blue-cursor startup and save loading, Magic Heart, the Training invitation and hand, Deck Building, and restoring focus in Windowed and Fullscreen. The Windows arrow remains available as a fallback on some screens and can flash briefly during transitions.

[Windows installation and controls](INSTALL-WINDOWS.md#mouse-options) · [Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.8-beta)

## v0.9.7-beta Windows qualification

Windows 10 x64 qualification is complete for this beta's supported setup and Play paths. Standalone first import, build, and launch passed. RecompLauncher Easy Setup passed and actual Play rendered the title screen on NVIDIA hardware Vulkan. Separate clean Windows 10 offline launches passed through both paths with software Vulkan. The Windows ZIP excludes the two Microsoft runtime DLLs. Install the [Microsoft Visual C++ v14 x64 Redistributable](https://aka.ms/vc14/vc_redist.x64.exe) separately if it is not already installed.

- **VMU and profiles.** Save and fresh-process reload passed. A forced replacement failure preserved the prior card and cleaned up staged data. The Windows lock rejected simultaneous access through normal, trailing-period, trailing-space and 8.3 paths in the tested cases. A disposable upgrade, rejection of an incomplete package, rollback and reopening on v0.9.6-beta passed. A new save from the candidate also loaded in v0.9.6-beta. [Write safeguards and tests](VMU-INTEGRITY.md)
- **Controls.** Mouse-wheel selection and confirmation work in the About Magic exit prompt.
- **Remaining coverage.** Windows 11 qualification of this build is pending. Ordinary Vice victory rewards, post-win reload and unlock verification, later campaign areas and the ending remain open. Multi-write logical-save interruption and physical power loss were outside the VMU qualification.

[Windows installation](INSTALL-WINDOWS.md) · [Release notes](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.7-beta)

## VMU integrity

Windows 10 disposable VMU checks and packaged save and reload passed. POSIX remains unverified. Release checklist counts are unchanged. [Write safeguards and tests](VMU-INTEGRITY.md)

![Windows Beta progress dashboard](assets/progress.svg)

<a id="hd-texture-enhancement"></a>

## HD Texture Enhancement — In Progress

**December 25, 2026.** Two external **partial** profiles, **1080p / 4× Sharp** and **4K / 8× Sharp**, each contain **302 verified PNG replacements** for the same **302 unique runtime hashes**. They are maintained separately from the recomp repository and public releases. The profiles combine non-AI scaling with locally AI-enhanced artwork across card, gameplay, environment, and UI textures. Sixty-nine AI-enhanced standalone card illustrations are integrated, alongside three non-AI full card faces and three additional non-AI UI textures. Hammer of Bogardan uses its approved 4× result in both profiles because the 8× return showed more speckling.

**Earlier 227-texture milestone.** Five complete card faces and one duel mat passed targeted in-game checks in both profiles before integration. Integer non-AI scaling preserved the printed titles, rules text, symbols, borders, and original alpha.

### Eight AI-enhanced card illustrations

The 4× and 8× artwork was enhanced locally with chaiNNer using independent returns from the originals. The 16 staged copies preserved the AI-generated RGB pixel for pixel and restored the original alpha by exact integer replication. The validated copies were integrated byte for byte.

| Card illustration | Runtime hash | 4× | 8× |
| --- | --- | --- | --- |
| Ardent Militia | `6920d1c640f0dec2` | Loaded | Loaded |
| Armored Pegasus | `73ab636f5c3cc286` | Loaded | Loaded |
| Castle | `ab7e5ced38b6dcbf` | Loaded | Loaded |
| D’Avenant Archer | `b1c4ef94b7c69ea0` | Loaded | Loaded |
| Divine Transformation | `a0b0f64a15cd9761` | Loaded | Loaded |
| Healing Salve | `a5428c04c4590b6b` | Loaded | Loaded |
| Hero’s Resolve | `18f0c1b5994a6be2` | Loaded | Loaded |
| Icatian Town | `9a1de2f7953a0853` | Loaded | Loaded |

**Targeted smoke test passed in both profiles.** The 4× game closed fully before the 8× run. All eight hashes were encountered in each run, with zero renderer replacement-load failures, guest traps, or VMU block writes. Both production packs, their manifests, and the disposable VMUs retained their checksums. All game instances closed.

No artwork corruption, halos, or alpha clipping were observed in the visible portions of the Card Collection. Its bottom row was partly outside the viewport, which limited full visual inspection of every thumbnail. Runtime captures and renderer logs establish that all eight textures loaded in both profiles.

### Batch 2: thirteen AI-enhanced card illustrations

Thirteen additional standalone card illustrations were independently enhanced from their original 128×128 sources using the 4× GameAI 2.0 and 8× SwinIR-M workflows. All 26 returns were validated, with original alpha restored by exact nearest-neighbor replication and AI-generated RGB preserved pixel for pixel. The corrected images were integrated byte for byte into both profiles.

| Card illustration | Runtime hash | 4× | 8× |
| --- | --- | --- | --- |
| Regal Unicorn | `c1110e1fe2e1c2a6` | Loaded | Loaded |
| Sunweb | `7d4302535b4243ed` | Loaded | Loaded |
| Goblin Digging Team | `2fcec2ccc5a38878` | Loaded | Loaded |
| Tundra Wolves | `9f22f0f8b22efb1d` | Loaded | Loaded |
| Mesa Falcon | `41423093f2e3ee7b` | Loaded | Loaded |
| Standing Troops | `a6c274545cea1f2e` | Loaded | Loaded |
| Resistance Fighter | `01b3485f1e94f912` | Loaded | Loaded |
| Samite Healer | `f50bb0475c9f7050` | Loaded | Loaded |
| Venerable Monk | `3c99a1b8a1f6788e` | Loaded | Loaded |
| Warrior’s Honor | `b1e5e926ff3fa90e` | Loaded | Loaded |
| Serenity | `32304566b061549d` | Loaded | Loaded |
| Tariff | `3b5fd59f3eae19e0` | Loaded | Loaded |
| Mountain, sunset illustration | `a62c63c06951348c` | Loaded | Loaded |

**Targeted smoke tests passed in both profiles.** Eleven illustrations loaded in the Deck Editor test. Goblin Digging Team and the sunset Mountain were subsequently confirmed on the battlefield in Training at both scales. The 4× game closed fully before each 8× test. Both profiles logged zero replacement-load failures, guest traps, or VMU block writes.

No artwork corruption, halos, or alpha clipping were observed. Some Deck Editor thumbnails were partly or fully outside the viewport, limiting visual inspection at that screen size; the two remaining illustrations were visibly confirmed on the Training battlefield. Both production packs, their manifests, and the disposable VMUs retained their checksums.

### Three additional non-AI full card faces

Three complete 256×512 card faces were matched exactly to their runtime captures and scaled using exact integer RGBA replication, without AI processing. The resulting 4× files are 1024×2048 and the 8× files are 2048×4096. All six staged images passed validation and temporary-overlay smoke tests in both profiles before integration.

| Full card face | Runtime hash | 4× | 8× |
| --- | --- | --- | --- |
| Divine Transformation | `f9d030459e5a978c` | Loaded | Loaded |
| Hero’s Resolve | `cefaf6a56b38b88b` | Loaded | Loaded |
| Icatian Town | `9b04606c44c8be44` | Loaded | Loaded |

Printed titles, rules text, mana symbols, and borders rendered intact. No transparency halos, clipping, or artwork corruption were observed. Both runs logged zero replacement-load failures, guest traps, or VMU block writes. All six installed production files matched their tested staged copies byte for byte, and all 496 pre-existing production PNGs retained their SHA-256 checksums.

### Three additional non-AI UI textures

Three additional exact archive-to-runtime matches were added using non-AI scaling and passed targeted smoke tests in both profiles.

| Texture | Runtime hash | Archive source | 4× | 8× |
| --- | --- | --- | --- | --- |
| Red card frame and panels | `2d0174f738b578e1` | `CARD_JP\CARDPVR.PAC` entry 373 | Loaded in Training | Loaded in Training |
| Mountain mana-symbol panel | `6fccb788332c7867` | `CARD_JP\CARDPVR.PAC` entry 391 | Loaded in Training | Loaded in Training |
| Enchantment type label | `8f3f444ebb2808d3` | `CARD_JP\CARDPVR.PAC` entry 385 | Loaded in Card Collection | Loaded in Card Collection |

The six installed PNGs matched their validated staged copies byte for byte, including exact RGBA. All 502 previously installed production PNGs retained their SHA-256 checksums. No visible transparency, border, seam, or symbol issues were observed. The 4× game closed before 8× testing. Both runs logged zero replacement-load failures, guest traps, or VMU block writes.

### Batch 4: Hammer of Bogardan — approved 4× fallback

The standalone artwork matched `CARD_JP\CARDPVR.PAC` entry 187 exactly (runtime hash `83d6b3c01fa299e1`), at native 128×128 with binary transparency. Independent chaiNNer runs produced 512×512 (4× GameAI 2.0) and 1024×1024 (8× SwinIR-M) returns. Both returns required alpha restoration. The original mask was expanded by exact nearest-neighbor replication; each staged result had zero remaining alpha differences and zero RGB differences from its AI return.

Temporary-overlay smoke tests confirmed the artwork loaded in both game profiles. The 4× artwork looked cleaner; the 8× version showed more speckling along dark outlines. The approved 512×512 4× PNG was therefore installed in **both** profiles, and the 8× manifest records this per-texture fallback.

**Final installed-pack smoke test passed.** The production 4× pack loaded the Hammer runtime hash, then the game was fully closed before testing the production 8× pack. The 8× pack's 4× fallback matched the 4× artwork pixel-for-pixel across the compared spell-stack region. Neither preview showed visible halos, clipping, or stray edge pixels. Both runs logged zero replacement-load failures, guest traps, and VMU block writes. The disposable VMU and production files retained their checksums; all game instances were closed.

Both profiles now contain **255 PNGs for 255 verified runtime hashes**. All **508 pre-existing production PNGs** retained their SHA-256 checksums. Both tests logged zero replacement-load failures and zero VMU block writes. The source, chaiNNer returns, and staging copies remain preserved.

### Batch 5: eight AI-enhanced standalone illustrations — complete

Eight original 128×128 RGBA illustrations were matched exactly to saved runtime captures and independently upscaled from their original archive PNGs using the 4× GameAI 2.0 and 8× SwinIR-M workflows. All 16 AI returns required alpha restoration. The original binary alpha masks were expanded by exact nearest-neighbor replication; staged files passed with zero alpha differences and zero RGB changes from the AI returns.

| Card illustration | Archive source | Runtime hash | 4× | 8× |
| --- | --- | --- | --- | --- |
| Crusade | `CARD_JP\\CARDPVR.PAC` entry 12 | `8e72db45a3519f8c` | Passed | Passed |
| Balduvian Horde | `CARD_JP\\CARDPVR.PAC` entry 166 | `c2ce36bfd63e229e` | Passed | Passed |
| Shock | `CARD_JP\\CARDPVR.PAC` entry 205 | `becd815754b585b9` | Passed | Passed |
| Stone Rain | `CARD_JP\\CARDPVR.PAC` entry 208 | `880a0a62e6796277` | Passed | Passed |
| Birds of Paradise | `CARD_JP\\CARDPVR.PAC` entry 216 | `b2cf1aa63434bb32` | Passed | Passed |
| City of Brass | `CARD_JP\\CARDPVR.PAC` entry 320 | `0669fd2eddcba2b2` | Passed | Passed |
| Karplusan Forest | `CARD_JP\\CARDPVR.PAC` entry 325 | `708907f37859940d` | Passed | Passed |
| Tornellan Protector | `CARD_JP\\CARDPVR.PAC` entry 335 | `5bb116a7ad2f4f9b` | Passed | Passed |

The final card-face inspection corrected the provisional **Bad Moon** label for runtime hash `5bb116a7ad2f4f9b` to **Tornellan Protector**; the original source identity, hash, and capture mapping were preserved and the tracking record corrected.

**Batch 5 passed in both installed profiles.** Six illustrations passed both scale tests in the initial batch smoke tests. Tornellan Protector then passed its missing 4× test, and Crusade passed its missing 8× test. Previously passing evidence for the opposite scales was retained; no duplicate smoke tests were needed. All 16 installed Batch 5 PNGs match their approved staging copies byte for byte. All **522 pre-existing production PNGs** retained their SHA-256 checksums. Both production manifests, the source-to-runtime mapping, and AI tracking were updated. The final profiles each contain **263 PNGs for 263 unique runtime hashes**. The disposable VMU checksum remained unchanged; tests logged zero VMU block writes, replacement-load failures, or guest traps.

### Batch 6 — 20 AI-enhanced standalone illustrations, complete

Animate Wall, Archangel, Armageddon, Celestial Dawn, Circle of Protection: Black, Circle of Protection: Blue, Daraja Griffin, Disenchant, Ekundu Griffin, Enlightened Tutor, Ethereal Champion, Exile, Heavy Ballista, Kismet, Kjeldoran Royal Guard, Light of Day, Longbow Archer, Pacifism, Pearl Dragon, and Reprisal are installed in both profiles.

All 20 original illustrations matched their runtime captures exactly after native color expansion. Both AI scales were generated independently from the originals. All 40 staged copies retained the AI-generated RGB pixel for pixel and matched the original alpha expanded by exact nearest-neighbor replication.

The initial Card Collection smoke tests verified 15 illustrations in 4× and all 20 in 8×. A single follow-up 4× run verified Light of Day, Longbow Archer, Pacifism, Pearl Dragon, and Reprisal. The passing 8× evidence was reused. All 40 installed Batch 6 PNGs match staging byte for byte. The pre-existing PNGs retained their SHA-256 checksums. The tests logged zero replacement-load failures, guest traps, or VMU block writes, and the disposable VMU checksum was unchanged.

### Batch 7 — 19 AI-enhanced standalone illustrations, complete

Abduction, Air Elemental, Ancestral Memories, Boomerang, Browse, Chill, Counterspell, Daring Apprentice, Desertion, Diminishing Returns, Flash, Forget, Harmattan Efreet, Inspiration, Juxtapose, Lord of Atlantis, Mystical Tutor, Phantom Warrior, and Prodigal Sorcerer are installed in both profiles.

All 19 original archive illustrations matched their runtime captures exactly after native 5-bit color expansion, with zero alpha or visible RGB differences. Both AI scales were generated independently from the originals. All 38 returns passed validation; staged copies restored original alpha exactly and preserved every AI-generated RGB pixel.

One consolidated Card Collection smoke test per profile captured all 19 target hashes. No artwork or transparency issues were observed in the Card Collection grid. All 38 installed Batch 7 PNGs match their staged copies byte for byte. All **566 pre-existing production PNGs** retained their SHA-256 checksums. Both production manifests, the source-to-runtime mapping, and AI tracking were updated. Both tests logged zero texture-load failures, guest traps, or VMU block writes; the disposable VMU and save checksums remained unchanged.

- **Matching and review.** The work identifies original Dreamcast archive textures, matches them to runtime uploads, and checks transparency, texture coordinates (UVs), and seam behavior before preparing higher-resolution alternatives. Dark timber and the stone-block wall remain held for seam investigation.
- **Next discovery.** Prioritize card artwork, creatures, spell effects, and other duel visuals. Decorative scenery and ordinary menu backgrounds are lower priority. The earlier 530-hash inventory is a discovery baseline. Later captures found additional hashes, and game-wide texture coverage is still unmeasured.

## Profile and save verification

| Check | Windows 10 result |
|---|---|
| Profile migration | **PASS.** Alpha 4 reused an Alpha 3 disposable profile and preserved the import, VMU, settings and bindings. The same save reopened into playable Training. |
| VMU save and reload | **PASS.** A fresh v0.9.7-beta process reloaded a committed save. Earlier campaign checkpoints are recorded in the [roadmap](ROADMAP.md#recorded-tests). |
| Backup and restore | **PASS.** A disposable backup was checked against its file and directory inventory and SHA-256 manifest, restored into a separate folder, and loaded in the cached v0.9.6-beta player. A corrupt backup was rejected before the target changed. [Player backup and restore steps](INSTALL-WINDOWS.md#back-up-and-restore-saves) |
| Upgrade and rollback safeguards | **PASS.** v0.9.7-beta passed the disposable upgrade, incomplete-package rejection and rollback to v0.9.6-beta. |
| Interrupted-update recovery | **PASS (v0.9.7-beta, Windows 10).** RecompLauncher Setup was stopped during compilation on a disposable v0.9.6-beta profile. The previous readiness marker and existing profile files were preserved. Rerunning Setup against the same profile built and published the new player. The rebuilt player displayed **Load successful** for the existing VMU. It read 21 VMU blocks, wrote none, and left the VMU checksum unchanged. No match was played. |

## How progress is counted

Each percentage is the number of verified passing items divided by the number of required items in that checklist, rounded to the nearest whole percent. There is no aggregate completion score. Areas without a defined checklist or comparable coverage are marked **Not yet measured**. The [status data](progress.json) holds the checklist IDs and passing items.

| Checklist | Verified |
|---|---|
| Profile and save baseline | **4/4 (100%)** on Windows 10. Profile migration, VMU save and reload, verified backup restore, and interrupted-update recovery passed. |
| Core Alpha smoke | **3/3 (100%)**. Title menu, new VMU save, and fresh-process reload. |
| Historical loading freeze | **3/3 (100%)**. Deck Building reached Edit, Training passed the coin toss and opened Card Text, and the no-input demo played a land. |
| Native external modules | Possible future translation of the seven external `.BIN` modules currently handled by the interpreter fallback. It would require substantial additional AI-assisted engineering and verification; feasibility is unknown and it may not be undertaken. No commitment or release requirement. |
| Optional RecompLauncher | **3/3 (100%)**. First import, Play and a disc-free update passed on Windows 10. v0.4.0-beta ships optional Easy Setup alongside standalone Setup. |

The freeze percentage applies to the three historical routes on the English v1.2 source Alpha. Save reload is tracked separately. Campaign completion, per-card behavior and broad hardware compatibility are still open.

The beta uses the original tutorial videos from the English v1.2 patch. [Tutorial video research](TUTORIAL-VIDEO-ENHANCEMENT.md)

## Historical verification and open work

| Status | Milestone |
|---|---|
| Verified on one Windows PC | Source Alpha boots, title menu responds, a new VMU persists across launches, and the three historical freezes pass regression checks. |
| Verified on one Windows PC | Windows setup preview 2 built the Alpha from a fresh folder using the wizard’s build script. The project owner separately completed an entire Training match without issues. |
| In progress | The experimental imported-data build booted, played the automatic demo, created and reloaded a new save and reached interactive Training with the originals unavailable. A fresh Windows rebuild from the verified package also passed. |
| Verified in development | The combined Windows setup passed a blank-folder test. It created the local copy, built the game, and reopened it with the originals unavailable. The GDI fallback passed separately. |
| Verified in a clean Windows Sandbox | Fresh tools and dependencies, six-track import and clean build, opening the imported package and a 300-frame startup with the disc files locked, and the GDI fallback. The runtime checks resumed after the build in the same guest. |
| Verified in one uninterrupted Windows Sandbox run | A fresh guest installed the tools, imported six tracks and built the game. It booted from the imported copy and opened Dreamcomp while the source files were locked. GDI fallback passed after releasing the locks. |
| Verified on one Windows PC | The imported-data build completed a full Training duel at normal speed with Windows audio active and the original files locked. It showed the post-duel rewards with zero guest traps. Audio recorded zero underruns and ten dropped blocks. |
| Verified on one Windows PC | An audio-traced replay completed the same Training match at normal speed with the disc files locked. It recorded zero drops and zero underruns. Timing for the earlier drops remains unknown. |
| Verified on one Windows PC | The imported-data build completed the Yeluk campaign duel against Harkoon through the rewards screen. The run was accelerated and muted. |
| Verified on one Windows PC | The first subtitled tutorial played at normal speed and returned to its menu with zero audio drops or underruns. Both checks ran with the original disc files locked. |
| Verified in a fresh Windows Sandbox | A local prebuilt ZIP opened Dreamcomp and booted from imported data without compilers, with the GDI and all six tracks locked. The Sandbox could not open the Vulkan game window. |
| Verified on one Windows PC | The same portable ZIP opened a game window from imported data with the GDI and six tracks locked. Startup reached 1,024 frames with clean audio at 15% volume. |
| Verified on a second Windows PC | On an earlier development package, first import and game-window startup passed on a separate compiler-free Windows 11 PC with the GDI and all six tracks locked after import. Dreamcomp Start Game reached 1,024 guest frames and read 892 sectors, with zero guest traps, VMU writes, audio drops or underruns. This qualifies import and startup. Full campaign, every game mode and broader hardware compatibility remain open. |
| Verified on one Windows PC | The local portable development ZIP created its first verified import and opened the game window with the GDI and six tracks locked. Its repeat import left the existing copy in place. |
| Verified on one Windows PC | Replacing the player-only ZIP with the import-capable ZIP kept the verified import, reloaded the same disposable save and preserved settings with the GDI and tracks locked. Both ZIPs used the same executable. |
| Upcoming | Check a separate Windows PC and future updates that change the executable. Broader campaign and tutorial coverage remains open. |
| Possible future work | Native translation of seven external `.BIN` modules may be investigated only if it proves practical; it would require substantial additional AI-assisted engineering and verification. It may not be feasible to undertake. The interpreter fallback remains supported. |
| Released | Redistribution and packaging checks were completed for the published [v0.9.7-beta Windows x64 ZIP](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.7-beta) and its corresponding source package. |
| Verified on one Windows PC | With imported data and the disc files locked, original 4:3 kept town menus and the Plains Card Text panel readable. Forcing 16:9 stretched the picture. The supported fullscreen fallback keeps the original proportions with side bars. |
| Verified in development | Mouse confirm, back and scroll worked in the town menu and the Plains card detail screen. Keyboard input and a virtual controller also opened Training. The Controls menu can turn mouse navigation off. |
| Verified in development | Mouse opened Deck Building and selected Edit. Mouse, keyboard and a virtual controller each opened card details and returned to the card menu. Imported data was used with the seven disc files locked and a disposable save. |
| Planned | Implement and validate true 16:9 camera framing and menu layout. Verify remapping, upscaling, fast-forward and save states individually. |
| Verified in development | A player-controlled Training duel showed **YOU WIN!** at 7–0 from imported data with all seven disc files locked. |
| Verified on Windows 10 | Optional RecompLauncher Easy Setup passed first import and Play. A launcher update rebuilt from the retained import with the disc files unavailable and preserved the save and settings. |
| Planned | Verify the game’s result signal and reward save for built-in trophies and optional RecompAchievements. See the [24-trophy draft](TROPHY-IDEAS.md). |
| Later | Human-reviewed translation polish, an existing-card deck format, and additional mod tools after the game formats are understood. |

See the [changelog](../CHANGELOG.md) for completed work and the [Windows setup guide](INSTALL-WINDOWS.md) for the current Beta.

## Roadmap

See the [Now, Next and Later plan](ROADMAP.md) for setup, controls, both trophy tracks, widescreen and modding.

The Beta includes **16:9 Expanded** for supported battlefields and a separate **Stretch** picture fit option. Original 4:3 remains the default.

## Graphical first import

[Windows Player Preview Alpha 2](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.1.0-alpha.2) ships the graphical setup and bundled build tools. Clean offline setup passed import, build and reopen with the original files locked. A regular Windows 10 desktop reached the title. The corrected source rebuilt and passed 300 headless startup frames. The earlier Windows 11 startup result applies to a development package. Independent Windows 11 hardware Vulkan qualification for Alpha 2 remains open. The previous source-build setup remains available.

### Release versions

The current public download is [v0.9.15-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.15-beta). Earlier Beta and Alpha downloads remain available. The Trophies tab shows Practice Pays Off and places the popup and sound switches above the trophy list.

## Local English patch check

The exact review wizard accepted the official local patch with matching size and SHA-256. No download was needed. Universal Dreamcast Patcher 2.1.9 applied the official local English v1.2 patch to a Japanese v1.011 GDI and wrote a separate GDI and six tracks. The review setup's importer verified the English boot file, imported and checked all six tracks offline, and created a new local game package. The original Japanese files matched their recorded checksums. The patcher step used its graphical interface. The new route remains in review for a future release.

## Freshly patched import play check

A Windows 10 development check built and played from a freshly patched English import using the bundled tools. With the staged GDI and all six tracks unreadable, the automatic demo reached its main phase, a fresh launcher process booted from the cached build, and a separate scripted Training check played a Plains using a disposable save. The demo and fresh launch ran with audio and recorded zero drops, underruns or guest traps. Training was accelerated and muted. The released Alpha 2 archive remains unchanged, and this result does not extend to Windows 11.

## Alpha 2 update preservation

On Windows 10 with an RTX 2080 Super, the exact v0.1.0-alpha.2 and v0.2.0-alpha.1 review ZIPs were extracted into separate folders. They reused the same disposable imported package and cached executable while the staged GDI and six tracks denied reads. Both runs loaded the same save into town at the stored 2× resolution. The package, six-track inventory, save, settings and cached build matched their original SHA-256 checksums. Both prereleases are available.

## Official English patch download

The downloader from the exact v0.2.0-alpha.1 review ZIP fetched the official English v1.2 patch from the translator’s GitHub release. It verified the 245,400,933-byte file against the expected SHA-256, left no partial file, and refused to overwrite it on retry. This check ran the wizard’s download code directly. The graphical confirmation and folder selection were outside this live test. The tested archive is now available as v0.2.0-alpha.1.

[Windows Player Preview v0.2.0-alpha.1](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.1) is published. The release uses the reviewed ZIP. Windows 11 hardware qualification remains open.

## Build progress on a fresh profile

On Windows 10, a fresh profile imported a complete English v1.2 test GDI, then the new setup’s Build game button ran the bundled compiler. The animated bar showed all three steps and remained responsive during 262 seconds of compilation. Setup cleared the bar at completion and opened Dreamcomp from the imported package. The v0.2.0-alpha.2 review ZIP contains the tested wizard. [v0.2.0-alpha.2 is available as a prerelease](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.2). v0.2.0-alpha.1 remains available.

See the [Beta qualification and coverage](ROADMAP.md#beta-qualification-and-coverage).

## Controls and fast-forward

The Windows development build saves keyboard and controller mappings through Dreamcomp Controls. Its adjustable hold-to-fast-forward shortcut defaults to F8 or R3 when free. A disposable-save check exercised virtual R3 at 3x and a remapped keyboard key at 4x, then returned to normal speed on release. The controller route reached Training dialogue. Both runs recorded zero guest traps, audio drops, audio underruns or VMU writes. The released Alpha is unchanged. Physical controller testing remains open. [Controls and editable bindings](INSTALL-WINDOWS.md#controls-and-editable-bindings)

## Mouse remapping and wheel sensitivity in development

The Windows 10 development test saved a right-click Confirm mapping and 200% wheel sensitivity through Dreamcomp. Two half-detent SDL wheel events selected Training, and the remapped right click entered its dialogue. The copied VMU stayed unchanged, with zero guest traps or VMU writes. The tested mouse feature is menu navigation.

[Windows Player Preview v0.2.0-alpha.3](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.3) includes the tested controls changes. Windows 11 testing is deferred.

## First 16:9 development result

A Windows 10 development build displayed additional Training battlefield on both sides while keeping the cards and interface at their original proportions. The title and town menus retained centered 4:3 framing. The prototype covers a measured Training battlefield. Other battlefields, visual effects and transitions need additional checks before 16:9 appears in the player settings.

## 16:9 qualified on Windows 10 development build

True 16:9 was checked in Training, the no-input attract demo and Yeluk’s campaign duel. Card Text, the selected card and the original 4:3 menus retained their proportions. Turn transitions, hand tint and a direct-damage effect were checked. The Graphics page offers 4:3 Original, 16:9 Expanded and a separate Picture fit choice. Unsupported scenes retain their original framing. Other game view ratios still need validation.

[v0.2.0-alpha.4 is now available as a prerelease](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.4). A fresh local build from the published ZIP ran the no-input demo at 16:9 on Windows 10.

## Alpha 4 upgrade check passed

The published Alpha 3 and Alpha 4 packages were tested in separate folders with a shared disposable profile. Alpha 4 setup reused the import, created a separate cached build, and preserved the save, settings and keyboard and controller bindings. The save reloaded in town and reached Training. The original 2× rendering setting applied. This completes the local upgrade item on the beta checklist.

## Alpha 4 campaign save and reload

| Check | Result |
| --- | --- |
| Harkoon campaign duel and rewards | **PASS**. The duel reached its result and card rewards. |
| Campaign save and fresh-process reload | **PASS**. The post-duel VMU persisted and loaded into Magic Heart. |
| Next campaign duel | **PASS**. Vestas opened from the reloaded save and reached the interactive opening hand. |
| Assisted Harkoon victory, save and story progression | **PASS**. Alpha 4 reloaded the victory save, showed new dialogue, and Yeluk presented its post-victory scene with Vestas as the remaining opponent. |
| Newly unlocked Harkoon rematch | **PASS**. Mana Stones went from empty before the win to offering Harkoon after reload. The published build opened the rematch and showed the playable opening hand. |
| Vestas victory and VMU save | **PASS**. The White starter won through normal combat using an input-only test build. The disposable VMU recorded the second Yeluk stone. |
| Ashuza unlock after restart | **PASS**. The published Alpha 4 player reloaded the Vestas save, let the player challenge Ashuza, and reached the opening hand. |
| Ashuza rewards and onward play | **PASS** on v0.8.0-beta for the assisted win, 14-card reload and Lydar Forest's Element opening. Further campaign gates remain open. |
| Alpha 4 Windows 11 campaign path | **NOT TESTED**. Campaign compatibility was outside this test. |

The Windows 10 checks used one game window at a time, scripted inputs and disposable saves. A local test build lowered Harkoon's life before the finishing hit. The published Alpha 4 player verified the resulting save, dialogue and rematch. Release files and existing player data were unchanged.

## Early Beta — Testing in progress

Windows Beta fixes a launch dependency found in Alpha 4 on a Windows 10 test with a clean executable search path. The candidate built locally and ran a 1,024-frame startup from imported data. The exact review ZIP passed first-time graphical import from an English v1.2 GDI and all six tracks. The fresh import matched the package that passed graphical Build, Play and restart on Windows 10 with a Vulkan-capable RTX 2080 Super. The restarted player reused the build and reached the attract demo with the original disc files unavailable. [Windows Beta prerelease](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.3.0-beta) · [Alpha 4 remains available](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.2.0-alpha.4)

## Optional launcher setup in development

A Windows 10 test of the optional setup command imported all six tracks, built locally, and reused the same player with the original disc files unavailable. It also rejected an incomplete disc set before creating a profile. A later test in the RecompLauncher client passed first import, Play and a disc-free update. [Windows v0.4.0-beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.4.0-beta)

## Historical FSR 1 prototype

On Windows 10, the development player saved the FSR 1 setting from the launcher and applied it in the in-game Graphics menu. It defaults to Off and only runs when the game image is scaled up. The tested 4:3 card text remained readable, with some texture softening and no demonstrated speed gain. Motion, frame pacing and other display modes need further testing. The downloadable v0.4.0-beta does not include the switch.

## Mouse input in development

Windows 10 testing confirmed horizontal wheel movement across the Training hand and the Edit, Rename and Delete selector. Normal town wheel navigation was retained. A direct click on Yes created and reloaded a disposable save even when No was initially highlighted. These input changes ship in v0.5.0-beta. The Deck Building Exit badge shows actual remapped keyboard, mouse or Xbox inputs and can be restored to the original Dreamcast artwork. Wider pointer navigation and replacement prompts for other screens remain planned.

## Training Pass, Skip and Cancel in v0.6.0-beta

On Windows 10, the development player showed the remapped keyboard keys, mouse buttons and virtual Xbox bindings in Training. Middle click opened Skip when mapped to Skip in Controls. Dreamcast mode restored the original Pass and Skip artwork. The Skip menu also showed the assigned Cancel button, and holding the mouse Back button reached Skip Stop. Dreamcast mode matched the original Cancel glyph pixel for pixel.

## FPS counter, experimental FSR 1 and Training card controls in v0.7.0-beta

Graphics now offers two off-by-default switches. The FPS counter shows frame rate and game speed while the experimental FSR 1 filter can scale up rendered frames. The Windows 10 check confirmed that both work together and that native-size output bypasses FSR. A previous comparison found no consistent speed benefit from FSR.

The Training card panel now shows mapped Read text and Back hints. The keyboard, mouse and a virtual Xbox controller opened the text and returned to the hand in targeted replays. Dreamcast mode preserved the original screen. A follow-up fixed short Confirm and Back keyboard taps missed between polls.

The owner reported good mouse and controller input in v0.6 through RecompLauncher and slower gameplay on a Windows 11 AMD PC. The reason remains unverified. No new Windows 11 testing was performed. Players can record FPS, game speed and audio in a short Training comparison. [Quick FPS and game-speed check](INSTALL-WINDOWS.md#quick-fps-and-game-speed-check)

## First local trophy trigger verified

Windows 10 replay testing compared a player-controlled Training win with a Training loss from disposable saves. The loss granted five cards and recorded them in the copied VMU. The win showed seven cards in the reward screen. That run ended before a VMU write. The candidate emitted once for the completed Training win and zero times for the loss and no-input demo. The trigger uses the game’s win-specific reward transition.

This trigger became the basis for **Practice Pays Off**. That replay verified the result event before the trophy storage, popup and sound were added. No Windows 11 test was part of the trigger work.

## First offline trophy in development

**Practice Pays Off** is implemented in the Windows development build. It unlocks when the game reaches the verified Training win rewards. An original bronze badge and four-note chime announce a new unlock. A single game profile shares trophies across all of its VMU saves. Standalone Setup and RecompLauncher keep their own profiles. **General** shows the status and controls the popup. **Sound** controls the chime.

The Windows 10 test fed captured states from the previously verified Training win through the actual trophy code. It recorded one unlock and no repeat after a restart with a different disposable VMU. A separate no-input run reached real demo gameplay with the production build and earned nothing. The notification switches were also tested. The public v0.7.0-beta release remains unchanged.

## First trophy Beta upgrade

The exact v0.8.0-beta review ZIP passed a Windows 10 upgrade using a disposable copy of a v0.7.0-beta profile and a trophy receipt earned in the development build. The new native player built from the retained import while the GDI and all tracks were locked. Play recognized the existing trophy, and the primary VMU reloaded into Training. Both VMUs, settings, bindings and imported data retained their checksums. The verified ZIP was published as v0.8.0-beta. v0.7.0-beta remains available.

A separate restart with the second disposable VMU recognized the same earned trophy without a second award or chime.

## Training win rewards passed save and reload

On Windows 10, the v0.8.0-beta player saved all seven Training win rewards and loaded them in a fresh process. This was an assisted save test using a disposable VMU and a test-only defeated-opponent state. The game generated the same cards as the earlier unassisted win and wrote them using its normal save flow. All 354 saved collection counts matched the live collection after reload.

## Ashuza save and onward route

The released v0.8.0-beta player registered an assisted Ashuza win on Windows 10. The game awarded 14 cards and wrote its normal VMU save. A fresh process reloaded all rewards and reached the opening hand in the Element duel at Lydar Forest. Ora offered Element and Fellores before the Ashuza win as well. The two Yeluk stones stayed the same. Further campaign gates and an unassisted Ashuza win remain unverified.

## Windows pointer preference in development

The development build adds **Controls → Mouse options → Show Windows pointer**. It defaults to Off during gameplay. The blue game cursor still appears, and the Windows pointer returns for the settings overlay and directly clickable save dialogs. Direct blue-cursor movement remains a separate experiment.

**PASS on Windows 10 in the development build.** Alt+Tab restores the Windows pointer on the desktop and reapplies the selected gameplay preference on return. Both Off and On passed with a disposable VMU. The blue game cursor remained visible in Magic Heart with either setting. One wheel step after Alt+Tab moved it from Leave Town to Options. The corrected test checks that the focused window belongs to the running game. v0.8.0-beta was the public download at the time of this test.

## v0.8.1-beta cursor release

**PASS on Windows 10.** The exact v0.8.1-beta release ZIP built a new native player from a copied import. The extracted build passed Alt+Tab with **Show Windows pointer** Off and On. The blue cursor moved from Leave Town to Options with the mouse wheel after returning in both runs. Applying the option in Controls took effect and saved. Disposable saves and imported data stayed unchanged. [v0.8.1-beta is available as a prerelease](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.8.1-beta). [v0.8.0-beta remains available](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.8.0-beta).

## Experimental town mouse pointing

**Experimental — development build.** Turn on **Controls → Mouse options → Point at town menu items** to move the blue cursor by pointing at a row in Magic Heart’s Command menu. Mouse navigation must be enabled. The option defaults to Off. Pointing highlights a row without opening it, and the mouse wheel still moves the highlight.

**PASS on Windows 10 in the original 4:3 view.** With the option On, pointing moved the highlight from Leave Town to Deck Building and Training. Moving outside the menu left Training highlighted, and the wheel then moved to Mana Stones. With the option Off, pointing left Leave Town selected and the wheel still moved to Options. The switch was also enabled from Mouse options, applied immediately and saved. v0.8.1-beta was the public prerelease at the time of this test.

| Windows 10 check | Result |
| --- | --- |
| Magic Heart after a live resize to a 901×602 client | **PASS.** Pointing highlighted the intended rows in the fitted 4:3 picture. Pointing away left the highlight in place and the wheel still moved it. |
| Magic Heart in 16:9 Expanded, 960×540 client | **PASS.** The centered town menu kept its original shape and used the same mouse positions as the displayed rows. The wheel still worked. |
| Lydar Forest and Camat Island encounter menus | **PASS for isolation.** Mouse motion left each encounter choice unchanged. In Lydar Forest, keyboard navigation still changed the selection. |
| A second town Command menu | **NOT TESTED.** The two destinations reached from the campaign map had encounter menus. Pointing remains scoped to Magic Heart’s Command layout. |

Each run used one game window and a disposable save. The saves retained their checksums. Windows 11 was skipped.

## v0.9.0-beta exact-package verification

**PASS on Windows 10.** A fresh extraction of the v0.9.0-beta release ZIP built its native player from a copied import. In Magic Heart, with the pointing setting at its default Off, mouse motion left the highlight alone and the wheel still moved it. Turning the setting On in Mouse options and choosing Apply saved the preference and enabled pointing immediately. In 16:9 Expanded, pointing highlighted the intended rows, moving away left the selection in place, and the wheel still moved it. The checks used one window and disposable saves with no VMU writes. Windows 11 was skipped. [v0.9.0-beta prerelease](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.0-beta) · [Previous Beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.8.1-beta)

## Experimental Deck Building pointing

**Experimental development option.** Open **Controls → Mouse options → Point at deck actions** and choose **Apply**. It defaults to Off and requires Mouse navigation. Point at a side card in the Edit, Rename and Delete carousel to bring that action to the center. Hovering within the same side slot moves it once. Use Confirm separately to open the action.

**PASS on Windows 10 using disposable saves.** With the option On, the highlight moved from Edit to Rename and Delete without opening an action. Small movements over the same side card, and moving away from the carousel, left the highlight in place. An explicit Confirm opened the Delete dialog. Mouse motion left that dialog alone, Back canceled it, and pointing and wheel navigation worked again. With the option Off, the wheel still moved the highlight. The save stayed unchanged. v0.9.0-beta was the public download at the time of testing.

## Training hand mouse controls

In development on Windows 10, the wheel moves vertically in the hand's **Play / Info** or **Spell / Info** popup and horizontally through the cards after the popup closes. With **Left click** mapped to Confirm, clicking Info opens the details panel directly. Clicks outside the two choices leave the popup open. Right click with the default Back binding returns to the hand.

**Free blue cursor (experimental)** is an optional setting under **Controls → Mouse options**, Off by default. It moves the original animated blue cursor with the mouse across the game view in the hand's Command popup, Training's main Command menu, and the Load Save confirmation. Development tests also passed on the title menu and the Port A / Socket 1 memory-card picker. The blue cursor stays at the mouse position when moving between supported screens, even if the mouse is still. Press Start also supports the rotating blue cursor and accepts a left click. Under **Controls → Mouse options**, choose **Auto-skip opening movies** to skip them automatically. The option defaults to Off. With Mouse navigation enabled and left click bound to Confirm, a click can skip an opening movie manually. The static startup logos still play. In Training’s **Field** view, the blue cursor follows the mouse over battlefield cards. Pointing leaves the view open. Click a card to open its command menu. Windows 10 checks passed in 4:3 Original and 16:9 Expanded, including hand-wheel navigation after leaving the field. During Beginning of Combat in Expanded, the cursor highlighted Goblin Digging Team and the player’s Plains without opening a command menu or advancing combat. The dedicated attacker and blocker selectors and other battlefield layouts remain unverified. The wheel and the original controller controls still handle the hand itself. Other screens will need their own input checks before the cursor can move freely there. v0.9.0-beta was the public download at the time of testing.

## v0.9.1-beta test package

The Windows x64 review ZIP built a native player from a copied import on Windows 10. Auto-skip reached Press Start, the experimental blue cursor followed the mouse through the title and memory-card menus, and a disposable save reloaded. The test recorded zero guest traps or VMU writes. In Training, mouse wheel reversed from the far-right card on one detent. The Windows pointer was visible in the hand and Settings. Mouse clicks opened the Controls tab and returned to the hand. The ZIP requires the user’s English v1.2 game data.

## Wheel reversal and pointer fallback

Rapid wheel reversal now discards queued steps from the previous direction. The game keeps the next deliberate click in order. With **Free blue cursor** enabled, the Windows pointer stays visible on game screens that lack direct blue-cursor support, including the hand carousel. The wheel and directional controls still move the hand. The campaign combat replay ended on a card details screen. Hover in the dedicated attacker and blocker pickers remains **NOT TESTED**.

## Dedicated combat picker pointing in development

**PASS on Windows 10, original 4:3.** On live **Select Attackers** and **Declare Blockers** screens, mouse-only sweeps over cards and empty areas moved the blue cursor. Moving to empty ground cleared the highlight. Camera movement near the edges followed the game’s existing behavior. No action popup opened, no new attacker or blocker was assigned, and life totals and phase stayed fixed during the sweeps. An explicit click on Ardent Militia opened Block / Info. Confirm opened Pick attacking Creature, where another sweep left the block unassigned. The input-only replay stopped at each screen so no recorded button presses ran during the mouse checks.

A separate run passed a Field sweep across cards, open ground and the four visible corners. Hand scrolling worked in both directions afterward. One game window and disposable saves were used, with zero guest traps or VMU writes. At the time of the 4:3 tests, v0.9.1-beta was the published baseline. Windows 11 was skipped.

## Combat picker hover in 16:9 Expanded

**PASS on Windows 10.** Select Attackers and Declare Blockers each stayed open during a mouse sweep across cards, empty space and the widescreen margins. Moving the cursor highlighted cards and cleared the highlight over empty ground. Hover left selections, life totals and the combat phase unchanged. The blue cursor stays within the original play area. The game’s camera still pans near the edges. The test used one game window and an unchanged disposable save. Windows 11 was skipped.

**PASS for the exact v0.9.2-beta ZIP on Windows 10.** It rebuilt using its bundled tools and an existing copied import, reloaded a disposable save, reached Training, and moved in both directions with the hand wheel in Expanded. The save stayed unchanged and the run logged zero guest traps or VMU writes. These checks used recorded controller inputs for the setup route. Physical-controller coverage depends on device and remains a focus for public testers.

## Startup skip and Expanded battlefield cursor

**PASS on Windows 10.** Auto-skip startup opens Press Start after the game’s short startup load without presenting the logos or movies. With the option off, the original startup still appears. With the option on, **About Magic → What is Magic?** still opened the original tutorial video. The setting is off by default.

**PASS in Expanded Training Field.** The experimental blue cursor reached both outer areas with the phase and life totals unchanged. Moving off a card cleared the highlight. A click in the outer area left the Field open. Hand scrolling worked both ways. The previous dedicated combat picker checks covered their original play area in 4:3 and Expanded. The new outer-area check covers Field inspection. Free blue cursor remains off by default. One game window and disposable saves were used. Windows 11 was skipped.

The exact v0.9.3-beta ZIP also built from a copied import and passed startup skip, disposable save reload, Expanded Field motion and hand scrolling on Windows 10. Recorded controller inputs navigated the startup route. Physical-controller coverage for this Beta includes one 8BitDo Ultimate in Xbox mode on Windows 10. Default and remapped controls opened and scrolled Training’s hand and returned to the duel. Remapped directions moved from Edit to Rename and back in Deck Building. Remapped Confirm opened the editor and Back opened its exit menu. The owner also reported completing the default Deck Building sequence. The Controls editor also saved RB as a second Confirm button and LB as a second Back button on that controller. Both bindings worked in Training and Deck Building after a full restart with the same profile. Further devices and layouts remain open.

### Element campaign save and reload

On Windows 10, v0.9.3-beta saved and reloaded an assisted Element win. Nine reward cards and the first Lydar Forest mana stone persisted. Element was cleared from Ora’s choices. Fellores was already listed before the win and reached its opening hand after reload. An unassisted Element win and later campaign progression remain unverified.

### Fellores campaign save and reload

On Windows 10, v0.9.3-beta saved and reloaded an assisted Fellores win. All ten reward cards and the second Lydar Forest mana stone persisted. Returning to Lydar Forest opened new dialogue from Ora and a boss duel that reached its interactive opening hand. An unassisted Fellores win remains unverified.

### Lydar Forest boss save and reload

On Windows 10, the exact v0.9.3-beta player saved and reloaded an assisted win against the Lydar Forest boss. All 14 reward cards and both Forest stones persisted. After post-win dialogue and a restart, Ora’s battle prompt opened the same boss rematch. No new map area was verified. An unassisted boss win remains outstanding.

### Camat Island’s first duel

On Windows 10, v0.9.3-beta saved and reloaded an assisted win against Saji. All ten reward cards and Camat Island’s first blue Mana Stone persisted. New dialogue discussed combining cards. Saji cleared from the island’s choices. Kasheem was already available before the win and reached the opening hand after reload. No new map area was verified.

### Kasheem and the Camat Island boss

On Windows 10, v0.9.3-beta saved and reloaded an assisted Kasheem win. All ten reward cards and both blue Mana Stones persisted. Returning to Camat Island opened a new boss challenge. The 60-card opponent reached its interactive opening hand. An unassisted Kasheem win remains unverified.

### Camat Island boss save and reload

On Windows 10, the exact v0.9.3-beta player saved and reloaded an assisted Camat boss win. All 14 reward cards and both blue Mana Stones persisted. Camat offered the same boss rematch after reload. No newly opened map area was verified. Murg already showed an entry prompt before the win. An unassisted Camat boss win remains unverified.

## Windows v0.9.4-beta smoke test

Windows 10 verification of the exact ZIP rebuilt from a retained import without the source GDI. The disposable VMU, bindings and imported files were unchanged. The startup switch was Off under General, saved as On, and took effect on restart at Press Start.

## Windows v0.9.5-beta

Renamed Controls → Mouse options to **Mouse & Cursor** and grouped basic settings, experimental pointing, and bindings. Saved settings and defaults carry over.

The exact Windows 10 ZIP rebuilt from a retained import and preserved the disposable VMU, settings and bindings. Training opened. The Mouse & Cursor page saved Free blue cursor and the hand wheel moved between cards. The test ended with zero guest traps and zero VMU writes.

## v0.9.6-beta trophy settings verification

The exact Windows x64 ZIP rebuilt from retained game data on Windows 10. At 640×480 the popup and sound switches sat above Practice Pays Off and stayed off after restart. Trophies and Quit had separate click targets, and Quit opened its confirmation. The disposable VMU, imported data and controller bindings kept their checksums. This was a focused settings and upgrade check.

## Murg Vice live duel resume

The Windows 10 v0.9.4-beta player loaded a disposable post-Camat VMU and entered Murg with FSR 1 Off. Vice and Balooz were both available before combat. The player used normal keyboard and mouse inputs against the game AI. On turn twelve, Armored Pegasus attacked and the built-in Skip command advanced through combat. Vice dropped to 9 life and the game remained responsive.

After an interruption, the same running process still showed the player at 11 life and Vice at 8 with Reckless Embermage’s ability pending. Resolving the ability reduced the player to 10, which confirmed that the original duel could continue in place. On Vice’s sixteenth turn, an unblocked attack reduced the player from 6 to 0. The game displayed **YOU LOSE** with Vice still at 8. The one duel is complete. No further gameplay followed the loss screen.

The disposable VMU matched the source checkpoint byte for byte after the loss. The test covered an initial VMU load, combat, ability and damage resolution, and the defeat screen. Vice’s win rewards, post-win save and reload, and any campaign unlock remain unverified by this run. Windows 11 was outside its scope.

In an earlier owner-led run, Vice was defeated and the next mission was reached after the display settings were restored. The live resume check above used a disposable copy of the earlier post-Camat checkpoint. [Owner testing record](../AGENTS.md#display-settings-and-test-interruptions)


## Owner-reported graphics and presentation follow-up — December 28, 2026

These are future investigation items, not completed fixes or promised features.

- **16:9 transition observation:** During match startup around the coin flip, the owner noticed black side bars briefly appearing as though the view were returning to 4:3. The correct 16:9 Expanded view returns after about a second. The owner considers it minor. This report has not yet been independently reproduced or isolated to a specific transition/rendering stage.
- **Widescreen HUD layout:** Review whether selected interface elements could make better use of the additional horizontal space in 16:9. This is an open presentation question, not an instruction to move every element to the screen edge. Preserve safe margins, readability, original proportions and the 4:3 layout.
- **Anti-aliasing:** The existing roadmap already calls for checking 2×/4× MSAA support. Add a renderer feasibility comparison with FXAA and SMAA, considering card text, HUD sharpness, edge quality, memory and performance. No new player-facing AA option is confirmed by this documentation.
- **FSR 1:** It remains labeled experimental and optional. Earlier tests found some texture softening and no consistent speed benefit; broader image-quality and frame-pacing comparisons are still needed. FSR 1 is a spatial upscaler and does not replace a dedicated AA solution.
- **DLSS:** Keep as a lower-priority feasibility study. Its requirements include per-frame depth and motion-vector inputs and correctly configured integration resources; availability of those inputs in this renderer has not been established.
- **Performance:** Evaluate CPU, GPU, memory, internal render scale and output resolution separately. The owner's i5-7600K / RTX 2080 Super results are useful measurements for that PC, not universal performance evidence.
- **README visual refresh:** Consider an original, restrained project logo/wordmark, a compact header and a few carefully selected screenshots. No replacement logo/banner has been created or approved yet.

See [Graphics quality and presentation plan](GRAPHICS-QUALITY-AND-PRESENTATION.md) for the proposed investigation and acceptance criteria.


## Owner manual testing — updated mouse candidate, December 28, 2026

The owner manually tested the updated private candidate prepared after the main-menu and Yes/No mouse fix.

**Passed in the reported run**
- Main-menu mouse clicking and the Yes/No flow worked.
- The previous main-menu click failure did not reproduce in that run.
- The owner was able to use the mouse wheel to change the selected starting deck.

**Additional owner-reported issues requiring focused follow-up**
- Mouse pointer/click navigation was not available in the New Game / Choose Starting Deck flow, the starting-deck confirmation/Info panel, Town and the free-roam world map. The results varied between runs: Point at deck actions ON appeared to enable Town mouse behavior in one run, but subsequent ON/OFF testing still showed missing interaction in the reported screens. The option's actual scope and the separate free-cursor/map input paths need inspection; do not assume it is a global mouse switch.
- After changing fullscreen, 16:9, 4K textures and mouse-pointer settings without restarting, selecting Leave Town caused the game to close. No cause has been established. Reproduce only after recording/applied settings and restarting into a stable baseline; inspect logs before calling it a confirmed crash.
- With mouse motion over map areas, the owner experienced substantial slowdown. In Training, opening **Field** reportedly reduced performance to approximately 5 FPS even when no cards were in play. These are important but not yet independently profiled reports. Separate CPU/GPU load, field/map rendering work, frame pacing and settings.
- Card Info / full-card inspection from the hand looked visibly pixelated. The owner also noted that this screen does not use the 16:9 Expanded presentation used by supported battlefields. Investigate image source/render resolution and surrounding layout without distorting the portrait card.

The owner also confirmed Xbox and the previously tested simultaneous/exclusive input behavior. Preserve those successful behaviors. An actual existing-save load remains unverified because no pre-existing save was available during the earlier test.



## Future full-card Info viewer requirement — owner clarification, December 28, 2026

The owner wants the close-up **Card Info view improved for every card available in the game**, not just a few representative examples. The complete real card face must look good and remain readable, including artwork, title/name, mana cost and symbols, type line, rules text, power/toughness and other printed elements that apply.

This is a future screen/presentation deliverable, not part of the current focused mouse-input fix. It is not yet implemented or qualified.

Requirements:
- Audit every available card's source image, runtime mapping, underlying card text/data, intermediate render target, sampling/filtering and Info-panel layout.
- Avoid visibly pixelated or soft text. Preserve exact characters, symbols, line breaks, wording and original card design.
- Do not AI-upscale baked-in lettering when it damages fidelity. Where feasible, use verified game text/data rendered cleanly at suitable resolution and handle artwork/frame enhancement separately.
- Do not invent or manually guess card text. If the source data is insufficient for a faithful reconstruction, retain the original and document the limitation.
- Keep the full card face in portrait proportions. Use available 16:9 space around the card rather than stretching it.
- Cover the entire available card inventory through asset/mapping checks, with visual spot checks of long rules text, small symbols and unusual card layouts.
- Do not call the feature complete until every available card is accounted for and legibility checks pass.

See [Graphics quality and presentation plan](GRAPHICS-QUALITY-AND-PRESENTATION.md).
