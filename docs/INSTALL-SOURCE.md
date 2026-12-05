# Get the source on Windows

The download for playing, the version tag and the development source are listed separately on [GitHub Releases](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases). A source checkout or source ZIP requires a local build. The existing published graphical setup wizard builds the source Alpha with the developer prerequisites.

## Git for Windows

Install [Git for Windows](https://gitforwindows.org/). Open PowerShell, Command Prompt or Git Bash in a writable parent folder and run these commands one at a time.

```text
git clone https://github.com/matrixblad77/mtg-dreamcast-recomp.git
cd mtg-dreamcast-recomp
git status
```

`main` follows the current public source. To update a clean checkout, run:

```text
git switch main
git fetch origin --tags
git pull --ff-only
```

If a pull stops because you have edits, check `git status`. Commit your work on a separate branch or copy it elsewhere before updating. To inspect a release without changing your existing checkout, use a separate folder:

```text
git clone --branch v0.1.0-alpha.1 https://github.com/matrixblad77/mtg-dreamcast-recomp.git mtg-alpha1-source
```

A checkout at a tag stays at that version. Use `main` in your usual checkout for subsequent updates.

## GitHub Desktop

Install and open [GitHub Desktop](https://desktop.github.com/). If asked to sign in, follow its setup prompts. Select **File → Clone repository → URL** and enter `https://github.com/matrixblad77/mtg-dreamcast-recomp`. Choose a writable **Local Path**, then **Clone**. Use **Repository → Show in Explorer** to find the files. Use **Current Branch** to select an available branch. Use **Fetch origin**, then **Pull origin** if updates are available. For a specific published version, use the source ZIP at that release tag, or the Git tag command above. [GitHub Desktop walkthrough with screenshots](https://docs.github.com/en/desktop/adding-and-cloning-repositories/cloning-and-forking-repositories-from-github-desktop)

## GitHub source ZIP

On the [repository page](https://github.com/matrixblad77/mtg-dreamcast-recomp), use **Code → Download ZIP**. Extract the full ZIP to a writable folder using **Extract All** or 7-Zip. Read the extracted README. To update, download a fresh ZIP and extract it to a different folder to preserve any edits. This ZIP has no Git history to pull. For a fixed version, use **Source code (zip)** on the release page. For the published setup wizard, use the specifically named **Windows Setup Preview 2** asset.

## Build and use a development checkout

Use x64 Windows, Git, Python, CMake, Ninja, Visual Studio C++ Build Tools with Clang and `llvm-rc`, and the Vulkan SDK with `glslc`. After installing the tools, open an **x64 Visual Studio Developer PowerShell** in the source root and follow [Build and run](ALPHA.md#build-and-run). The helper fetches the pinned framework. Run the helper with `-BuildOnly` to check a build before launching, or `-RunOnly` to reopen it. To use Command Prompt or Git Bash for downloads or source updates, see [Windows shell examples](INSTALL-WINDOWS.md). Open the Developer PowerShell for the build. If you see a missing-tool error, check `Get-Command clang-cl,llvm-rc,glslc,cmake,ninja,python,git` in that developer shell. For runtime graphics, use a working Vulkan driver.

## Check setup and startup

Select the supported [English v1.2 GDI](INSTALL-ENGLISH-TRANSLATION.md). Keep its six tracks in the same folder. If the build or launcher stops, note the exact release tag, operating system, GPU, and error. Use a fresh disposable save/profile for regression checks. Keep your normal saves backed up and keep raw disc files and personal logs local. [Verified tests and open issues](STATUS.md)
