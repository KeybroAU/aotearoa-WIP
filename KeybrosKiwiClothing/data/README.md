# KeybrosKiwiClothing textures

Packed textures for this addon go here as `.paa` files. AddonBuilder only packs `*.paa` (see `../include.txt`).

## Required for `Tshirt_keybrogaming`

| File | Config path |
|---|---|
| `tshirt_keybro_co.paa` | `KeybrosKiwiClothing\data\tshirt_keybro_co.paa` |

This file is **not** in the repo yet. Build it before packing:

1. Export the vanilla tee UV diffuse (`tshirt_*_co.paa`) to PNG with TexView2 / ImageToPAA.
2. In GIMP, composite print layers from `../../data/kiwiana-clothing/`:
   - `keybrogaming-tee-chest.png` (chest)
   - `keybrogaming-tee-sleeve.png` (sleeves)
   - `keybrogaming-tee-back.png` (back, optional)
3. Export a merged power-of-two PNG (1024 or 2048).
4. Convert to `tshirt_keybro_co.paa` with ImageToPAA / TexView2 and place it in this folder.

Do not rename a single print-layer PNG to `_co.paa` — it must cover the full tee UV.
