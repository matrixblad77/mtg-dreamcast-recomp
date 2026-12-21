# Edit the original Dreamcast Options screen

The original game's **Options** screen is separate from Dreamcomp's PC menus. The English v1.2 game draws several captions and help messages from text at runtime. You can edit these in Notepad or repaint the corresponding textures. **Press Start** on the title screen is also part of a texture and has its own asset.

## Edit Options text in Notepad

Use the same player profile, imported disc, Python and Dreamcomp tools folder described in the [Training dialogue guide](EDIT-TRAINING-DIALOGUE.md). From PowerShell, set these paths to the files on your PC and run the text tool.

```powershell
$profile = 'C:\path\to\profile'
$disc = 'C:\path\to\game.mtgdisc'
$reader = 'C:\path\to\dreamcomp\engine\tools\dcdisc'
$tool = '.\scripts\Edit-TrainingDialogue.py'
python $tool export $profile --imported-disc $disc --dcdisc $reader --options
notepad (Join-Path $profile 'original-options.tsv')
python $tool check $profile --options
python $tool build $profile --imported-disc $disc --dcdisc $reader --options
```

The table carries 23 text fields for the Options entry, audio introduction, sound mode, sound test, battle effects and battle music. Edit the last column. Keep the ID, tab separators and byte limit from the export. Save as UTF-8 and use the supported ASCII letters, numbers and punctuation. Keep wording short enough for the screen.

Windows 10 checks verified edited help on all four audio rows, the Options entry, and the sound-mode choice. Use the image workflow below to change the heading and short captions drawn on the submenu itself.

Enable **training-dialogue** in Dreamcomp's Mods tab and restart the game. This is the same local mod the Training dialogue tool uses. Building one table preserves edits in the other. To build both TSVs together, pass `--bulk --options` to build. Disable the mod to restore the original game strings. The import and saves stay in place.

For the PC launcher or Esc/Select overlay, use [the profile's menu text file](EDIT-PC-MENU-TEXT.md).

## Replace artwork or a rendered caption

Launch in Windowed mode with `--dump-textures <local-folder>` and visit the original Options screen. The English v1.2 check on Windows 10 produced these files from the original wording.

| Captions visible in the texture | Local PNG |
| --- | --- |
| Options entry heading and audio subtitle | `512x512_vq1555_c274e527ea91a6d0.png` |
| Audio introduction and sound-effects help | `512x512_vq1555_434f8ec05e3e6b69.png` |
| Original Options submenu heading and all four row captions | `256x256_1555_51409efef27087c9.png` |

1. Copy the PNGs you want to change into a dedicated local folder. Keep the filename suffix after the last underscore.
2. Edit the copy in an image editor. Keep the aspect ratio, alpha channel and position of the lettering. Save as PNG.
3. Start the game with `--texture-pack <local-folder>`. A `textures` folder beside `settings.ini` also works when texture packs are enabled.
4. Open Options. Check the heading or help at the same point where you saw it when dumping. To restore the original art, launch with `--set texture_pack=off` or point the profile to a different pack.

### Submenu caption rectangles

In the 256×256 PNG, find these rectangles by their top-left pixel and size. Change the lettering inside each rectangle and keep the original button background, transparency and pixels outside the Options rectangles. Other town menus share this image, including the heading rectangle used by the town Command screen.

| Caption | Top-left pixel (x, y) | Size in pixels |
| --- | --- | --- |
| Submenu heading | 128, 168 | 88 × 24 |
| Sound mode | 0, 192 | 128 × 32 |
| Sound test | 0, 224 | 128 × 32 |
| Battle effects | 128, 0 | 128 × 32 |
| Battle music | 128, 32 | 120 × 32 |

The Win10 tests displayed the edited audio help and the edited submenu heading and row captions. Start with the text table for the descriptions and choices. A text edit can change the texture's content identifier, so dump again before editing a PNG generated from changed text. The submenu PNG also contains the [town Command captions](EDIT-STARTUP-TOWN-MENUS.md). Keep the exported text, textures, modified game files and captures local. [Dreamcomp texture pack guide](https://github.com/danielgomesvieira2000/dreamcomp/blob/2f7b7c333e1600ba70c506b86ae1789edf8d5447/docs/TEXTURE-PACKS.md)
