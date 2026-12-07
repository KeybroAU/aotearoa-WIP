# Marsh camo hunting tee — GIMP layers (Kiwide)

NZ hunting/outdoor **Kiwide** branding only. Do **not** use real Hunting & Fishing logos, bird marks, or other trademarks.

## Files

| File | Role |
|------|------|
| `reference-marsh-camo-tee.png` | Harri photo reference (style only; H&F marks must not be copied) |
| `marsh-camo-seamless.png` | Tileable/large photoreal reed–marsh camo print (1536×1536) |
| `kiwide-chest-patch.png` | Tan/khaki rectangular chest patch with Kiwide kiwi mark + KIWIDE word, transparent outside patch (520×326 RGBA) |
| `chest-pocket-zipper.png` | Horizontal zippered chest pocket only (black zipper track, pull, slim welt/seam); transparent RGBA; sits **below** the Kiwide chest patch in the stack (520×82) |
| `reference-kiwide-patch-pocket.png` | Harri close-up reference of patch + pocket (style/placement cue) |
| `kiwide-wordmark-subtle.png` | Subtle slanted KIWIDE fabric-print wordmark, transparent background (640×166 RGBA) |
| `preview-tee-flat.png` | Optional flat worn-tee mock (not a DayZ UV) |
| `hunting-bush-camo.png` | Bush camo print leftover (from former `kiwiana-clothing/`) |
| `hunting-earth-solid.png` | Earth solid leftover |
| `pants-thigh-camo.png` | Pants thigh camo leftover |
| `README.md` | This file |

Related UV draft (composited):  
`/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/clothing-layers/uv/tshirt_kiwide_marsh_camo_co_draft.png`  
Dimensions: 1024×512 RGB — matches `tshirt_vanilla_co_ref.jpg`.

Kiwide logo sources used:  
`/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/clothing-layers/kiwide/` (`kiwide-logo-layer.png`, `kiwide-logo-flat.png`).

## How to composite onto the DayZ tee UV

Target UV / `_co` layout: `media/clothing-layers/uv/tshirt_vanilla_co_ref.jpg` (1024×512).  
Optional hi-res guide: `media/clothing-layers/kiwide/uv/tshirt_vanilla_co_ref.png` (2048×1024) — scale placements ×2 if working at hi-res.

### GIMP stack (bottom → top)

1. **Base fabric / AO** — open the vanilla `_co` ref (keep for lighting).  
2. **Camo fill** — new layer; fill UV islands with `marsh-camo-seamless.png` (clone/heal or Pattern fill). Set mode to **Multiply** or **Overlay** against vanilla luminance so folds/dirt remain, or use the vanilla layer as a grayscale Multiply on top of camo.  
3. **Keep background** — areas outside UV islands stay slate `(27, 36, 45)` (or vanilla bg).  
4. **Chest pocket zipper** — place `chest-pocket-zipper.png` on the **front** island, upper chest, wearer’s **left** (right side of the front UV panel), aligned under where the patch will sit. This layer sits **below** the Kiwide chest patch. Scale width with the patch (~72 px wide at 1024×512 draft).  
5. **Chest patch** — place `kiwide-chest-patch.png` **above** the zipper layer, same chest spot. Draft used ~`(332, 112)` at 1024×512, ~72 px wide (wearer left chest). Leave a thin gap of camo between patch bottom and zipper welt (see `reference-kiwide-patch-pocket.png`).  
6. **Wordmarks** — stamp `kiwide-wordmark-subtle.png` at low opacity (~15–25%), slight rotations, on front/back/sleeve islands so they read as subtle fabric prints (not billboard logos).  
7. **Orange sleeve accent** — 1–2 px orange stroke on sleeve **cuff/hem** edge of the sleeve UV islands (right side of the map).  
8. Export RGB PNG → convert to `.paa` for pack.

### Branding rules

- Chest patch + prints must read **Kiwide** (kiwi mark / KIWIDE text).  
- Never paste H&F wordmarks or real brand bird logos from the reference photo.  
- Photoreal fabric weave/wear — avoid flat vector fills.

### UV caveats

- Vanilla DayZ tee is a simple short-sleeve mesh: **no chest pocket geometry**; zipper/patch are texture-only.  
- Front vs back islands sit left/center of the 1024×512 map; sleeves are the right-hand islands (~x ≥ 866).  
- Pattern scale: reeds should stay readable at character distance; oversize tiling looks noisy in first person.  
- Re-check seam continuity at shoulder/side after painting; heal across island edges if reeds hard-cut.
