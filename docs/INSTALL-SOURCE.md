# Get the source on Windows

For ordinary play, follow the [Windows beta setup guide](INSTALL-WINDOWS.md). For the exact source and rebuild instructions matching the Windows beta, use the **Corresponding Source** ZIP on that [release page](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.13-beta). Use a checkout or a source ZIP from the repository to inspect ongoing development.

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
git clone --branch v0.9.13-beta https://github.com/matrixblad77/mtg-dreamcast-recomp.git mtg-v0.9.13-beta-source
```

A checkout at a tag stays at that version. Use `main` in your usual checkout for subsequent updates.

## GitHub Desktop

Install and open [GitHub Desktop](https://desktop.github.com/). If asked to sign in, follow its setup prompts. Select **File → Clone repository → URL** and enter `https://github.com/matrixblad77/mtg-dreamcast-recomp`. Choose a writable **Local Path**, then **Clone**. Use **Repository → Show in Explorer** to find the files. Use **Current Branch** to select an available branch. Use **Fetch origin**, then **Pull origin** if updates are available. For a specific published version, use the source ZIP at that release tag, or the Git tag command above. [GitHub Desktop walkthrough with screenshots](https://docs.github.com/en/desktop/adding-and-cloning-repositories/cloning-and-forking-repositories-from-github-desktop)

## GitHub source ZIP

On the [repository page](https://github.com/matrixblad77/mtg-dreamcast-recomp), use **Code → Download ZIP**. Extract the full ZIP to a writable folder using **Extract All** or 7-Zip. Read the extracted README. To update, download a fresh ZIP and extract it to a different folder to preserve any edits. This ZIP has no Git history to pull. For a fixed Git snapshot, use **Source code (zip)** on the release page. For a release rebuild, use the separately named **Corresponding Source** ZIP when available.

## Rebuild a Windows beta release

Extract the **Corresponding Source** package and follow its build instructions. Keep the source and build output in a writable development folder. Build against your own supported English v1.2 game data and keep the resulting executable and generated files local.

## Legacy source-build helper

The direct-GDI helper is documented in the [archived Alpha build guide](ALPHA.md#build-and-run). It requires x64 Windows, Git, Python, CMake, Ninja, Visual Studio C++ Build Tools with Clang and `llvm-rc`, and the Vulkan SDK. Run it from an x64 Visual Studio Developer PowerShell. Use `-BuildOnly` to check a build without starting the launcher or `-RunOnly` to reopen an existing build. The matching beta source package above is the starting point for reproducing a Windows beta release.

## Check setup and startup

Select the supported [English v1.2 GDI](INSTALL-ENGLISH-TRANSLATION.md). Keep its six tracks in the same folder. If the build or launcher stops, note the exact release tag, operating system, GPU, and error. Use a fresh disposable save/profile for regression checks. Keep your normal saves backed up and keep raw disc files and personal logs local. [Verified tests and open issues](STATUS.md)
