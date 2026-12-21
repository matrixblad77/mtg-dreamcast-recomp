# Edit the Training dialogue

The English v1.2 **Training** table exports 11 fields to one local Dreamcomp mod. It covers the greeting, explanation, invitation, both invitation responses, the deck-selection question and the ready line. The game keeps its line breaks, format commands, invitation glyph and choice behavior.

## Export and edit

1. Use a Windows build with Dreamcomp's **Mods** tab and get the editor from the editable text source branch. Find the profile folder with its `settings.ini` and your imported `game.mtgdisc`. Use the Dreamcomp source supplied with the player for `--dcdisc`.

   You can run the examples with the Windows player's bundled Python. Replace `python` with `& "PATH-TO-WINDOWS-PLAYER\python\python.exe"` in PowerShell. Extract the matching **Corresponding Source** ZIP to find its `dreamcomp\engine\tools\dcdisc` folder.
2. Export the Training dialogue and setup prompts to `training-dialogue.tsv` in that profile. The tool reads the text from your local import and checks that the QUEST module matches English v1.2.

   ```powershell
   python scripts/Edit-TrainingDialogue.py export "PATH-TO-PROFILE" --bulk `
     --imported-disc "PATH-TO-PROFILE\Imported Game\game.mtgdisc" `
     --dcdisc "PATH-TO-DREAMCOMP\engine\tools\dcdisc"
   ```

3. Open `training-dialogue.tsv` in Notepad. Keep the header, the IDs in the first column, the byte limits in the second column and the tabs between them. Edit the text in the third column only. The rows have limits from 5 to 28 bytes. Use ASCII letters, digits, internal spaces, and the punctuation shown in the export. Save as UTF-8.
4. Close the game if it is open. Run `build` to validate the edit and write a private replacement to `mods\training-dialogue\MODULE\QUEST.BIN` under your profile.

   ```powershell
   python scripts/Edit-TrainingDialogue.py build "PATH-TO-PROFILE" --bulk `
     --imported-disc "PATH-TO-PROFILE\Imported Game\game.mtgdisc" `
     --dcdisc "PATH-TO-DREAMCOMP\engine\tools\dcdisc"
   ```

5. Open the Dreamcomp **Mods** tab, enable `training-dialogue`, then save the setting and relaunch Play. If you already use a mod that replaces `MODULE/QUEST.BIN`, the first enabled one wins. Choose **Training** in town and advance through the introduction. You can leave at the invitation without starting a match.

Run `check "PATH-TO-PROFILE" --bulk` if you only want to validate the table. Export preserves existing edits. Build preserves the last valid replacement if any row fails validation. To restore a single row, export a stock copy into a different folder and copy that row's text back before rebuilding. Disable the mod to restore all stock text. The earlier one-line files still work with `--line greeting` or `--line invitation` during export and the commands without `--bulk`. Pick one input format when building. Existing seven-row tables still build. To add the four setup rows to an existing edit, export into a separate folder and copy your prior edits into the new table. Keep the exported text, generated module and captures on your PC.

All 11 exported fields have rendered with edits on Windows 10. The setup check displayed both edited invitation responses, the deck-selection question and the ready line. It stopped at the ready line before starting the duel.

## Edit the mulligan question

The duel-opening table covers the original mulligan question, first main-phase hints, the three Skip menu choices, the second main-phase Pass label and the shared step hint. The coin-toss buttons **Go First** and **Go Second** use artwork. Turn-order and mulligan help strings were located in the module and did not appear on the verified Training path. The table covers the plain text used on the verified route.

Set `$profile`, `$disc` and `$reader` to the local profile, import and disc reader from the steps above.

```powershell
$tool = '.\scripts\Edit-TrainingDialogue.py'
python $tool export $profile --imported-disc $disc --dcdisc $reader --opening
notepad (Join-Path $profile 'duel-opening.tsv')
python $tool check $profile --opening
python $tool build $profile --imported-disc $disc --dcdisc $reader --opening
```

Enable **training-dialogue** and relaunch. This writes a local `MODULE/DUEL.BIN` replacement alongside the existing text mod. Training is the verified route through the shared duel module. Choose **Go First** after the toss and use the original Back action from the opening hand to see the question before playing a card.

## Edit the first main-phase prompts

Use the same `duel-opening.tsv` commands above. The new rows control the action prefix in the information strip, the first main-phase destination, the Hand hint and the three Skip menu choices. The action prefix and Skip choices may also appear on later turns. The table preserves the phase placeholder, button glyphs and choice markers. Existing one-row, seven-row, nine-row and eleven-row tables still build. Export a fresh copy to get the new rows before copying over your earlier edits.

After the coin toss, keep the opening hand and wait for the first main phase. Highlight Hand to see its hint. Open and dismiss the Skip menu to check its three edited choices without passing the turn. The original command tiles and phase banners use separate artwork.

## Edit the combat and end-phase prompts

Use the same `duel-opening.tsv` file. Edit `phase.step` to change the shared information-strip phrase shown when passing a combat or end-phase step. The same phrase can appear in other steps. Edit `main-phase.second` to change the phrase shown in the Pass hint during the second main phase. The phase banners and original command artwork are outside the table.

To preview these rows, keep the opening hand in Training, pass through combat without playing or attacking with any cards, and stop at the first end phase before passing to the opponent.

## Edit the opponent-turn command hints

Use the same `duel-opening.tsv` file. The `command.field` and `command.resign` rows change the information-strip text shown while highlighting Field and Resign. The existing `phase.step` and `skip.opponent-end` rows also apply to opponent-turn prompts. These fields are shared with other turns. The illustrated turn banner and command tiles use artwork.

To preview the wording in Training, pass your first turn without playing a card. When the game gives you priority on the opponent’s turn, highlight the commands and open the Skip menu without choosing an action.

## Edit upkeep and draw-step hints

The `phase.step` row controls the shared Pass wording at Upkeep Step. The `draw.resolve` row controls the Resolve Stack information hint shown when the draw is pending in Draw Step. Edit both with the same export, check and build commands above. The upkeep edit rendered on Windows 10. The edited draw hint also rendered in the original information strip on Windows 10. The check stopped with the draw pending. The illustrated step headings and command tiles are outside the table.

## Edit the resign confirmation

The `command.resign-confirm` row edits the question shown when you select Resign in the original duel menu. The existing `command.resign` row edits the information hint shown while highlighting the action. Build with the same `--opening` commands. Open the confirmation in Training and use Back to dismiss it. The released twelve-row table still builds. Export a fresh table to get the new row in this draft.

## Writing another language

You can translate the supported rows within the permitted characters and each row's byte limit. For example, `Hora de practicar.` fits an 18-byte row. Check the result in the scene. Character count and rendered width can differ.

The planned layout is one Dreamcomp mod per translation pack, with tables grouped by scene or resource. The build for that pack would combine all edits to the same game file before Dreamcomp loads it. That gives a Spanish translation or an English fix pack one entry in **Mods**, even when it contains many tables. The Training table combines its dialogue and setup prompts in one entry.

Boss and mission dialogue can use this workflow once their resource, field limits and controls are verified. Spanish accents, `ñ`, and inverted punctuation need verified font and encoding support. The title's **Press Start** lettering was found in a texture and needs a texture workflow. Card Info, notes, rules text and stats need their own format checks.

For the exported five-color table, see [Edit the starter deck labels](EDIT-STARTER-DECK-LABELS.md).
