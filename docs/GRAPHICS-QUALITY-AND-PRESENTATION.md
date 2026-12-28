# Graphics Quality and Presentation — Future Work

**Status: planned investigation only.** No anti-aliasing implementation, DLSS integration, widescreen transition fix, HUD redesign or new logo is committed by this document. These items should be scheduled only when the owner explicitly authorizes a graphics/presentation task.

## Current observations

- The game already offers **4:3 Original** and **16:9 Expanded** for supported scenes.
- The owner reported a brief black-side-bar flash around the coin-flip/start-of-match transition while using 16:9 Expanded. It resembles a temporary return to 4:3, lasts about a second, then the correct 16:9 view returns. The owner considers it minor; it has not yet been independently reproduced.
- The owner is considering whether some HUD/interface elements should use more of the additional horizontal space in 16:9. This is undecided and should be evaluated rather than assumed.
- **FSR 1 (experimental)** remains an optional, off-by-default scaling filter. Earlier project tests reported some texture softening and no consistent speed benefit; broader representative testing is still needed.
- The public roadmap already notes renderer validation of 2×/4× MSAA and a later DLSS feasibility assessment. This document expands that research scope.

## Anti-aliasing options to compare

Do a read-only renderer audit first. Confirm which rendering attachments, sample counts, shader stages and post-processing passes are actually used before choosing an implementation.

- **MSAA:** Check supported 2×/4× sample counts for the relevant render targets. It may smooth polygon geometry edges, but does not solve every source of texture, sprite or post-process aliasing. Check resolve behavior, memory/bandwidth cost and compatibility with the current rendering path.
- **FXAA:** A relatively simple image-space option worth testing as a low-cost baseline. Check for loss of sharpness in small text, UI lines and card details.
- **SMAA:** A more refined morphological post-process approach with edge detection and pattern handling. Compare quality and implementation cost against FXAA and native MSAA. Its reported goal includes preserving edge sharpness while improving reconstruction; actual results in this game's mixed 2D/3D presentation must be measured.
- **Combined approaches:** Do not stack AA methods by default. Test only combinations that have a clear rationale and do not create excess softness or unnecessary cost.

No option should be added to the player settings merely because it exists in a graphics API or sample project. A setting must work reliably across the game's rendering paths and offer a visible benefit.

## FSR 1 and DLSS

### FSR 1

AMD describes FSR 1 as a **spatial upscaler**: it uses the current anti-aliased frame, without requiring motion vectors or frame history. Its EASU and RCAS passes perform edge-adaptive upscaling and sharpening. It should not be described as a dedicated anti-aliasing feature or as a guaranteed performance improvement.

Keep FSR 1 labeled **experimental** until controlled tests establish:
- Which internal/output resolution combinations benefit.
- Whether pixelation or perceived clarity improves.
- Whether sharpening creates halos, ringing or other artifacts.
- Whether text, card artwork and HUD elements remain legible.
- Whether frame pacing, audio and performance remain acceptable.

### DLSS Super Resolution

Treat DLSS as a lower-priority feasibility study, not a commitment. NVIDIA's integration guidance requires more than passing a rendered image: the engine must provide correctly aligned depth and motion-vector data, suitable frame jitter and other integration resources. First establish whether this renderer can generate accurate inputs for its 2D sprites, animated models, effects, UI and scene transitions. If the necessary data path is absent, document the engineering cost and defer it rather than forcing an unsuitable integration.

DLSS should not be presented as a general anti-aliasing checkbox or a universal benefit for every GPU. It is intended for supported NVIDIA hardware and requires a carefully integrated rendering path.

## Image-quality and performance test method

Use controlled A/B comparisons. Change one variable at a time and keep the scene, output resolution, window mode, aspect ratio and game state consistent.

Record:
- Game build and driver.
- GPU, CPU and display/refresh rate.
- 4:3 or 16:9 mode.
- Internal rendering resolution and output resolution.
- AA method and sample count.
- FSR state and scaling ratio.
- Average FPS, frame pacing and game-speed/audio behavior.
- Image quality for polygon edges, thin lines, card art, printed text, HUD and UI.

The owner's i5-7600K / RTX 2080 Super PC is a useful test system, but its CPU can be a limiting factor. Report what was measured on that system separately from estimates for other hardware. Do not infer broad hardware performance from this one PC.

Prioritize stable gameplay, frame pacing and audio over a higher average FPS number alone. Keep the existing 4× texture default and avoid making a universal FSR, high-resolution or AA default without evidence.

## 16:9 transition and HUD presentation

Reproduce the reported coin-flip/start-of-match side-bar flash. Inspect viewport, scissor, projection, swapchain/backbuffer sizing, transition state and aspect-ratio updates around scene changes. Fix only after identifying the cause; preserve 4:3 Original and supported 16:9 scenes.

Evaluate whether selected HUD elements should use more of the widescreen area. Prefer deliberate anchoring and consistent safe margins over simply moving everything to the physical screen edge. Preserve card proportions, text legibility, menus and the original 4:3 presentation.

## README and repository visual refresh

A future, separate polish pass may add:
- An original project logo or wordmark at the top of the README.
- A compact, well-balanced hero/header with a short project description.
- A small number of high-quality gameplay/settings screenshots with brief captions.
- A clear download/setup path and a restrained set of useful badges/links.

Keep the page clean, readable and accessible in light and dark themes. Use any owner-supplied visual reference as inspiration, not as an exact template. Do not imitate official Magic: The Gathering, Wizards of the Coast or Dreamcast logos, and do not include unlicensed game artwork in public branding assets.

## Reference material

- [AMD FidelityFX Super Resolution 1](https://gpuopen.com/fidelityfx-superresolution/)
- [SMAA: Enhanced Subpixel Morphological Antialiasing](https://iryoku.com/smaa/)
- [NVIDIA DLSS Programming Guide](https://github.com/NVIDIA/DLSS)
