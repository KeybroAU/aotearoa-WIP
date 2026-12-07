# Clothing logo / solid layers

Consolidated GIMP-ready logo layers, solids, prints, and tee templates (not food/drink packaging).

## GIMP stack (recommended)

Bottom → top:

1. **Base fabric** — `solids/` UV-sized RGB fill, or camo from `camo/` / `hunting-camo/`
2. **Print / allover** — optional `prints/fern-subtle-allover.png` (soft overlay / multiply)
3. **Chest or sleeve print** — transparent brand marks (Keybro / Kiwide / Hardcore)
4. **Patch** — optional fabric patch (`*-chest-patch.png` or `patches/<brand>/*-patch-*.png`) above zipper
5. **Zipper** — chest-pocket zipper under the patch
6. **Wear** — `prints/mud-dirt-wear.png` on top (multiply / soft light) for aging

## Layout

- `keybrogaming/` — Keybro Gaming logo layers (chest + sleeve prints, transparent marks, patch + zipper)
- `kiwide/` — Kiwide logo layers + sleeve/chest prints (+ pack brand sources; finished gear textures stay in `media/kiwide/`)
- `camo/` — photoreal camo colour fabric bases (woodland, arid multi-tone, urban grey, NZ bush, snow, marsh reed alt, olive fleck) — see `camo/README.md`
- `hunting-camo/` — marsh camo + Kiwide hunting patch/zipper set
- `hardcoredayz/` — Hardcore DayZ chest-print text layer (`hardcore-dayz-lousy-shirt-text.png`)
- `solids/` — solid / heather tee UV fabric bases (photoreal weave where noted)
- `prints/` — allover fabric overlays + wear layers
- `zenarchist/` — Anarchy Peace logo layers + black/white tee templates (brand source copied; finished `_co` textures stay in `media/Zenarchist/`)
- `logos-transparent/` — clean RGBA brand marks for compositing
- `patches/` — coloured fabric chest patches (7 colours × Keybro / Kiwide / Zenarchist / Hardcore DayZ); see `patches/README.md`

Old paths under `kiwiana-clothing/gimp-layers/`, `Zenarchist/gimp-layers/`, and `kiwide/gimp-layers/` have README stubs with file maps.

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

## Keybro Gaming (`keybrogaming/`) — new print layers

| File | Size | Mode | Use |
|------|------|------|-----|
| `keybrogaming-sleeve-mark.png` | 512×512 | RGBA | Small transparent sleeve print (from existing Keybro mark) |
| `keybrogaming-chest-print.png` | 1024×1024 | RGBA | Larger distressed chest print (transparent; not on a patch) |

See `keybrogaming/README.md` for patch + zipper stack and earlier logo files.

## Kiwide (`kiwide/`) — new print layers

| File | Size | Mode | Use |
|------|------|------|-----|
| `kiwide-sleeve-mark.png` | 512×512 | RGBA | Small transparent sleeve Kiwide mark |
| `kiwide-chest-print.png` | 1024×1024 | RGBA | Larger transparent distressed chest print |

## Prints (`prints/`)

| File | Size | Mode | Use |
|------|------|------|-----|
| `fern-subtle-allover.png` | 1536×1536 | RGBA | Subtle NZ fern tone-on-tone allover overlay (soft/multiply) |
| `mud-dirt-wear.png` | 1536×1536 | RGBA | Transparent mud/dirt wear for clothing aging |

Style: NZ hunting/outdoor + Keybro Gaming / Kiwide vibe. No real third-party brand marks (no Hunting & Fishing trademarks).
