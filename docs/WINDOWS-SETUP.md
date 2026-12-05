# Windows setup wizard preview

1. Extract the entire Windows setup ZIP into a writable folder.
2. Open **MTG-Alpha-Setup.exe**. Leave it beside the source folders in the ZIP.
3. Choose your own English-patched v1.2 GDI using **Browse GDI**.
4. Choose **Build game**. When the log ends successfully, choose **Open launcher**. Inside Dreamcomp, use **Load Game** to choose the verified GDI on the first launch.

Git, Python, CMake, Ninja, Visual Studio 2022 C++/Clang tools and the Vulkan SDK are prerequisites. See the [Alpha guide](ALPHA.md) for details. The setup wizard uses the PowerShell build helper in the background. It opens Dreamcomp's launcher after the build.

If you only have the Japanese v1.011 GDI, use **Starting from Japanese?** for the patching steps. You supply your own GDI and English v1.2 DCP. [Universal Dreamcast Patcher](https://github.com/DerekPascarella/UniversalDreamcastPatcher) · [English patch project](https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG)

The wizard is a preview. The interface and launcher entry point were checked on Windows. The same build backend fetched the dependencies and built the game from a newly extracted folder. The corrected package preserves empty tool environment variables and accepts Windows line-ending differences when applying the pinned renderer patch. Independent hardware coverage remains open.

The setup EXE contains only the original setup interface. It builds the game locally from the supplied disc. The separate Japanese native profile is still in development.

The published Alpha uses the source-build setup above and still requires those tools. A local prebuilt development ZIP has passed compiler-free startup, first-time import and ZIP replacement tests. Independent Windows 11 first import and startup passed. The portable candidate remains private pending distribution review. See the [development status](STATUS.md) for test coverage.
