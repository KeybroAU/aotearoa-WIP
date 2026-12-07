# Keybro Gaming — clothing layers (GIMP)

NZ **Keybro Gaming** brand layers for chest-patch + pocket construction (same stack pattern as the Kiwide hunting-camo set). Clean/clarify existing Keybro marks only — do not invent a new brand.

## Files

| File | Role |
|------|------|
| `keybrogaming-logo-transparent.png` | Full transparent RGBA logo only (KEYBROGAMING + silver fern + keybrogaming.com); no fabric/patch; high-res 1024×1024; free placement |
| `keybrogaming-chest-print.png` | Larger distressed chest **print** (1024×1024 RGBA); transparent bg; not on a fabric patch |
| `keybrogaming-sleeve-mark.png` | Small transparent sleeve-print mark (512×512 RGBA); derived from existing Keybro sleeve/logo traits |
| `keybrogaming-chest-patch.png` | Tan/coyote rectangular fabric patch with Keybro Gaming logo print; photoreal weave + stitched border; transparent outside patch (520×326 RGBA) |
| `keybrogaming-chest-pocket-zipper.png` | Horizontal chest-pocket zipper sized to the patch width; transparent RGBA; sits **below** the chest patch in the stack (520×82) |
| `keybrogaming-logo-layer.png` | Earlier logo layer (RGBA) — prefer `keybrogaming-logo-transparent.png` for new work |
| `keybrogaming-logo-black-bg.png` | Logo on solid black (RGB) — brand reference / cutout source |
| `keybrogaming-logo-sleeve.png` | Sleeve-scale logo layer (RGBA) |
| `keybrogaming-logo-sleeve-black-bg.png` | Sleeve logo on solid black (RGB) |
| `keybrogaming-tee-chest.png` / `-sleeve.png` / `-back.png` | Flat tee composition refs (from former `kiwiana-clothing/`) |
| `README.md` | This file |

Style references (hunting-camo construction):  
`../hunting-camo/kiwide-chest-patch.png`, `../hunting-camo/chest-pocket-zipper.png`, `../hunting-camo/reference-kiwide-patch-pocket.png`.

## GIMP stack (patch + zipper)

Bottom → top for the chest detail:

1. **Base garment / camo / solid** — tee UV or fabric fill.  
2. **Chest pocket zipper** — place `keybrogaming-chest-pocket-zipper.png` on the upper chest (wearer’s left / right side of the front UV panel). Width-match the patch (~same as Kiwide draft: ~72 px wide at 1024×512).  
3. **Chest patch** — place `keybrogaming-chest-patch.png` **above** the zipper layer, same spot. Leave a thin gap of base fabric between patch bottom and zipper welt (see hunting-camo `reference-kiwide-patch-pocket.png`).  
4. **Logo layer (optional / free placement)** — use `keybrogaming-logo-transparent.png` as a separate layer for sleeves, back prints, or alternate chest marks. Do **not** bake it into the patch when you need independent scale/position.

Zipper stays below the patch; the transparent logo stays its own layer for free placement.
