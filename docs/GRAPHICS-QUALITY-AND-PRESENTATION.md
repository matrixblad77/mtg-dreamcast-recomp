# Graphics quality and presentation

**In development after v0.9.17-beta.** The HD texture milestone is complete. Use Original textures for routine comparisons.

## Current observations

- The game already offers **4:3 Original** and **16:9 Expanded** for supported scenes.
- The candidate corrected the brief return to narrow framing at the 16:9 Training coin flip. Original 4:3 and centered card panels passed targeted checks.
- The owner is considering whether some HUD/interface elements should use more of the additional horizontal space in 16:9. This is undecided and should be evaluated rather than assumed.
- **FSR 1 (experimental)** remains an optional, off-by-default scaling filter. Earlier project tests reported some texture softening and no consistent speed benefit; broader representative testing is still needed.
- The decode cache passed all 65,536 opcode comparisons and recorded execution checks. It uses 1 MiB and saved 17.1% of interpreter time across 16 expensive calls. This figure measures interpreter time only.

## Presentation and frame pacing

In the candidate, open **Graphics → Presentation Mode**, select **Standard (FIFO)** or **Mailbox**, apply and restart. FIFO is the default and fallback. If Mailbox is unavailable, check the active mode below the requested choice. Both modes synchronize presentation. Frame rate and guest timing remain independent.

The Windows 10 menu test confirmed both switches and persistence across three launches. Unsupported-surface fallback passed simulation. Physical fallback and wider hardware compatibility remain open.

On one i5-7600K and RTX 2080 SUPER at 1080p/60 Hz, 2× internal resolution, 60 FPS cap and exact guest timing, comparable world-map runs recorded:

| Measurement | FIFO | Mailbox |
|---|---:|---:|
| 95th percentile interval | 30.01 ms | 18.09 ms |
| Intervals over 24 ms | 554 | 20 |
| Offscreen fence waits over 15 ms | 497 | 0 |

These short runs included cursor movement. Results vary by system and workload. Later samples showed the game thread ready but waiting for CPU time during some spikes. Town exit also included a guest disc-loading sequence that repeated the previous image. These are separate observations.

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

Retain the verified match-start viewport correction. Check remaining scene changes, HUD margins, text, pointer alignment and original proportions across supported scenes.

Evaluate whether selected HUD elements should use more of the widescreen area. Prefer deliberate anchoring and consistent safe margins over simply moving everything to the physical screen edge. Preserve card proportions, text legibility, menus and the original 4:3 presentation.

## Additional owner testing observations — December 28, 2026

Historical reports from an earlier beta. See the measurements above for subsequent checks.

### Mouse coverage and input separation

- The main-menu and Yes/No mouse-click fix worked in the owner's reported test.
- Mouse interaction was still missing or inconsistent in New Game / Choose Starting Deck, its confirmation/Info panel, Town and the free-roam world map. The mouse wheel could change the selected starting deck.
- **Point at deck actions (experimental)** appeared to enable Town mouse behavior in one run, but follow-up ON/OFF tests still reported missing mouse interaction in the same areas. Do not treat this setting as the global free-cursor/map-navigation switch or make it ON by default without proving its scope.
- Test each screen and input pathway independently, and preserve the working main-menu and Yes/No fix.

### Performance reports requiring diagnosis

- Mouse movement over world-map areas caused substantial slowdown in one run.
- Opening Training's **Field** view reportedly dropped to approximately 5 FPS even with no cards in play.
- Later map checks found stalls with and without motion. The Field report still needs a targeted reproduction.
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
