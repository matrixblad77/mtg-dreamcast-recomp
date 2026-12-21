# Edit world map prompts

From Magic Heart, choose **Leave Town** to open the original world map. The English v1.2 editor exports five fields for the destination dialog. These cover the return, visit and entry questions and both response labels. The illustrated map and location lettering use artwork and are outside this TSV.

Use your local profile, imported disc and Dreamcomp disc reader paths for `$profile`, `$disc` and `$reader`. The [mission text guide](EDIT-MISSION-DIALOGUE.md) uses the same paths.

```powershell
$tool = '.\scripts\Edit-TrainingDialogue.py'
python $tool export $profile --imported-disc $disc --dcdisc $reader --mission map
notepad (Join-Path $profile 'world-map.tsv')
python $tool check $profile --mission map
python $tool build $profile --imported-disc $disc --dcdisc $reader --mission map
```

Edit the last column in Notepad and save as UTF-8. Keep the row IDs, tabs and maximum lengths. Use characters supported by the English game font. Enable **training-dialogue** in Dreamcomp Mods and restart. Keep your exports and generated files local.

The map, Fort Vestas and Yeluk tables share the entry question. If you build from more than one of those tables, use the same entry wording across them. The last build supplies the shared line.

A Windows 10 pass verified four of the five rows. The edited return question rendered at Magic Heart. The edited entry question rendered at Yeluk and Lydar Forest. Both edited responses rendered, and choosing the negative response dismissed the preview. A second Windows 10 pass displayed the edited visit question using a local test fixture that selected the visit branch. The test canceled at the prompt.
