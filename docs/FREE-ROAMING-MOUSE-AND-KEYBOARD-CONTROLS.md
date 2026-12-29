# Free-roaming mouse and keyboard controls

## Playing with a mouse

Open **Esc → Controls → Mouse & Cursor → In-game mouse controls**, choose **On**, apply and restart. Older profiles retain their settings. Use **F9** for a temporary Windows pointer if you lose sight of the blue cursor. With default bindings, left-click confirms, right-click backs out or opens the current command menu, and the wheel steps through choices.

In the HD test player, connect a supported Xbox controller for automatic Player 1 priority. Leave **Allow mouse & keyboard alongside controller** on for mixed input. With it off, a connected controller takes over gameplay. Release held controller inputs before moving the mouse. **Button prompts** changes the hints and does not rebind the controller.

## Deck Construction — latest owner test and cleanup

The owner confirmed that Deck Construction works properly with general **In-game mouse controls ON** and **Point at deck actions (experimental) OFF**. Turning the experimental option ON caused erratic edge-triggered selection and unreliable pointer behavior. The accepted cleanup is to remove that separate setting and its hover-stepping logic entirely; normal mouse support remains part of the main In-game mouse controls setting.

1. Select a deck. Click the original gold left/right arrow regions to rotate Edit, Rename and Delete, or use the mouse wheel or controller. Click the center card to open the selected command.
2. In Edit, pointer movement and card selection worked in the owner's Mouse Final test. Preserve this behavior.
3. Rename uses the original on-screen character grid. Move to a character and confirm it. Use the wheel or controller to reach OK and confirm when finished. Some labels remain Japanese. Direct physical keyboard typing is not supported and remains a future enhancement.
4. Delete confirmation supports pointer interaction. Cancel the confirmation during testing; never confirm deletion on a deck you want to keep.

The separate experimental hover-stepping option is being removed. Do not expose it through the settings UI, profile configuration, hidden defaults or an alternate input path. Existing profiles with its obsolete key must ignore it safely.

## Evidence and limits

| Area | Evidence |
| --- | --- |
| Main menu and save prompts | Player confirmed clicks and Yes/No after returning from dialogs. |
| New Game and Town | Recognition includes the New Game state. The five starter command boxes follow their registered positions instead of assuming Blue’s position. Automated checks covered White, Blue, Black, Red and Green. Player confirmed starting-deck navigation. |
| About Magic | Player confirmed all six choices. The list stays interactive between help messages. |
| Card Collection, Town Options, individual settings and Training | Player confirmed pointer use in the preceding test build. |
| World map | Pointer selection worked after loading. Intermittent exits remain under investigation. |
| Deck Construction | Owner manually confirmed normal pointer behavior works with general Mouse Support ON and the experimental Point at deck actions option OFF. Turning that option ON caused erratic behavior. Native arrows, wheel navigation, Edit and Delete interactions are retained; the separate experimental option is being removed. Rename labels remain partly Japanese and physical typing is not supported. |

Earlier empty Training Field measurements averaged 9.68 → 8.43 ms at 4× and 19.39 → 12.71 ms at 8× after texture-cache changes. A Deck Edit pointer sweep averaged 6.79 ms. These measurements do not isolate the effect of selecting 60 FPS or establish map performance on other PCs.

## Unexpected exits

Record the time, screen, last input, display settings, texture profile and whether retrying worked. See [Windows support reports](INSTALL-WINDOWS.md). Check the session time in **Support Reports/last-failed-play-report.log**. For input problems copy **last-play-report.log** before relaunching. Include the graphics operation and result, and whether Windows logged a display-driver recovery at the same time. Remove personal paths and device identifiers. Do not attach saves, game data or full event logs.

New Game and Leave Town closures coincided with display-driver recovery. One retained report recorded Vulkan device loss at a fence wait. That is where the failure surfaced. Its trigger remains unknown.

## Future milestone

Track existing input bugs separately from new features. Extend the table above for every legacy screen, including pointer-free informational screens. For each control check visible focus, hover, click, wheel, Back, viewport boundaries, focus recovery and re-entry. Cover nested deck commands, Rename labels, controller handoff, Xbox priority, mixed input and keyboard-only menu navigation. Evaluate optional physical typing and OS or virtual keyboards for Rename separately, preserving native character limits and cancellation.

## Before a public beta

- [ ] Owner approves the exact candidate after repeated starts, New Game, loading a real save, Town, map transitions and Training entry, play and exit.
- [ ] Verify deck interaction and returns with mouse, wheel and controller, plus Xbox priority and mixed input.
- [ ] Recheck stability on the affected graphics setup. Investigate recurring resets before recommending release.
- [ ] Launch Original and each HD profile, check mappings and hashes, and test a disposable upgrade without replacing saves or VMUs.
- [ ] Review installation instructions, progress graphic and known issues. Inspect clean package contents and distribution permissions before publishing anything.
