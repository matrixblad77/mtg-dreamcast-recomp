# Graphics quality and presentation

**v0.9.18-beta · Windows 10 qualification.** The HD texture milestone is complete. Use Original textures for routine comparisons.

## Current observations

- The game already offers **4:3 Original** and **16:9 Expanded** for supported scenes.
- The update corrected the brief return to narrow framing at the 16:9 Training coin flip. Original 4:3 and centered card panels passed targeted checks.
- Additional HUD spacing remains optional. Preserve safe margins and pointer alignment.
- **FSR 1 (experimental)** remains an optional, off-by-default scaling filter. Earlier project tests reported some texture softening and no consistent speed benefit; broader representative testing is still needed.
- The decode cache passed all 65,536 opcode comparisons and recorded execution checks. It uses 1 MiB and saved 17.1% of interpreter time across 16 expensive calls. This figure measures interpreter time only.

## Presentation and frame pacing

Open **Graphics → Presentation Mode**, select **Standard (FIFO)**, **Mailbox** or **V-Sync Off (Immediate)**, apply and restart. FIFO is the default and fallback. If Mailbox is unavailable, check the active mode below the requested choice. Standard and Mailbox synchronize presentation. Immediate may tear and leaves the frame cap unchanged. Immediate passed a short world-map check, with persistence and fallback tested separately in a settings harness. The Windows 10 menu and Vulkan startup logs subsequently confirmed FIFO → Immediate → Mailbox → FIFO. Apply kept the current mode active until restart. Frame rate and guest timing remain independent.

Unsupported-surface fallback passed simulation. Physical fallback and wider hardware compatibility remain open. With Immediate active, a Windows desktop capture was black while internal captures showed the town. A physical display check confirmed visible output in Original 4:3 with Immediate active on this system. Tearing and latency remain unmeasured.

On one i5-7600K and RTX 2080 SUPER at 1080p/60 Hz, 2× internal resolution, 60 FPS cap and exact guest timing, comparable world-map runs recorded:

| Measurement | FIFO | Mailbox |
|---|---:|---:|
| 95th percentile interval | 30.01 ms | 18.09 ms |
| Intervals over 24 ms | 554 | 20 |
| Offscreen fence waits over 15 ms | 497 | 0 |

These short runs included cursor movement. Results vary by system and workload. Later samples showed the game thread ready but waiting for CPU time during some spikes. Town exit also included a guest disc-loading sequence that repeated the previous image. These are separate observations.

## Internal scaling at 1080p

With Original textures and FSR Off, the same menu and card route ran at 2× (1708×960), 3× (2560×1440) and 4× (3414×1920). All presented to 1080p SDR. At 3× and 4× the renderer downsamples the image. In these stills 3× smoothed edges compared with 2× and 4× offered little additional card detail. The 4× run included temporary geometry logging that affected timing. These results do not establish sustained performance or higher display resolution support.

Town geometry extended outside the centered region. Map samples contained only one polygon reaching both outer boundaries. Retain centered framing until complete scenery, hit testing and safe margins are verified.

## Isolated visual checks at 1080p

Opening the horizontal crop exposed extra town scenery but left a visible portrait cutoff at the old boundary. The map retained side bars. A command-menu preview widened one town and restored centered framing for the departure portrait. The menu is shared across towns and the width changed abruptly. Keep both town and map centered. The map pointer showed location feedback after movement.

### Anti-aliasing in v0.9.18-beta

**Graphics → Anti-Aliasing** starts Off. Choose FXAA or SMAA and Apply. Both are experimental. Enabling FSR 1 bypasses both even when the image exceeds the output size. The PC overlay uses a separate pass.

**Anti-Aliasing Coverage** defaults to Preserve Card Clarity. It filters supported 16:9 battlefields and skips recognized card views. Original HUD lettering can still change. Full Game permits filtering direct game renders, including cards and menus. Artwork and printed rules may soften. Uploaded frames bypass filtering. SMAA also skips mismatched output shapes.

At 1080p with 3× and Mailbox, the revised pass changed coin and HUD edges while bypassing the sampled hand and card view. The printed text and illustration on Hero’s Resolve matched pixel for pixel. An earlier deck editor check with Ardent Militia also matched. Some HUD lettering looked rougher with FXAA at 3×. Leave it Off if you prefer the downsampled image. Across 1,785 Training intervals per setting, excluding ten frames on either side of each still and the capture itself, p95 was 17.88 ms Off and 17.97 ms On. These short runs cannot establish a sustained frame rate.

If performance is limited, start at Original or 2× with both filters Off. Compare FXAA at the same scale before increasing resolution. With headroom, try 3× first for downsampling. These are starting points. At 2× the Hero's Resolve face matched pixel for pixel. FXAA affected HUD lettering. Across 1,848 Training intervals per run, p95 was 17.89 ms Off and 18.05 ms On. Only On included mouse movement, so these figures cannot isolate filtering cost.

The previous FXAA toggle saved Off → On → Off across Apply and restart checks. The help displayed 3× — 2560×1440. A 256-case check of the shader selection conditions covered FSR 1 precedence, uploaded images, protected cards, overlays and zero-width expansion margins. This checks CPU decisions only. FSR 1 remains experimental.

### Remaining compatibility checks

The new graphics features have no AMD result yet. A short future Windows 11 check should verify FIFO startup, requested and active Mailbox mode or fallback, a Training coin flip, mouse feedback and one readable card with AA toggled. Check audio counters and clean exit. No campaign play is needed.

### SMAA 1x

The [reference High preset](https://github.com/iryoku/smaa/tree/71c806a838bdd7d517df19192a20f0c61b3ca29d) runs after scaling. Each of two frame slots has its own scene, edge, blend-weight and lookup images. The measured total image allocation was 51.0 MiB at 1080p for both scales. Other allocations and driver overhead are additional. Filtering requires an eligible direct render and a matching output aspect. Unsupported resources fall back to the ordinary image. The existing FXAA preference is honored until an explicit new selection is saved.

At 2× and 3×, the sampled hand and Hero’s Resolve card-face crops matched Off pixel for pixel. Coin edges and HUD lettering changed. Try 3× with AA Off first if performance allows. At 2×, compare SMAA for smoother outlines against FXAA or Off for a lighter configuration. Small improvements may be hard to see after downsampling.

| 1080p Training run | Median | p95 | p99 | Maximum |
| --- | ---: | ---: | ---: | ---: |
| 3× SMAA | 16.81 ms | 17.83 ms | 19.59 ms | 140.89 ms |
| 2× SMAA | 16.79 ms | 18.11 ms | 31.81 ms | 44.15 ms |

These short samples omit still-capture windows. The 2× run used controller input and the 3× run included mouse movement. The initial 3× spike occurred on frame 4808. Preparing both slots at startup took 45 ms in a subsequent validation run. That frame took 17.29 ms under different cache and diagnostic conditions. This does not establish sustained performance or isolate GPU cost.

The diagnostic presented-image capture triggered swapchain ownership errors during validation. A capture-free repeat with the validation layer loaded recorded 727 filtered frames and no validation messages. Treat the images as local comparison evidence only. This version disables that developer flag. Normal game-only screenshots use a separate path.

In a separate 1080p Windows 10 Training run with 3×, Mailbox and Preserve Card Clarity, both slots took 14.97 ms to prepare before guest execution. The first filtered interval took 17.24 ms with a fresh profile and existing driver caches. Across 860 intervals around the opening, median was 16.75 ms, p95 was 18.02 ms and maximum was 40.09 ms. The hand view bypassed filtering. No audio drops, underruns or guest traps were recorded.

### Final coverage checks

On Windows 10 with 1080p SDR output, the physical display showed the title screen with Immediate active in 4:3. Desktop capture alone was unreliable. Windowed and borderless changes recreated the swapchain with Mailbox active. The menu retained coverage when AA was turned Off. FSR 1 bypassed SMAA at 854×480, and switching back to 3× with FSR Off restored SMAA.

With Full Game selected, the SMAA pass ran on the Training hand and Hero’s Resolve. Its printed rules were readable. This mode intentionally permits changes to card pixels. Timing includes load and scheduling variation.

| Full Game sample at 3× | Intervals | Median | p95 | p99 | Maximum |
| --- | ---: | ---: | ---: | ---: | ---: |
| Training from the coin flip through the card face | 2,250 | 16.79 ms | 17.86 ms | 19.69 ms | 44.44 ms |
| World map after loading | 910 | 16.76 ms | 17.75 ms | 19.92 ms | 38.26 ms |
| Deck editor and card information | 1,700 | 16.72 ms | 18.01 ms | 26.37 ms | 41.23 ms |

The map remained centered. The editor route reached Ardent Militia information. Neither route recorded guest traps, audio drops or underruns. The Training run used Vulkan validation. These are guest-frame intervals, not display scanout times or a controlled AA speed comparison.

## Optional further anti-aliasing research



Confirm attachment formats, supported sample counts and resolve costs before considering multisampling.

- **MSAA:** Check supported 2×/4× sample counts for the relevant render targets. It may smooth polygon geometry edges, but does not solve every source of texture, sprite or post-process aliasing. Check resolve behavior, memory/bandwidth cost and compatibility with the current rendering path.
- **FXAA** remains an inexpensive option to compare with downsampling at the same internal resolution.
- **SMAA** can change small lettering. Prefer Off if neither method improves your image.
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

The test system with an i5-7600K / RTX 2080 Super PC is a useful test system, but its CPU can be a limiting factor. Report what was measured on that system separately from estimates for other hardware. Do not infer broad hardware performance from this one PC.

Prioritize stable gameplay, frame pacing and audio over a higher average FPS number alone. Keep the existing 4× texture default and avoid making a universal FSR, high-resolution or AA default without evidence.

## 16:9 transition and HUD presentation

Retain the verified match-start viewport correction. Check remaining scene changes, HUD margins, text, pointer alignment and original proportions across supported scenes.

Evaluate whether selected HUD elements should use more of the widescreen area. Prefer deliberate anchoring and consistent safe margins over simply moving everything to the physical screen edge. Preserve card proportions, text legibility, menus and the original 4:3 presentation.

## Further presentation work

Keep full card faces in their original proportions. Check artwork, symbols, type, costs, printed rules and power/toughness before changing sampling or layout. The Beta checks covered representative cards. A complete card survey remains separate.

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
