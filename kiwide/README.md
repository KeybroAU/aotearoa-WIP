# DayZ Kiwide

Separate pack from KeybrosKiwiClothing. Brands four vanilla DayZ items with the DayZ Kiwide mark (kiwi + red circle + DAYZ / KIWIDE).

## Items

| Class | Texture |
|---|---|
| `Tshirt_kiwide` | `data/tshirt_kiwide_co.paa` |
| `Hoodie_kiwide` | `data/hoodie_kiwide_co.paa` |
| `TortillaBag_kiwide` | `data/tortilla_kiwide_co.paa` |
| `PlateCarrierVest_kiwide` | `data/ballisticvest_kiwide_co.paa` |

## Sources

Brand art and GIMP-ready layers live in the Project store under `media/kiwide/`:

- `dayz-kiwide-brand.jpg` — source brand
- `gimp-layers/kiwide-logo-layer.png` — transparent logo layer
- `*_kiwide_co.png` — full UV composites (edit these, then re-encode to `.paa`)

UV bases:

- Tee: vanilla sleeveless tee ref (`tshirt_vanilla_co_ref`)
- Plate carrier / ballistic vest: Harri-uploaded `ballisticvest_co.paa` (also keep earlier `chestplate_co.paa` composite as `chestplate_kiwide_co.*` in store media)
- Hoodie / tortilla: photoreal fabric UV bases in `media/kiwide/uv/` (replace with vanilla dumps when available)

## Pack

AddonBuilder packs only `*.paa` (see `include.txt`). Prefix: `kiwide`.
