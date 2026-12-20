# Edit pre-match dialogue and choices

The English v1.2 text tool has three Notepad-editable tables. Fort Vestas exports the shared area-entry question and four approach briefing segments. Harkoon exports four opponent menu and confirmation fields. Yeluk exports the shared area-entry question and six Dragon Palace briefing segments.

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

The Windows 10 pass confirmed the edited entry question and one displayed briefing segment. All five TSV rows passed the field-boundary and control-code checks. The remaining Fort Vestas briefing segments and other mission routes still need individual scene checks.

## Harkoon opponent menu

Use the same paths with the Harkoon selector.

```powershell
python $tool export $profile --imported-disc $disc --dcdisc $reader --mission harkoon
notepad (Join-Path $profile 'mission-harkoon.tsv')
python $tool check $profile --mission harkoon
python $tool build $profile --imported-disc $disc --dcdisc $reader --mission harkoon
```

On the approach where the game offers Harkoon and Vestas, select Harkoon and stop at confirmation. The edited choice prefixes are short because their original fields are six bytes wide. The editor preserves the opponent-name placeholder, and the existing choice actions remain available. Building this table preserves previously generated Vestas, Training and Options edits in the same local mod.

Windows 10 captures verified edits to both opponent choices, Retreat, and Harkoon's confirmation before the match.

## Yeluk Dragon Palace briefing

```powershell
python $tool export $profile --imported-disc $disc --dcdisc $reader --mission yeluk
notepad (Join-Path $profile 'mission-yeluk.tsv')
python $tool check $profile --mission yeluk
python $tool build $profile --imported-disc $disc --dcdisc $reader --mission yeluk
```

The Windows 10 pass displayed the changed entry question on the map and two changed briefing segments inside the palace. All seven export fields passed the byte-boundary checks. Stop in the briefing before reaching the opponent menu. Yeluk and Fort Vestas share the entry-question field. The most recent build of either table supplies that wording.

[Gameplay and mission text map](GAMEPLAY-TEXT-MAP.md)

