# Edit the Training invitation

This tool turns one editable line into a local Dreamcomp mod. It covers the second line of the invitation that appears when you choose **Training** in town on English v1.2. The original first line and the Yes and No choices keep their existing behavior.

## Export and edit

1. Use a Windows build with Dreamcomp's **Mods** tab and get the editor from the editable text source branch. Find the profile folder with its `settings.ini` and your imported `game.mtgdisc`. Use the Dreamcomp source supplied with the player for `--dcdisc`.
2. Export the line into that profile. The tool reads it from your local import and checks that the QUEST module matches English v1.2.

   ```powershell
   python scripts/Edit-TrainingDialogue.py export "PATH-TO-PROFILE" `
     --imported-disc "PATH-TO-PROFILE\Imported Game\game.mtgdisc" `
     --dcdisc "PATH-TO-DREAMCOMP\engine\tools\dcdisc"
   ```

3. Open `training-invitation.txt` in Notepad. Keep one line of up to 18 ASCII characters. Use letters, digits, internal spaces and `. , ! ? '`. For example, try `Ready to learn?`. Save as UTF-8.
4. Close the game if it is open. Run `build` to validate the edit and write a private replacement to `mods\training-dialogue\MODULE\QUEST.BIN` under your profile.

   ```powershell
   python scripts/Edit-TrainingDialogue.py build "PATH-TO-PROFILE" `
     --imported-disc "PATH-TO-PROFILE\Imported Game\game.mtgdisc" `
     --dcdisc "PATH-TO-DREAMCOMP\engine\tools\dcdisc"
   ```

5. Open the Dreamcomp **Mods** tab, enable `training-dialogue`, then save the setting and relaunch Play. If you already use a mod that replaces `MODULE/QUEST.BIN`, the first enabled one wins. Choose **Training** in town. You can leave the invitation without starting a match.

Run `check "PATH-TO-PROFILE"` if you only want to validate the text. Export preserves an existing edit. Build preserves the last valid replacement if the new edit fails validation. Run `build` again after a change, then restart the player. Disable the mod to use the original line. This workflow preserves the imported disc and uses the same local game build. Keep the exported text, generated module and captures on your PC.

For the exported five-color table, see [Edit the starter deck labels](EDIT-STARTER-DECK-LABELS.md).
