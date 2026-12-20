# Edit Dreamcomp's PC menu text

Dreamcomp's PC launcher and the in-game **Esc overlay** read the same editable file. **General** and **Sound** are verified in both places on Windows 10. This applies to the PC menus. The original Dreamcast **Options** screen uses text from the game data and needs its own editor and verification.

## Make a local copy

1. Use a build that includes the frontend text patch. The Windows source setup script applies it to the pinned Dreamcomp checkout before building.
2. Find the profile folder containing that build's `settings.ini`. Copy [the English example](../examples/frontend-text.ini) into that folder as `frontend-text.ini`. If a file with that name already exists, open it and copy in just the keys you want to add.
3. Open the profile's `frontend-text.ini` in Notepad. Keep the name on the left of `=` and change the text on the right. Save as UTF-8. For example, `sound.tab = Audio` renames the tab to Audio in both menus.
4. Restart Play and open General or Sound from the PC launcher or the Esc settings overlay. The build reads the profile's file directly. You can change the file again without rebuilding or reimporting.

## Labels and options

The example lists General's setting labels and choices, the reset action and confirmation, Sound text, and launcher buttons. `general.fps.label` changes the row label and `general.fps.option.auto` changes the displayed Auto choice. The selected value is still `auto`. A `general.fps.help` entry overrides its help text. Use the same `tab.setting` pattern for standard rows in other tabs, such as `graphics.fullscreen.option.true`. Custom screens and status messages may have their own keys or require additional work. Controller binding and card behavior are separate.

English is the default. The example starts in English and works for English wording fixes or for writing a translation. You can draft a translation manually or with AI and review it in the running menu. Give an AI the authored example file if you want help with these PC labels. Keep imported game data and extracted text local. Use characters that the installed menu font can display.

Each value is one line of plain text. Labels accept up to 96 UTF-8 bytes and help accepts up to 600. Missing, empty or invalid entries use the built-in text. Removing the file restores the defaults. This file lives beside `settings.ini` and needs no entry in Mods.

For text from the original game, use the [local dialogue mod workflow](EDIT-TRAINING-DIALOGUE.md) for its verified scenes. A future language pack can ship frontend text and supported game-text tables together while keeping those load paths separate.
