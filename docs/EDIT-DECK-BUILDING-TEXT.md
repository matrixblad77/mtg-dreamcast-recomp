# Edit original Deck Building text

The English v1.2 text editor exports three verified fields to `deck-building.tsv`. It covers both lines of the Delete confirmation and the question when leaving Deck Building. Use the same profile, imported disc, Python and Dreamcomp tools paths as the [Training dialogue editor](EDIT-TRAINING-DIALOGUE.md).

```powershell
$tool = '.\scripts\Edit-TrainingDialogue.py'
python $tool export $profile --imported-disc $disc --dcdisc $reader --deck
notepad (Join-Path $profile 'deck-building.tsv')
python $tool check $profile --deck
python $tool build $profile --imported-disc $disc --dcdisc $reader --deck
```

Change the last column and save as UTF-8. Keep the row IDs, byte limits and tab separators. The tool changes the local copy of `MODULE/DECK.BIN`, preserves its prompt controls, and keeps the table separate from deck contents, card data and saved deck names.

Enable **training-dialogue** in Dreamcomp Mods and restart. Deck Building and the existing dialogue tools share this local mod folder. Run the Deck Building build command separately from the Training or mission commands. It updates the Deck Building module and keeps the dialogue module alongside it. Disabling the mod restores the original text.

Some labels are drawn from art or supplied by the player, including the decorated header and button hints. The TSV workflow covers plain game text. Keep imports, exports, replacement modules and captures local.

The Windows 10 check opened Delete, canceled it, then opened the Exit question. All three edits rendered and the disposable save stayed intact. Other menu actions and prompts still need their own checks.
