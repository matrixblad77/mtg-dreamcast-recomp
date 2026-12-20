# Edit Fort Vestas approach dialogue

The English v1.2 text tool exports the area-entry confirmation and the four segments of the opening Fort Vestas approach briefing into one Notepad-editable table. The area-entry question is shared with other locations. The briefing fields belong to the Fort Vestas route.

## Export, edit and load

Use the Python, profile, imported disc and Dreamcomp tools paths from the [Training dialogue guide](EDIT-TRAINING-DIALOGUE.md).

```powershell
$tool = '.\scripts\Edit-TrainingDialogue.py'
python $tool export $profile --imported-disc $disc --dcdisc $reader --mission
notepad (Join-Path $profile 'mission-vestas.tsv')
python $tool check $profile --mission
python $tool build $profile --imported-disc $disc --dcdisc $reader --mission
```

Edit the last column and save as UTF-8. Keep the row IDs, tab separators and byte limits. Use short English-font text without control codes. The build preserves the original timing and formatting codes, loads from a local copy of the module, and can coexist with Training and Options edits in the same **training-dialogue** mod.

Enable that mod and restart. Use a save that can reach the Fort Vestas approach. The area-entry question appears before entering, and the edited briefing appears after confirming entry. Stop there to check the wording without starting a match. Keep the export, edited module, imports and captures local.

The Windows 10 pass confirmed the edited entry question and one displayed briefing segment. All five TSV rows passed the field-boundary and control-code checks. Other mission routes and the remaining briefing segments still need individual scene checks.

[Gameplay and mission text map](GAMEPLAY-TEXT-MAP.md)
