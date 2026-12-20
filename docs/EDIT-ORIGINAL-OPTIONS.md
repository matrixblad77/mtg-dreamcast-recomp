# Original Dreamcast Options textures

The original game's **Options** heading and **Sound** label are part of the image the game draws. Changing `frontend-text.ini` or exporting a dialogue table cannot change those captions. **Press Start** on the title screen is also part of a texture.

## Locate the local dumps

In a development build with Dreamcomp texture dumping, launch with `--dump-textures <local-folder>` and visit the original Options screen. The Windows 10 check on English v1.2 produced these PNGs.

| Captions visible in the texture | Local PNG |
| --- | --- |
| Options and Sound | `512x512_vq1555_c274e527ea91a6d0.png` |
| Sound | `512x512_vq1555_434f8ec05e3e6b69.png` |

Open your own dumps in an image editor to inspect the lettering. The files and captures stay local. Names depend on the game texture contents. The rest of the original menu and the exact source archive entries still need mapping.

Dreamcomp has a local texture pack loader. A later texture modding check can verify that edited Options art loads and keeps the button art, transparency and alignment correct. [Dreamcomp texture pack guide](https://github.com/danielgomesvieira2000/dreamcomp/blob/2f7b7c333e1600ba70c506b86ae1789edf8d5447/docs/TEXTURE-PACKS.md)

For captions in the PC launcher or Esc/Select overlay, edit [the profile's menu text file](EDIT-PC-MENU-TEXT.md).
