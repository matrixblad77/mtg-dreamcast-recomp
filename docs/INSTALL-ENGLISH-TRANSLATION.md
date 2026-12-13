# Apply the English v1.2 translation

You need your own Japanese Dreamcast **v1.011** dump of *Magic: The Gathering* (HDR-0116) in GDI format. A GDI is the small descriptor file that tells the patcher where to find the six tracks. Keep the descriptor and all six `.bin` and `.raw` track files together. Make the English-patched output in a separate folder; do not patch over your original Japanese files.

**Using the standalone setup wizard:** The Windows ZIP's `MTG-Player.exe` includes a Japanese-disc guidance option. It guides you through applying the official English v1.2 patch to a separate copy with Universal Dreamcast Patcher. After patching, select the resulting English-patched v1.2 GDI and its six tracks in setup. The game is imported and built from that English-patched copy, not directly from the unpatched Japanese GDI.

**Using RecompLauncher:** Easy Setup requires an already-patched English v1.2 GDI. It does not perform the Japanese-disc patching step. Use the standalone Windows setup wizard for the guided Japanese-disc workflow.

The numbered steps below explain the manual patching process and can also be used if you prefer to apply the patch yourself.

1. Open AstraleAmalthea’s **Version 1.2** release, tagged **patchrelease3**. Under **Assets**, download **MagicEnPatch1.2.dcp**. The earlier 1.0 and 1.1 files on the project home page are different patches. [Version 1.2 release](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG/releases/tag/patchrelease3) · [Download MagicEnPatch1.2.dcp](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG/releases/download/patchrelease3/MagicEnPatch1.2.dcp)
2. Download **UniversalDreamcastPatcher.v2.1.9-win-x64.zip** from its author. In File Explorer, right-click it and choose **Extract All**, or extract it with 7-Zip. Open the patcher EXE from the extracted folder. [Universal Dreamcast Patcher 2.1.9](https://github.com/DerekPascarella/UniversalDreamcastPatcher/releases/tag/2.1.9)
3. On **Apply Patch**, browse beside **Source disc image** and select the original Japanese `.gdi` descriptor.
4. Beside **Patch file**, browse to the downloaded `MagicEnPatch1.2.dcp`.
5. Beside **Output folder**, choose a writable folder separate from the Japanese original. Under **Patched disc image format**, choose **GDI**.
6. Click **Apply Patch** and wait for the progress to finish. If the patcher reports an integrity or source mismatch, check that you selected Japanese v1.011, kept every source track beside its GDI, and chose the v1.2 patch. Retry with a complete original set. [Patcher instructions and screenshots](https://github.com/DerekPascarella/UniversalDreamcastPatcher#applying-patches)
7. Open the newly created `MagicEnPatch1.2 [GDI]` subfolder, or its numbered copy. Confirm it contains a new `.gdi` descriptor and all six referenced `.bin` or `.raw` files. If files are missing or the patcher reported an error, prepare a complete output set before using setup. Keep the finished files together and keep your original copy separate.
8. Open **MTG-Player.exe** from the standalone Windows ZIP and select the newly created English GDI when prompted. Setup verifies the English v1.2 build and all six tracks before importing it. RecompLauncher users must first create this English-patched copy separately, then select it in Easy Setup. [Windows setup](INSTALL-WINDOWS.md)

The Japanese v1.011 to English v1.2 path was tested offline with Universal Dreamcast Patcher 2.1.9 and the bundled importer. The translation and patcher are separate downloads from their authors. The project supplies neither the disc nor the patched output.
