# Windows setup wizard preview

1. Extract the entire Windows setup ZIP into a writable folder.
2. Open **MTG-Alpha-Setup.exe**. Leave it beside the source folders in the ZIP.
3. Choose your own English-patched v1.2 GDI using **Browse GDI**.
4. Choose **Build game**. When the log ends successfully, choose **Open launcher**. Inside Dreamcomp, use **Load Game** to choose the verified GDI on the first launch.

Git, Python, CMake, Ninja, Visual Studio 2022 C++/Clang tools and the Vulkan SDK are prerequisites. See the [Alpha guide](ALPHA.md) for details. The setup wizard uses the PowerShell build helper in the background. It opens Dreamcomp's launcher after the build.

If you only have the Japanese v1.011 GDI, use **Starting from Japanese?** for the patching steps. You supply your own GDI and English v1.2 DCP. [Universal Dreamcast Patcher](https://github.com/DerekPascarella/UniversalDreamcastPatcher) · [English patch project](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

The wizard is a preview. The interface, GDI verification and launcher entry point were checked on Windows. A full first-time build driven by the wizard still needs an independent test.

The setup EXE contains only the original setup interface. It builds the game locally from the supplied disc. The separate Japanese native profile is still in development.
