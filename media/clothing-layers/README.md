# Clothing logo / solid layers

Consolidated GIMP-ready logo layers, solids, prints, patches, finished `_co` textures, and UV drafts (not food/drink packaging).

## GIMP stack (recommended)

Bottom → top:

1. **Base fabric** — `solids/` UV-sized RGB fill, or camo from `camo/` / `hunting-camo/`
2. **Print / allover** — optional `prints/fern-subtle-allover.png` (soft overlay / multiply)
3. **Chest or sleeve print** — transparent brand marks (Keybro / Kiwide / Hardcore / Fonterra)
4. **Patch** — optional fabric patch (`*-chest-patch.png` or `patches/<brand>/*-patch-*.png`) above zipper
5. **Zipper** — chest-pocket zipper under the patch
6. **Wear** — `prints/mud-dirt-wear.png` on top (multiply / soft light) for aging

## Layout

- `keybrogaming/` — Keybro Gaming logo layers, sleeve/chest prints, tee flats, patch + zipper
- `kiwide/` — Kiwide logo layers + sleeve/chest prints; `finished/` gear `_co` textures; `uv/` vanilla UV refs
- `zenarchist/` — Anarchy Peace logo layers + black/white tee templates; `finished/` `_co` textures
- `hardcoredayz/` — Hardcore DayZ chest-print text layer
- `fonterra/` — Fonterra hivis/beanie prints, logo layer, refs, UV draft
- `jesus-outfit/` — photoreal garment layers + secondary `layers-flat/` orthographic/UV panels (tunic, robe, kilt, sombrero, etc.) + source/composite refs; see `docs/jesus-outfit-p3d-rundown.md`
- `camo/` — photoreal camo colour fabric bases — see `camo/README.md`
- `hunting-camo/` — marsh camo + Kiwide hunting patch/zipper set + bush/earth leftovers
- `solids/` — solid / heather tee UV fabric bases
- `prints/` — NZ fern/koru/geo prints + allover overlays + wear layers
- `logos-transparent/` — clean RGBA brand marks for compositing
- `patches/{brand}/` — coloured fabric chest patches (Keybro / Kiwide / Zenarchist / Hardcore DayZ)
- `uv/` — shared tee/chestplate UV drafts and vanilla refs (drink-brand tee drafts live here)
- `previews/` — workshop / marketing preview flats

## Camo (`camo/`) — colour fabric bases

| File | Size | Mode | Use |
|------|------|------|-----|
| `camo-woodland.png` | 1536×1536 | RGB | Classic green/brown woodland base |
| `camo-arid-multitone.png` | 1536×1536 | RGB | Arid tan/khaki multi-blotch base (generic) |
| `camo-urban-grey.png` | 1536×1536 | RGB | Urban grey/charcoal base |
| `camo-nz-bush.png` | 1536×1536 | RGB | NZ bush greens + fern suggestion (original) |
| `camo-snow.png` | 1536×1536 | RGB | Winter white/grey soft digi snow base |
| `camo-marsh-reed-alt.png` | 1536×1536 | RGB | Alternate marsh reed brown–tan (vs hunting-camo marsh) |
| `camo-olive-fleck.png` | 1536×1536 | RGB | Olive fleck spots (generic) |

See `camo/README.md` for stack notes. No real brand trademarks in filenames or patterns.

## Solids (`solids/`)

| File | Size | Mode | Use |
|------|------|------|-----|
| `solid-black.png` | 2048×1024 | RGB | Flat black UV base |
| `solid-white.png` | 2048×1024 | RGB | Flat white UV base |
| `solid-navy.png` | 2048×1024 | RGB | Photoreal navy cotton jersey weave |
| `solid-olive.png` | 2048×1024 | RGB | Olive drab outdoor fabric |
| `solid-coyote.png` | 2048×1024 | RGB | Coyote/tan tactical fabric |
| `heather-grey.png` | 2048×1024 | RGB | Heather grey tee knit (melange) |

## Keybro Gaming (`keybrogaming/`)

| File | Size | Mode | Use |
|------|------|------|-----|
| `keybrogaming-sleeve-mark.png` | 512×512 | RGBA | Small transparent sleeve print |
| `keybrogaming-chest-print.png` | 1024×1024 | RGBA | Larger distressed chest print |
| `keybrogaming-tee-chest.png` / `-sleeve.png` / `-back.png` | — | RGB | Flat tee composition refs |

See `keybrogaming/README.md` for patch + zipper stack and earlier logo files.

## Kiwide (`kiwide/`)

| File | Size | Mode | Use |
|------|------|------|-----|
| `kiwide-sleeve-mark.png` | 512×512 | RGBA | Small transparent sleeve Kiwide mark |
| `kiwide-chest-print.png` | 1024×1024 | RGBA | Larger transparent distressed chest print |
| `finished/*_co.png` / `.paa` | — | — | Finished gear textures |
| `uv/*` | — | — | Vanilla UV layout refs for gear |

## Prints (`prints/`)

| File | Use |
|------|-----|
| `fern-subtle-allover.png` | Subtle NZ fern tone-on-tone allover overlay |
| `mud-dirt-wear.png` | Transparent mud/dirt wear for clothing aging |
| `fern-*-print.png`, `koru-*`, `kiwi-bird-print.png`, `nz-geo-panel.png`, `jersey-fern-*`, `hoodie-torso-fern.png` | NZ pattern / jersey print flats |

Style: NZ hunting/outdoor + Keybro Gaming / Kiwide vibe. No real third-party brand marks (no Hunting & Fishing trademarks).
