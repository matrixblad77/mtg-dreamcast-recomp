# Tutorial video enhancement: owner-side project and future Codex handoff

## Current state — not a near-term game task

This is a side project the owner is doing alongside the main recomp work. The immediate priorities remain getting the base game stable, completing campaign/testing work and addressing other planned features. **Do not rush this into the game or start integration until the owner explicitly says the media is ready and requests it.**

The five source tutorials are:

- `TUTOR A1.SFD`
- `TUTOR A2.SFD`
- `TUTOR A3.SFD`
- `TUTOR A4.SFD`
- `TUTOR A5.SFD`

The owner is using the **English-patched Dreamcast videos** as the base because their English subtitles are already hard-coded into the picture. These source videos retain the original Japanese voice-over/audio; the English patch added subtitles and did not replace or dub the original audio.

Current media preparation:
- AI has translated/converted the Japanese narration into English.
- The English audio is currently being cleaned. It has **not yet been added to the video files**.
- AI video enhancement/upscaling is also part of the owner's ongoing work; do not assume the final enhanced video files are ready.
- The owner does not speak Japanese. The English translation was produced by AI and has not been independently verified by a Japanese speaker, so its accuracy is not guaranteed.
- Because the English subtitles are burned into the English-patched source videos, they will remain as-is and will not match the new English narration exactly. The owner accepts that mismatch.

This is an unofficial, AI-assisted fan project. Do not describe the narration as an official translation or claim perfect accuracy.

## Intended viewing choices, if integration proves feasible

The desired enhanced presentation is **Enhanced English**:
- AI-enhanced/upscaled tutorial picture.
- Cleaned AI-generated English narration, based on the original Japanese voice recordings.
- Existing hard-coded English subtitles retained, even though their wording/timing may not exactly match the AI narration.

The owner would also like a way to choose **Original Dreamcast (Japanese audio + English subtitles)**:
- Original English-patched Dreamcast video at its original Dreamcast quality.
- The original Japanese voice-over/audio remains intact.
- The English subtitles added by the patch remain hard-coded into the picture.
- This mode deliberately keeps the Japanese audio; it does not mute or replace it.

The intended default after the enhanced files are supplied, installed and verified is **Enhanced English**. Until then, the game should keep its current tutorial playback behavior.

## Preferred implementation: runtime setting, not a mod

A persistent in-game setting is the preferred solution because selecting how tutorials are presented is a normal player preference. It should not require a separate mod workflow or recompiling the executable every time the player changes modes.

However, do not assume this is technically possible before inspecting the project:
- Determine how the first-time disc import stores tutorial videos and how the native player locates/streams them after compilation.
- Establish whether both video sets can be made available in the player's local game-data area and selected at runtime.
- Determine whether video/audio selection can be controlled by a persistent settings value without changing generated native code or requiring a rebuild.
- Do not presume the video assets are embedded in the executable or, conversely, that they are already external at runtime.

If runtime selection is cleanly supported, implement a persistent setting with **Enhanced English** and **Original Dreamcast (Japanese audio + English subtitles)** modes. Make Enhanced English the default only after the complete converted set is installed and verified, and preserve the original path as a selectable alternative and fallback.

If runtime selection is not cleanly supported, stop after a focused technical investigation and explain the least complicated alternatives. Do not automatically create a mod, compile-time switch, first-build choice or more complicated installer. Ask the owner before choosing a mod-based or rebuild-dependent fallback.

## When the owner authorizes integration

Wait until the owner supplies the completed media and explicitly says to begin. Then:

1. Inspect the exact A1–A5 files. Identify actual containers, codecs, dimensions, frame rates, audio layout and playback constraints; do not infer formats from the source `.SFD` names.
2. Inspect the import/build/player path and write down where original and enhanced media would live. Keep source disc data unchanged.
3. Confirm the enhanced files contain the expected AI-upscaled visuals and cleaned English narration.
4. Integrate through the local game-data workflow where possible. Do not require users to overwrite their original disc or rebuild the native executable just to change the viewing preference.
5. Preserve the original English-patched Dreamcast video as the alternate mode, with its original Japanese voice-over/audio and burned-in English subtitles. Do not mute or remove its Japanese audio.
6. Keep the English subtitles as provided. Do not rewrite, replace or retime them merely to match the AI narration.
7. Test all five tutorials in both modes, including video playback, subtitle display, audio behavior, setting persistence, and fallback when enhanced media is missing or invalid. Confirm that the Original Dreamcast mode plays the original Japanese audio with the hard-coded English subtitles.
8. Verify the current/default behavior still works when the enhanced files have not been supplied or installed.
9. Record exact build, media version and outcomes. Do not call the feature complete, verified or released until all applicable checks pass.

## Media handling

Original game videos and all extracted or converted derivatives (AI-upscaled clips, English audio, subtitle/video composites and other game-derived assets) must remain in the owner's local workflow. **Do not commit them to GitHub or include them in public release archives.** Commit only the code, settings, tests and documentation needed to use media supplied locally by the user.

Keep original game and patch files intact; use working copies.
