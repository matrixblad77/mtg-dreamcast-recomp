# Dialogue tool release milestone

**5 of 6 steps complete (83%).** This measures the first two-line tool release for Windows 10 and English v1.2. The percentage is scoped to this checklist. Coverage of the game's dialogue and other languages has not been measured.

- [x] Verify the English v1.2 resource and field boundaries for the Training greeting and invitation.
- [x] Export both lines into editable UTF-8 files and check byte limits and control characters before building.
- [x] Build one local mod, combine both changes, and verify rollback and protection of existing edits and imported data.
- [x] Verify the rendered edits in Windows 10 using matched frame captures with a disposable save.
- [x] Write the Notepad editing guide and verify the source-only release candidate using the beta's bundled Python.
- [ ] Finish draft review and publish the dialogue tool release.

[Edit the Training dialogue](EDIT-TRAINING-DIALOGUE.md)

Further dialogue, language-specific glyphs and menus, card text, and card stats each need separately verified formats. An English v1.2 import still provides the source content. Local mods apply after import, so people can write their own supported lines without editing the fan translation patch. The reusable tool and instructions can be shared. Exports, replacement modules, saves, and captures stay local.
