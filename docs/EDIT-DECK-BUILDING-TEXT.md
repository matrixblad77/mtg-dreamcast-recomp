# Edit original Deck Building text

The English v1.2 text editor exports eight fields to `deck-building.tsv`. Five have rendered with edits on Windows 10: both Delete confirmation lines, the Exit question, and both Register Deck question lines. The three mapped deck-name fields cover the naming instructions and finish question. They passed field-boundary checks. A direct Rename run reached the name editor, but the three prompts still need an in-game render check.

```powershell
$tool = '.\scripts\Edit-TrainingDialogue.py'
python $tool export $profile --imported-disc $disc --dcdisc $reader --deck
notepad (Join-Path $profile 'deck-building.tsv')
python $tool check $profile --deck
python $tool build $profile --imported-disc $disc --dcdisc $reader --deck
```

Change the last column and save as UTF-8. Keep the row IDs, byte limits and tab separators. The tool changes the local copy of `MODULE/DECK.BIN`, preserves its prompt controls, and keeps the table separate from deck contents, card data and saved deck names. Existing three-row tables still build. To get the new rows, export into a new folder and copy your prior edits into the new table.

Enable **training-dialogue** in Dreamcomp Mods and restart. Deck Building and the existing dialogue tools share this local mod folder. Run the Deck Building build command separately from the Training or mission commands. It updates the Deck Building module and keeps the dialogue module alongside it. Disabling the mod restores the original text.

Some labels are drawn from art or supplied by the player, including the decorated header and button hints. The TSV workflow covers plain game text. Keep imports, exports, replacement modules and captures local.

The Windows 10 checks canceled Delete and canceled Register Deck from an unused slot. Both left the disposable save intact. The test also displayed the edited Exit question. The direct Rename run ended without any save writes. Other menu actions and prompts still need their own checks.
