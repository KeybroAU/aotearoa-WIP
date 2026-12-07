# Transparent brand logos (GIMP compositing)

Clean RGBA PNGs with fully transparent backgrounds (corner alpha = 0). Logo traits preserved; edges cleaned only (RGB zeroed where alpha = 0). No redesign.

**Skipped:** fabric patches (`kiwide-chest-patch`, `keybrogaming-chest-patch`), solids (no marks), allover prints/wear, tee UV fabric templates.

**Zenarchist note:** No separate white/black *logo color* templates exist. `tshirt_anarchy_peace_{black,white}_{torso,sleeves}.png` are garment fabric UVs, not logo variants. Exported logo is the multicolor anarchy+peace mark.

## Sources → outputs

| Output | Size | Source | Notes |
|--------|------|--------|-------|
| `keybrogaming-logo.png` | 1024×1024 | `../keybrogaming/keybrogaming-logo-transparent.png` | True alpha (not black fill). Black-bg sibling unused. |
| `keybrogaming-logo-sleeve.png` | 1024×1024 | `../keybrogaming/keybrogaming-logo-sleeve.png` | Existing RGBA sleeve layer. |
| `keybrogaming-sleeve-mark.png` | 512×512 | `../keybrogaming/keybrogaming-sleeve-mark.png` | Smaller sleeve mark (distinct from 1024 sleeve). |
| `kiwide-logo.png` | 1260×1660 | `../kiwide/kiwide-logo-flat-hires.png` | Preferred hires; same art as flat/layer 630×830. |
| `kiwide-logo-sleeve.png` | 512×512 | `../kiwide/kiwide-sleeve-mark.png` | Only sleeve mark present. |
| `kiwide-wordmark-subtle.png` | 640×166 | `../hunting-camo/kiwide-wordmark-subtle.png` | Wordmark (not a fabric patch). |
| `zenarchist-anarchy-peace-logo.png` | 600×600 | `../zenarchist/anarchy-peace-logo-layer.png` | Primary compositing logo. |
| `zenarchist-anarchy-peace-logo-512.png` | 512×512 | `../zenarchist/anarchy-peace-logo-layer-512.png` | Same mark, 512. |
| `zenarchist-anarchy-peace-logo-source.png` | 150×150 | `../zenarchist/anarchy-peace-logo.png` | Original brand source (also `media/Zenarchist/`). |
| `zenarchist-anarchy-peace-logo-chest.png` | 269×264 | `../zenarchist/tshirt_anarchy_peace_logo_chest.png` | Cropped to alpha bbox from UV placement. |
| `zenarchist-anarchy-peace-logo-sleeve.png` | 100×102 | `../zenarchist/tshirt_anarchy_peace_logo_sleeve.png` | Cropped to alpha bbox from UV placement. |
| `hardcore-dayz-lousy-shirt-text.png` | 2048×1152 | `../hardcoredayz/hardcore-dayz-lousy-shirt-text.png` | Verified transparent text layer. |

## Verification

Each file checked with `file` (8-bit RGBA PNG) and corner-alpha = `[0,0,0,0]`. All 12 PASS.
