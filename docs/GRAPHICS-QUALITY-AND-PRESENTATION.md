# Graphics Quality and Presentation — Future Work

**Status: planned investigation only.** No anti-aliasing implementation, DLSS integration, widescreen transition fix, HUD redesign or new logo is committed by this document. These items should be scheduled only when the owner explicitly authorizes a graphics/presentation task.

## Current observations

- The game already offers **4:3 Original** and **16:9 Expanded** for supported scenes.
- The owner reported a brief black-side-bar flash around the coin-flip/start-of-match transition while using 16:9 Expanded. It resembles a temporary return to 4:3, lasts about a second, then the correct 16:9 view returns. The owner considers it minor; it has not yet been independently reproduced.
- The owner is considering whether some HUD/interface elements should use more of the additional horizontal space in 16:9. This is undecided and should be evaluated rather than assumed.
- **FSR 1 (experimental)** remains an optional, off-by-default scaling filter. Earlier project tests reported some texture softening and no consistent speed benefit; broader representative testing is still needed.
- The public roadmap already notes renderer validation of 2×/4× MSAA and a later DLSS feasibility assessment. This document expands that research scope.

## V-Sync, frame-rate limits, and frame pacing

**Current game behavior:** the game does **not** currently expose a V-Sync On/Off option. This section records a proposed Graphics Milestone investigation, not an existing setting or a committed implementation. The game already has a Frame Rate selector (the owner has tested Auto and 60 FPS) and an FPS counter in Graphics; keep those rendering controls in **Graphics**, not **General**. Frame-time/frame-pacing diagnostics may be considered as an additional diagnostic display.

These are display/rendering controls and diagnostics. Keep them in **Graphics**, alongside resolution, scaling, anti-aliasing and the FPS/frame-time display, rather than putting them in **General**.

Evaluate the following as a future, owner-authorized graphics task:

- **V-Sync:** provide a clear On/Off choice if the current Vulkan/SDL presentation path supports it reliably. Inspect the actual swapchain present modes and synchronization behavior before implementation. Compare tearing, input latency, GPU queueing, frame pacing and compatibility; do not assume V-Sync always improves performance.
- **Frame-rate target/limit:** keep the selectable target or cap in Graphics. Determine how the existing Auto mode works and whether explicit refresh-matched targets (including 60 FPS on approximately 59.94 Hz displays), uncapped output or other limits are actually supported. Avoid offering redundant choices that the runtime cannot honor.
- **Frame timing:** treat frame time in milliseconds and frame-pacing diagnostics as Graphics/Performance information, not a General preference. Keep the ordinary FPS counter simple; advanced timing data may belong in a diagnostic overlay or support report if it can be collected accurately without measurable overhead.

Test fullscreen and windowed modes, refresh rates, V-Sync On/Off and frame caps one variable at a time. Record actual presented frame times, tearing, input latency, game-speed/audio behavior and GPU utilization. A 60 FPS setting is a target, not proof the game sustains 60 FPS.

Do not change defaults or implement these controls merely as documentation cleanup. Preserve stable existing settings and profile compatibility.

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

## Additional owner testing observations — December 28, 2026

These observations came from a private beta candidate and have not yet been independently reproduced or profiled.

### Mouse coverage and input separation

- The main-menu and Yes/No mouse-click fix worked in the owner's reported test.
- Mouse interaction was still missing or inconsistent in New Game / Choose Starting Deck, its confirmation/Info panel, Town and the free-roam world map. The mouse wheel could change the selected starting deck.
- **Point at deck actions (experimental)** appeared to enable Town mouse behavior in one run, but follow-up ON/OFF tests still reported missing mouse interaction in the same areas. Do not treat this setting as the global free-cursor/map-navigation switch or make it ON by default without proving its scope.
- Test each screen and input pathway independently, and preserve the working main-menu and Yes/No fix.

### Performance reports requiring diagnosis

- Mouse movement over world-map areas caused substantial slowdown in one run.
- Opening Training's **Field** view reportedly dropped to approximately 5 FPS even with no cards in play.
- Both are owner reports, not yet measured profiling results. Reproduce with applied settings and a stable restart, record CPU/GPU/frame pacing/game speed, and inspect whether the cost is related to cursor hit-testing, map hover, field rendering, synchronization or another path.
- Do not attribute these issues solely to the owner's CPU without profiling evidence.

### Card Info presentation

- The owner reported that full-card Info inspection opened from the hand looked pixelated.
- The owner also observed that this screen does not use the same 16:9 Expanded presentation as supported battlefields.
- Investigate the card-image source resolution, sampling, render target and presentation layout. Keep the card face's portrait aspect ratio intact; evaluate use of widescreen space around the card rather than stretching the card itself.

### Intermittent exits and possible controller power-down confounder

The owner reported intermittent closures during New Game and Leave Town. Two reported incidents coincided with NVIDIA display-driver recovery; one recorded Vulkan `VK_ERROR_DEVICE_LOST` at `vkWaitForFences`. The underlying trigger remains unknown.

The owner later noted that an Xbox controller was connected but unused during testing and believes it may automatically power off after roughly 15 minutes of inactivity. This is a useful **unconfirmed hypothesis/confounder**, not an established cause: the owner did not confirm that the controller powered off at the exact time of either incident, and there is no evidence yet connecting controller power-down or device-removal handling to the Vulkan device loss.

When this is revisited as a focused stability task, retain the same graphics/game baseline and log controller connection/activity state and exact timestamps. Compare a controller actively used, connected but idle, and disconnected before launch. Correlate any controller disconnect event with the game support report, Vulkan error and Windows display-driver recovery. Do not blame the controller or change Vulkan synchronization without reproducible evidence.

## Full-card Info viewer — all available cards

**Desired outcome:** Every card available in the game should have a high-quality, close-up Info view that shows the complete authentic card face. This is a future screen/presentation requirement, not a completed feature or part of the current mouse-input bug fix.

The viewer must present all applicable card elements clearly:
- Full original artwork and card frame.
- Exact card name/title.
- Mana cost and symbols.
- Type line.
- Complete rules text, including all line breaks/paragraphs needed for readability.
- Power/toughness or other card-specific stats and printed elements.

### Technical investigation

Audit the source card faces, runtime texture mapping, card metadata/text resources, render targets, internal resolution, texture sampling/filtering and Info-panel layout. Determine which parts of each card are baked into a texture and which are rendered from data.

Do not simply enlarge a low-resolution full-card image and call it HD. Do not use AI to regenerate printed text when it changes or corrupts characters, symbols, punctuation, line wrapping or wording. Do not invent text.

Where the game has verified text/data available, evaluate rendering that text cleanly at a suitable resolution while retaining the authentic card layout, frame and artwork. Consider enhancing the artwork region separately from the printed text and symbols, but only when exact mapping and fidelity can be verified. Preserve the original as a fallback whenever reconstruction is uncertain.

### Complete-set requirement and validation

This requirement applies to **every card available in the game**, not only a curated set of representative examples. Build an inventory/mapping check that identifies every card and whether its Info view uses the improved path. Include visual checks for:
- Short and long rules text.
- Small mana symbols and punctuation.
- Multi-line card names and type lines.
- Power/toughness and other stats.
- Unusual card frames, artwork proportions and text layouts.

Check the result at realistic gameplay display sizes, not only enlarged editor previews. Printed text must be crisp, correctly scaled and comfortably readable without avoidable pixelation.

### Widescreen presentation

Keep each card's authentic portrait aspect ratio. In 16:9 Expanded, use the additional horizontal space around the card for a balanced composition, supporting information or margins as appropriate. Do not stretch a card face to fill the widescreen viewport. Keep 4:3 Original readable and functional.

Do not mark this requirement complete until every available card is accounted for and exact text/symbol fidelity and visual legibility checks pass. If some cards cannot be faithfully improved because suitable source data is unavailable, document those specific limitations and preserve their originals rather than fabricating content.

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
