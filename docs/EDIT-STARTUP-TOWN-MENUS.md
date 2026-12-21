# Edit the original startup and town menus

The original Press Start prompt, the three title menu choices and the six entries in the tested town Command menu are drawn from PNG textures. Edit the lettering in local PNG copies. The existing input and menu actions still work with new captions. For the text and help inside original Options, see the [Options guide](EDIT-ORIGINAL-OPTIONS.md).

## Find the lettering

Use an English v1.2 import. Launch in Windowed mode with `--dump-textures <local-folder>`. Advance from Press Start to the title choices, then load into town. The relevant PNGs are listed below.

| Screen | Local PNG | Caption area |
| --- | --- | --- |
| Press Start | `128x128_vq1555_bf6274fd8f474d9f.png` | Three separate strips starting at y = 0, 24 and 48. Their widths are 72, 82 and 94 pixels. |
| Title choices | `256x256_vq1555_08c4391ca2c8ceb7.png` | Three 192 × 24 strips starting at x = 0 and y = 0, 24 and 48. |
| Town Command entries | `256x256_1555_51409efef27087c9.png` | Six 128 × 32 tiles in the left half, starting at y = 0, 32, 64, 96, 128 and 160. |

The title tiles correspond to New Game, Continue and About Magic. The six town tiles correspond to Deck Building, Collection, Mana Stones, Training, Options and leaving town. The town and original Options textures share a filename. To edit both screens, make both changes in the same copy of that PNG. Keep the surrounding button art, alpha channel and layout.

Save the copies in a single local folder. Keep the filename suffix after the final underscore. Launch the game with `--texture-pack <local-folder>`, or use the `textures` folder next to the profile's `settings.ini`. Disable the pack to return to the original captions. Keep the extracted textures and gameplay captures local. [Dreamcomp texture pack guide](https://github.com/danielgomesvieira2000/dreamcomp/blob/2f7b7c333e1600ba70c506b86ae1789edf8d5447/docs/TEXTURE-PACKS.md)

The town Command heading uses the same rectangle as the [Options submenu heading](EDIT-ORIGINAL-OPTIONS.md) at x = 128, y = 168, width = 88 and height = 24. A replacement here can appear on both menus. The [memory-card picker](EDIT-MEMORY-CARD-PICKER.md) uses separate PNGs. Alternate town layouts still need their own checks.
