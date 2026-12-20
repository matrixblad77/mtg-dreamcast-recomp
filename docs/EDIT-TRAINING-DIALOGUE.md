# Edit the Training dialogue

This tool turns two editable lines into one local Dreamcomp mod for English v1.2. The **Training** greeting and the later invitation each have one verified editable line. The other lines and menu choices keep their existing behavior.

## Export and edit

1. Use a Windows build with Dreamcomp's **Mods** tab and get the editor from the editable text source branch. Find the profile folder with its `settings.ini` and your imported `game.mtgdisc`. Use the Dreamcomp source supplied with the player for `--dcdisc`.

   You can run the examples with the Windows player's bundled Python. Replace `python` with `& "PATH-TO-WINDOWS-PLAYER\python\python.exe"` in PowerShell. Extract the matching **Corresponding Source** ZIP to find its `dreamcomp\engine\tools\dcdisc` folder.
2. Export the greeting into that profile. The tool reads it from your local import and checks that the QUEST module matches English v1.2. Use `--line invitation` to export the later prompt, or run both commands to edit both lines.

   ```powershell
   python scripts/Edit-TrainingDialogue.py export "PATH-TO-PROFILE" --line greeting `
     --imported-disc "PATH-TO-PROFILE\Imported Game\game.mtgdisc" `
     --dcdisc "PATH-TO-DREAMCOMP\engine\tools\dcdisc"
   ```

3. Open `training-greeting.txt` or `training-invitation.txt` in Notepad. Keep one line per file with up to 18 ASCII characters. Use letters, digits, internal spaces and `. , ! ? '`. For example, try `here for practice` in the greeting or `Ready to learn?` in the invitation. Save as UTF-8.
4. Close the game if it is open. Run `build` to validate the edit and write a private replacement to `mods\training-dialogue\MODULE\QUEST.BIN` under your profile.

   ```powershell
   python scripts/Edit-TrainingDialogue.py build "PATH-TO-PROFILE" `
     --imported-disc "PATH-TO-PROFILE\Imported Game\game.mtgdisc" `
     --dcdisc "PATH-TO-DREAMCOMP\engine\tools\dcdisc"
   ```

5. Open the Dreamcomp **Mods** tab, enable `training-dialogue`, then save the setting and relaunch Play. If you already use a mod that replaces `MODULE/QUEST.BIN`, the first enabled one wins. Choose **Training** in town. Stop at the greeting to check the first edit, or advance to the invitation to check the second. You can leave without starting a match.

Run `check "PATH-TO-PROFILE"` if you only want to validate the text. Export preserves existing edits. Build reads both files when present and preserves the last valid replacement if either edit fails validation. Rename one text file and rebuild to restore that line while keeping the other edit. Disable the mod to restore both. This workflow preserves the imported disc and uses the same local game build. Keep the exported text, generated module and captures on your PC.

## Writing another language

You can write your own translation of the two supported lines with the permitted characters. For example, `Hora de practicar.` fits the 18-character limit without requiring another font. Check the result in the scene, since an 18-character line can still look different in a proportional font.

An entire language pack needs more verified dialogue and menu fields, an encoding and font that can display its characters, and checks for line breaks, control codes, text box widths and image-based text. Accents and other scripts need glyph and encoding work before they can be supported. The current guide covers two fixed dialogue fields. Card rules text and card stats have their own formats and need separate verification.

For the exported five-color table, see [Edit the starter deck labels](EDIT-STARTER-DECK-LABELS.md).
