# Tutorial video enhancement and playback choice

## Current status

**Owner-side media preparation is in progress. Game integration has not happened.** The converted media is not part of the current Windows Beta, and integration or release inclusion is not guaranteed.

The project owner is preparing AI-enhanced versions of the five in-game tutorial videos:

- `TUTOR A1.SFD`
- `TUTOR A2.SFD`
- `TUTOR A3.SFD`
- `TUTOR A4.SFD`
- `TUTOR A5.SFD`

The goal is to improve the poor source-video image quality with AI upscaling and replace the Japanese voice-over with AI-generated English narration. The English voice is being created with the original Japanese recordings as a reference for the vocal character and performance. The existing English subtitles may not match the new English narration exactly in wording or timing. The project owner accepts that mismatch; exact subtitle-to-dub synchronization is not a requirement.

This is fan-made media work, not an official localization or official voice track.

## Intended in-game choices, if integration is feasible

The intended default presentation for the five tutorials is **Enhanced English**:

- AI-upscaled tutorial video.
- AI-generated English narration based on the original Japanese voice recordings.
- Existing English subtitles retained; they are not required to align perfectly with the new narration.

A persistent in-game setting should let the player switch to **Original English-patched**:

- Use the original tutorial videos from the English-patched Dreamcast version.
- Preserve original Dreamcast video quality rather than the AI-upscaled picture.
- Show the English subtitles.
- Do not play the Japanese voice-over in this mode.

The current English-patched tutorial playback path must remain available. Until the converted files and new setting are implemented and verified, the current Beta behavior does not change.

## Codex integration handoff

Do not start this integration merely because the work is listed here. Wait until the project owner supplies the completed converted files and explicitly asks Codex to integrate them.

When authorized:

1. Inspect the exact delivered A1–A5 files and the current game-media loading path. Confirm actual containers, codecs, frame rates, dimensions, audio tracks and any Dreamcast/SFD constraints. Do not infer the converted output format from the original filenames.
2. Determine how to provide the enhanced files through the user's local imported-game-data workflow without modifying the source disc image or requiring users to download copyrighted game media from the repository.
3. Integrate all five tutorial replacements while preserving the original English-patched versions as a separate selectable path.
4. Add a persistent in-game setting for **Enhanced English** and **Original English-patched** tutorial playback. The intended default is Enhanced English when all required converted media is installed and validated.
5. If enhanced media is missing, invalid or unsupported, keep the tutorial playable through the original English-patched path. Do not leave a broken video selection or silently drop a tutorial.
6. Keep the existing English subtitles. Do not rewrite, regenerate or retime them solely to force an exact match with the AI narration; the owner accepts that they may not match perfectly.
7. Test each of A1–A5 in both modes. Confirm the enhanced mode uses the converted video and English audio, and that Original English-patched mode preserves the original Dreamcast-quality video with English subtitles and no Japanese voice-over. Check setting persistence and the fallback path.
8. Record the tested build, media set and results. Do not describe the feature as implemented, verified or released until the in-game checks pass.

## Media and repository handling

The original and converted tutorial videos, extracted FMV, AI-upscaled clips, generated voice tracks, subtitle assets and other game-derived media must stay in the owner's local workflow. **Do not commit these media files to GitHub or include them in public releases.** Commit only the code, settings, tests and documentation needed to use media supplied through the player's local game-data workflow.

Keep the source disc and original media intact. Use working copies for conversion and integration tests.
