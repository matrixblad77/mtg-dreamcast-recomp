# Dialogue tool release milestone



**6 of 6 steps complete (100%).** This measures the first bulk tool release for Windows 10 and English v1.2. The original checklist covers seven lines across the three pages of the Training introduction. Coverage of the game's other dialogue and languages has not been measured.



- [x] Verify the English v1.2 resource and field boundaries for the greeting, explanation and invitation.

- [x] Export the seven lines to one editable UTF-8 table and validate IDs, byte limits and controls.

- [x] Build one local mod and verify rollback and protection of existing edits and imported data.

- [x] Verify the seven rendered edits in Windows 10 at matched frames using a disposable save.

- [x] Write the Notepad editing guide and verify the source-only release candidate using the beta's bundled Python.

- [x] Review, verify and publish the [source-only Dialogue Tools beta](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/dialogue-tools-v0.1.0-beta).



The Training table now has **11 of 11 exported fields visually verified on Windows 10**, including both invitation responses, the deck-selection question and the ready line. The setup check ended before the duel. [Edit the Training dialogue](EDIT-TRAINING-DIALOGUE.md)



The duel-opening table has **12 of 12 exported fields visually verified on Windows 10**, covering the mulligan, phase hints, Skip choices and opponent-turn command hints. The latest check stopped at the start of the next player turn without playing a card. [Training editing guide](EDIT-TRAINING-DIALOGUE.md#edit-the-opponent-turn-command-hints)



The shared step hint rendered with edits at player upkeep. The separate Draw Step hint rendered with edited wording in a follow-up Windows 10 pass before the draw resolved. [Upkeep and draw-step guide](EDIT-TRAINING-DIALOGUE.md#edit-upkeep-and-draw-step-hints)



After publication, the draft added the resign confirmation. The expanded duel-opening table has **13 of 13 fields visually verified** on Windows 10. [Resign confirmation guide](EDIT-TRAINING-DIALOGUE.md#edit-the-resign-confirmation)

## PC settings text



**6 of 6 main Dreamcomp settings tabs verified for editable captions (100%).** General, Controls, Graphics, Sound, Mods and Trophies read one profile `frontend-text.ini` in the PC launcher and the Esc/Select overlay. Windows 10 verification covered representative edits on every tab, including Graphics help and live resolution and the Controls profile heading in the overlay. This percentage measures main tabs with a verified caption edit. [Edit PC menu text](EDIT-PC-MENU-TEXT.md)



## Original game menus and other text



**4 of 4 original Options audio rows have verified editable help and visible captions.** The local Notepad table exports 23 fields for the Options entry, the audio introduction and the four audio rows. Windows 10 checks confirmed the help edits, the sound-mode choice and text edits on the entry screen. The texture pack checks displayed edited audio help, the submenu heading and all four visible row captions. Press Start is part of a title texture. [Edit the original Options screen](EDIT-ORIGINAL-OPTIONS.md)



The [startup and town texture workflow](EDIT-STARTUP-TOWN-MENUS.md) covers Press Start, the three title choices, and the Command heading and six main entries in the tested town. The [memory-card picker guide](EDIT-MEMORY-CARD-PICKER.md) covers the existing-save route. The [gameplay text map](GAMEPLAY-TEXT-MAP.md) records the text shown before and after selecting Options and tracks candidate fields for gameplay prompts and missions. Boss and mission dialogue, other menus and prompts, additional font coverage, and card Info, notes, rules text and stats still need format and scene verification. Exports, replacements, saves and captures stay local.



**One mission approach verified before and after confirming entry.** The [Fort Vestas table](EDIT-MISSION-DIALOGUE.md) exports five rows. The Win10 check displayed the edited entry question and an edited briefing segment without starting the match.



The [Harkoon table](EDIT-MISSION-DIALOGUE.md#harkoon-opponent-menu) exports four rows for the two opponent choices, Retreat, and the confirmation question. Windows 10 displayed all four edits before the match. The other briefing candidates are grouped by text layout while their scene triggers are still being mapped.



The [Yeluk table](EDIT-MISSION-DIALOGUE.md#yeluk-dragon-palace-briefing) exports seven rows. The Win10 pass displayed edits both before entering and during the briefing. The [local source inventory](GAMEPLAY-TEXT-MAP.md#index-your-local-import) groups candidate text across the whole disc.



All eight fields in the [Deck Building table](EDIT-DECK-BUILDING-TEXT.md) rendered with edits on Windows 10. The last pass confirmed a blank name in the original name-review screen, showed both edited instructions and backed out without saving.



The world map after Leave Town exports five prompt fields. All five rendered with edits on Windows 10. The visit question was verified using a local test fixture that selected the visit branch. [World map text guide](EDIT-WORLD-MAP-TEXT.md)

