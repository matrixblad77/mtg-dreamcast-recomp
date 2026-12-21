# Gameplay and mission text map

Record text by game state. A menu entry, its preview while highlighted, the message after confirming, and the next prompt can come from different assets. Use each visible scene to match the imported source before adding export fields.

| Route | Before confirming | After confirming | Coverage |
| --- | --- | --- | --- |
| Continue to memory-card picker | Picker heading, socket labels and file label | Found-save confirmation, then successful-load message | Local texture replacements exercised on Windows 10 for an existing save |
| Town Command to Options | Command menu and highlighted Options preview | Audio introduction, then submenu and row help | Entry, introduction and row text mapped in the local Options editor; static labels mapped in the shared town texture |
| Training introduction and setup | Training entry in town | Greeting, explanation, invitation with two responses, deck question and ready line | All 11 exported fields rendered with edits on Windows 10. The setup check stopped before the duel. [Training editor guide](EDIT-TRAINING-DIALOGUE.md) |
| Fort Vestas approach | Shared area-entry question | Opening briefing after confirming entry | Five editable rows. Win10 displayed the edited question and one briefing segment before the match. [Fort Vestas editor guide](EDIT-MISSION-DIALOGUE.md) |
| Harkoon opponent selection | Opponent choices and Retreat | Confirmation after selecting Harkoon | All four edited fields rendered on Windows 10. The game supplied both names. The run stopped at confirmation. [Harkoon editor guide](EDIT-MISSION-DIALOGUE.md#harkoon-opponent-menu) |
| Yeluk Dragon Palace | Map entry question | Palace welcome and challenge | Seven exportable rows. The edited question and two briefing segments rendered on Win10. [Yeluk editor guide](EDIT-MISSION-DIALOGUE.md#yeluk-dragon-palace-briefing) |
| Training duel opening and turn handoff | Coin toss and opening hand | Mulligan, main-phase, combat, end-phase and opponent-turn information hints | Eleven exported fields passed visual checks on Windows 10. The latest pass followed the opponent’s turn and stopped at the start of the next player turn. [Training editor guide](EDIT-TRAINING-DIALOGUE.md#edit-the-opponent-turn-command-hints) |
| Training upkeep and draw step | Player turn restarts after the opponent | Information strip Pass hint | The edited Pass hint rendered at upkeep. The separate Resolve Stack hint appeared in Draw Step. The edited wording rendered on Windows 10 before the draw resolved. [Upkeep and draw-step guide](EDIT-TRAINING-DIALOGUE.md#edit-upkeep-and-draw-step-hints) |
| Training resign confirmation | Resign hint in the duel command menu | Plain-text question in the confirm dialog | Edited question displayed on Windows 10 and was canceled without ending the duel. [Editor guide](EDIT-TRAINING-DIALOGUE.md#edit-the-resign-confirmation) |
| Other missions and duel actions | Selection prompt or mission briefing | Confirmation, next dialogue or result message | Candidate fields indexed from local modules. Screen and trigger matching remains open. |

For each remaining scene, log the action, before and after frame, module or texture name, field boundaries, and original control markers. Game strings, texture dumps and captures stay local. When campaign testing is paused, use existing captures or routes that stop before a match.

The local briefing inventory groups 65 candidate blocks into eight batches by the number of timed text segments. This helps compare their layouts. Each block still needs a scene and trigger match before it can be added to the supported editor.

## Index your local import

```powershell
python .\scripts\Inventory-GameText.py $disc $reader "$profile\text-inventory"
```

Use the disc, Dreamcomp tools and profile paths from the [editing guide](EDIT-TRAINING-DIALOGUE.md). The command records every disc file in `sources.tsv` and likely formatted text offsets in `candidate-fields.tsv`. Use a new output folder for each run. The English v1.2 scan lists 300 disc files and 509 tagged candidate fields. These counts measure the index. Only scene verification establishes editable coverage.

| Area | Where to look | Current scope |
| --- | --- | --- |
| Gameplay prompts and combat menus | `MODULE/DUEL.BIN`, `MODULE/DUEL2.BIN` and prompt textures | The archived Training evidence identifies separate image regions for the original Pass command and Skip prompt. The Windows player also draws its own device-aware labels. Other duel text is still at candidate-offset stage. |
| Deck Building and Collection | `MODULE/DECK.BIN`, `PED/DECK.TXT` and menu textures | All eight exported fields verified on Windows 10 across Delete, Exit, Register Deck and Rename, including both instructions shown when confirming a blank name in the original name-review screen. [Deck Building text guide](EDIT-DECK-BUILDING-TEXT.md) |
| Card Info, notes and rules text | `PED/CARD.TXT` and the card panel resources | The inventory records the table location. Existing card-face evidence shows rules text printed into large card images. Card-format checks and changes are paused. |
| Startup, missions and town | `MODULE/START.BIN`, `MODULE/QUEST.BIN` and local texture dumps | Verified routes above plus candidate offsets. |
| World map after Leave Town | Destination prompts in `MODULE/QUEST.BIN` and illustrated names in map artwork | Five exportable plain-text fields. All five fields rendered with edits on Windows 10. A local test fixture selected the visit branch for its visual check. [World map text guide](EDIT-WORLD-MAP-TEXT.md) |
| Image and video lettering | Image and video file entries, plus in-game texture dumps | Some captions are baked into images. The text scan records asset locations while the texture workflow handles specific mapped artwork. |

The scan uses known control markers and candidate field boundaries. Text with different encodings or formats can still require manual mapping.

[Training dialogue tool](EDIT-TRAINING-DIALOGUE.md) · [Memory-card picker](EDIT-MEMORY-CARD-PICKER.md) · [Original Options](EDIT-ORIGINAL-OPTIONS.md)

