# Free-roaming mouse and keyboard controls

## Playing with a mouse

Open **Esc → Controls → Mouse & Cursor → In-game mouse controls**, choose **On**, apply and restart. Older profiles retain their settings. Use **F9** for a temporary Windows pointer if you lose sight of the blue cursor. With default bindings, left-click confirms, right-click backs out or opens the current command menu, and the wheel steps through choices.

In the HD test player, connect a supported Xbox controller for automatic Player 1 priority. Leave **Allow mouse & keyboard alongside controller** on for mixed input. With it off, a connected controller takes over gameplay. Release held controller inputs before moving the mouse. **Button prompts** changes the hints and does not rebind the controller.

## Deck Construction — latest owner test and cleanup

The owner confirmed Deck Construction with **In-game mouse controls** on. Use the controls below with the default bindings.

1. Select a deck. Click the original gold left/right arrow regions to rotate Edit, Rename and Delete, or use the mouse wheel or controller. Click the center card to open the selected command.
2. In Edit, pointer movement and card selection worked in the owner's Mouse Final test. Preserve this behavior.
3. Rename uses the original on-screen character grid. Move to a character and confirm it. Use the wheel or controller to reach OK and confirm when finished. Some labels remain Japanese. Direct physical keyboard typing is not supported and remains a future enhancement.
4. Delete confirmation supports pointer interaction. Cancel the confirmation during testing; never confirm deletion on a deck you want to keep.

The cleanup removes directional steps triggered by motion. Old profiles need no manual changes. The owner tested the preceding build with this behavior disabled. The cleanup received source, configuration and build checks only.

## Evidence and limits

| Area | Evidence |
| --- | --- |
| Main menu and save prompts | Player confirmed clicks and Yes/No after returning from dialogs. |
| New Game and Town | Recognition includes the New Game state. The five starter command boxes follow their registered positions instead of assuming Blue’s position. Automated checks covered White, Blue, Black, Red and Green. Player confirmed starting-deck navigation. |
| About Magic | Player confirmed all six choices. The list stays interactive between help messages. |
| Card Collection, Town Options, individual settings and Training | Player confirmed pointer use in the preceding test build. |
| World map | Pointer selection worked after loading. Intermittent exits remain under investigation. |
| Deck Construction | Owner confirmed the normal pointer, gold arrows, wheel and Edit. Delete can be canceled. Some Rename labels remain Japanese. |

Earlier empty Training Field measurements averaged 9.68 → 8.43 ms at 4× and 19.39 → 12.71 ms at 8× after texture-cache changes. A Deck Edit pointer sweep averaged 6.79 ms. These measurements do not isolate the effect of selecting 60 FPS or establish map performance on other PCs.

## Unexpected exits

Record the time, screen, last input, display settings, texture profile and whether retrying worked. See [Windows support reports](INSTALL-WINDOWS.md). Check the session time in **Support Reports/last-failed-play-report.log**. For input problems copy **last-play-report.log** before relaunching. Include the graphics operation and result, and whether Windows logged a display-driver recovery at the same time. Remove personal paths and device identifiers. Do not attach saves, game data or full event logs.

New Game and Leave Town closures coincided with display-driver recovery. One retained report recorded Vulkan device loss at a fence wait. That is where the failure surfaced. Its trigger remains unknown.

## Future milestone

Track regressions in working controls separately from optional new features. Extend this matrix for every legacy screen, including screens with no selectable controls. Check visible focus, hover, click, wheel, Back, return, screen edges, nested deck commands and focus recovery. Preserve Xbox Player 1 priority, handoff and simultaneous controller, mouse and keyboard input. Plan physical keyboard menu navigation and evaluate optional Rename typing and Windows OS or virtual keyboard integration without changing native character limits or cancellation.

## Before a public beta

- [ ] Owner approves the exact candidate after repeated starts, New Game, loading a real save, Town, map transitions and Training entry, play and exit.
- [ ] Verify deck interaction and returns with mouse, wheel and controller, plus Xbox priority and mixed input.
- [ ] Recheck stability on the affected graphics setup. Investigate recurring resets before recommending release.
- [ ] Launch Original and each HD profile, check mappings and hashes, and test a disposable upgrade without replacing saves or VMUs.
- [ ] Review installation instructions, progress graphic and known issues. Inspect clean package contents and distribution permissions before publishing anything.
