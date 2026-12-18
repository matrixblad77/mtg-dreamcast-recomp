# Magic: The Gathering Recomp v0.9.9-beta

This Windows x64 beta improves mouse navigation and adds a switch for the idle title-screen demo. The Windows setup still builds the game locally from your own English-patched v1.2 GDI and its six tracks. [Windows installation](INSTALL-WINDOWS.md)

## What changed

- **Attract Demo** is Off by default. Set **Settings → General → Attract Demo** to On and apply to bring back the demo that starts when you leave the game at Press Start. The original animated blue cursor works during the demo, and left-click exits. **Auto-skip startup** still controls the opening logos and movies separately.
- Left-click through **Continue**, memory-card selection, the load confirmation and both save notices to reach town. Right-click still goes back with the default bindings.
- The original animated blue cursor moves freely in the opening hand, in town immediately after resigning from Training, in the Deck Construction picker and across gaps in the deck editor. Click a hand side arrow to change cards or click a visible card in Edit to open its menu.
- With **Free blue cursor** On and **Show Windows pointer** Off, gameplay no longer switches to the Windows arrow when the game briefly hides its own cursor. Some animations and results can have no visible pointer. Settings keeps the Windows arrow, and F9 still toggles the arrow temporarily during play.

## Verified

Hands-on Windows 10 checks confirmed the mouse-only path to town, Training transitions and the Lose screen, free cursor movement after resigning, deck picking and editing, side-arrow selection in the opening hand, and the idle demo in both settings positions. The release uses the existing save and profile formats.
