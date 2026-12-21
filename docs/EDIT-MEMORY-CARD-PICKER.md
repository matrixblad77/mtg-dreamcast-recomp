# Edit the original memory-card picker

The English v1.2 picker draws its captions from textures. Follow the [startup and town texture workflow](EDIT-STARTUP-TOWN-MENUS.md) to dump the originals and load local PNG copies. The captions change what players read. VMU slots, save paths and load behavior still use the original game logic.

## Existing-save route

| Screen or message | Local PNG | Where to edit |
| --- | --- | --- |
| Memory Card heading and Socket 1 and 2 lettering | `512x512_1555_7b6359db52a9d9d5.png` | Heading near (33, 46), first socket near (29, 180), second socket near (29, 328) |
| Picker instruction | `512x512_vq1555_ab0cd19223fa6e4c.png` | First text strip |
| File label | `512x512_vq1555_b5086887f50faaa7.png` | First text strip |
| Existing-save confirmation | `512x512_vq1555_3613a51ccbe74e27.png` | Three 24-pixel strips starting at y = 0, 24 and 48 |
| Successful load | `256x256_vq1555_849dc8980cec91aa.png` | First text strip |

Coordinates are measured from the top left of the PNG. Keep the surrounding art, alpha channel and filename suffix. Save edited copies in a local texture pack. The Windows 10 pass visually confirmed the heading, both socket labels, the file label, the confirmation and the successful-load message. The instruction texture is mapped and its edited wording still needs a separate visual check. Other VMU states, including creating a save and reporting errors, need separate checks.
