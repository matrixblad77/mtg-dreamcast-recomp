# Edit the PC Sound tab text

The **Sound** tab in the Dreamcomp PC launcher and the in-game settings overlay uses the same editable text file. This development feature covers the tab name, volume label and help, mute label, clipping label, option names and clipping help. The labels are separate from the actual audio settings and game-side dialogue.

## Make a local copy

1. Use a build that includes the Sound text patch. The Windows source setup script applies it to the pinned Dreamcomp checkout before building.
2. Find the profile folder containing that build's `settings.ini`. Copy [the English example](../examples/frontend-text.ini) into that folder as `frontend-text.ini`. If a file with that name already exists, open it and copy in just the keys you want to add.
3. Open the profile's `frontend-text.ini` in Notepad. Keep the name on the left of `=` and change the text on the right. Save as UTF-8. For example, `sound.tab = Audio` renames the tab to Audio in both menus.
4. Restart Play and open the Sound tab from the PC launcher or the Esc settings overlay. The build reads the profile's file directly. You can change this file again without rebuilding or reimporting.

English is the default. The example starts in English and works for English wording fixes or for writing a translation. You can draft a translation manually or with AI and review it in the running menu. Give an AI the authored example file if you want help with these PC labels. Keep imported game data and extracted text local. Use characters that the installed menu font can display.

Each value is one line of plain text. Labels accept up to 96 UTF-8 bytes and help accepts up to 600. Missing, empty or invalid entries use the built-in text. Removing the file restores the defaults. This file lives beside `settings.ini` and needs no entry in Mods.

For story dialogue, use the [local dialogue mod workflow](EDIT-TRAINING-DIALOGUE.md). A future language pack can ship frontend text and supported game-text tables together while keeping the two load paths separate.
