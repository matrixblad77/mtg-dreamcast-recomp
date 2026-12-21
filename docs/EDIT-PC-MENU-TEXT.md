# Edit Dreamcomp's PC menu text

Dreamcomp's PC launcher and the in-game **Esc/Select overlay** read the same editable file. Windows 10 checks verified edited captions on all six main tabs in both places. The original Dreamcast **Options** screen has its own [game text and texture notes](EDIT-ORIGINAL-OPTIONS.md).

## Make a local copy

1. Use a build that includes the frontend text patch. The Windows source setup script applies it to the pinned Dreamcomp checkout before building.
2. Find the profile folder containing that build's `settings.ini`. Copy [the English example](../examples/frontend-text.ini) into that folder as `frontend-text.ini`. If a file with that name already exists, open it and copy in just the keys you want to add.
3. Open the profile's `frontend-text.ini` in Notepad. Keep the name on the left of `=` and change the text on the right. Save as UTF-8. For example, `sound.tab = Audio` renames the tab to Audio in both menus.
4. Restart the player and open the tab you edited in the launcher or the Esc/Select overlay. The build reads the profile's file directly. You can change the file again without rebuilding or reimporting.

## Labels and options

The example groups General, Controls, Graphics, Sound, Mods, Trophies and shared captions in one file. Find the tab you want and copy the entries you plan to edit.

- `graphics.tab` changes the tab name. `graphics.scale.label` changes the Resolution row and `graphics.scale.option.2` changes the displayed 2x choice.
- `graphics.scale.help` changes the description. `graphics.scale.current` changes the prefix before the live size. Dreamcomp fills in the dimensions from the selected settings.
- `general.fps.option.auto` changes the displayed Auto choice. The key suffix `auto` still selects the same setting.
- `panel.*` and `launcher.*` cover shared buttons and listed status messages. Controls pages, Mods and Trophies have dedicated keys in the example.

The file changes display text. Device names, button glyphs, mod-supplied descriptions and some diagnostic messages have their own sources. Controller behavior and card content are separate.

English is the default. The example starts in English and works for English wording fixes or for writing a translation. You can draft a translation manually or with AI and review it in the running menu. Give an AI the authored example file if you want help with these PC labels. Keep imported game data and extracted text local. Use characters that the installed menu font can display.

Each value is one line of plain text. Most captions accept up to 96 UTF-8 bytes. Help text and the listed long messages accept up to 600. Missing, empty or invalid entries use the built-in text. Removing the file restores the defaults. This file lives beside `settings.ini` and needs no entry in Mods.

For text from the original game, use the [local dialogue mod workflow](EDIT-TRAINING-DIALOGUE.md) for its verified scenes. A future language pack can ship frontend text and supported game-text tables together while keeping those load paths separate.
