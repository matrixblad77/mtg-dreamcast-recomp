# Dialogue tool release milestone

**5 of 6 steps complete (83%).** This measures the first bulk tool release for Windows 10 and English v1.2. It covers seven spoken lines across the three pages of the Training introduction. Coverage of the game's other dialogue and languages has not been measured.

- [x] Verify the English v1.2 resource and field boundaries for the greeting, explanation and invitation.
- [x] Export the seven lines to one editable UTF-8 table and validate IDs, byte limits and controls.
- [x] Build one local mod and verify rollback and protection of existing edits and imported data.
- [x] Verify the seven rendered edits in Windows 10 at matched frames using a disposable save.
- [x] Write the Notepad editing guide and verify the source-only release candidate using the beta's bundled Python.
- [ ] Finish draft review and publish the dialogue tool release.

[Edit the Training dialogue](EDIT-TRAINING-DIALOGUE.md)

## PC settings text

**2 of 6 shared settings tabs verified in both menus (33%).** General and Sound read `frontend-text.ini` from the profile. Windows 10 checks covered edited General labels, options and the reset confirmation, plus Sound labels, options and help. Representative Graphics, Mods and Trophies rows were checked in the launcher only. Original Dreamcast Options, the remaining PC screens and full controls coverage are outside this count. [Edit PC menu text](EDIT-PC-MENU-TEXT.md)

Bosses, missions, title art, other language glyphs and menus, and card Info, notes, rules text and stats need separately verified formats. **Press Start** was found in a title texture. The planned structure is one mod per translation pack with multiple scene tables, building each replacement game file once from all edits. Local mods apply after import and preserve the English fan patch used as the baseline. The reusable tool and instructions can be shared. Exports, replacement modules, saves and captures stay local.
