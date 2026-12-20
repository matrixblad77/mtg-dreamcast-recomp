# Gameplay and mission text map

Record text by game state. A menu entry, its preview while highlighted, the message after confirming, and the next prompt can come from different assets. Use each visible scene to match the imported source before adding export fields.

| Route | Before confirming | After confirming | Coverage |
| --- | --- | --- | --- |
| Continue to memory-card picker | Picker heading, socket labels and file label | Found-save confirmation, then successful-load message | Local texture replacements exercised on Windows 10 for an existing save |
| Town Command to Options | Command menu and highlighted Options preview | Audio introduction, then submenu and row help | Entry, introduction and row text mapped in the local Options editor; static labels mapped in the shared town texture |
| Training introduction | Training entry in town | Greeting, explanation and invitation | Seven lines have verified export and rendering |
| Fort Vestas approach | Shared area-entry question | Opening briefing after confirming entry | Five editable rows. Win10 displayed the edited question and one briefing segment before the match. [Fort Vestas editor guide](EDIT-MISSION-DIALOGUE.md) |
| Harkoon opponent selection | Opponent choices and Retreat | Confirmation after selecting Harkoon | All four edited fields rendered on Windows 10. The game supplied both names. The run stopped at confirmation. [Harkoon editor guide](EDIT-MISSION-DIALOGUE.md#harkoon-opponent-menu) |
| Other missions and duel actions | Selection prompt or mission briefing | Confirmation, next dialogue or result message | Candidate fields indexed from local modules. Screen and trigger matching remains open. |

For each remaining scene, log the action, before and after frame, module or texture name, field boundaries, and original control markers. Game strings, texture dumps and captures stay local. When campaign testing is paused, use existing captures or routes that stop before a match.

The local briefing inventory groups 65 candidate blocks into eight batches by the number of timed text segments. This helps compare their layouts. Each block still needs a scene and trigger match before it can be added to the supported editor.

[Training dialogue tool](EDIT-TRAINING-DIALOGUE.md) · [Memory-card picker](EDIT-MEMORY-CARD-PICKER.md) · [Original Options](EDIT-ORIGINAL-OPTIONS.md)

