# MerkGod `data/`

Config references `MerkGod\data\*.paa`. Source PNGs are here for Harri to UV-bake and convert with ImageToPAA / TexView2.

## Ready / near-ready

| Config `.paa` | Source now | Notes |
|---|---|---|
| `sombrero_merkgod_co.paa` | `sombrero_merkgod_co.png` + `uv/sombrero_cowboyhat_co.png` | Cowboy-hat UV cutout (top brim, underside ring, crown band). Convert PNG → PAA. |
| (UV ref) | `uv/cowboyhat_vanilla_co_ref.jpg` | Vanilla cowboy-hat `_co` layout reference — not packed. |

## Still need UV bake → PAA

| Config `.paa` | Preferred source layers (`png/`) | Vanilla UV start |
|---|---|---|
| `tunic_merkgod_co.paa` | `flat_tunic-body.png`, `flat_tunic-sleeve-*.png`, `flat_sacred-heart.png` (chest decal) | `TShirt` / tee `_co` |
| `robe_merkgod_co.paa` | `flat_robe-red.png` (photo ref: `photo_robe-red.png`) | Hoodie `_co` |
| `kilt_merkgod_co.paa` | `flat_kilt-plaid.png` | Cargo pants `_co` |
| `sporran_merkgod_co.paa` | `flat_sporran.png` | Pouches / small attachment |
| `belt_merkgod_co.paa` | `flat_belt-leather.png` | Civilian belt |
| `glasses_merkgod_co.paa` | `flat_sunglasses.png` | Sport glasses |

`png/photo_*.png` are photoreal draped refs; prefer `flat_*` for UV work.

Sacred Heart is **not** a separate class — bake onto the tunic chest UV (or a second hiddenSelection later if the tee p3d is split).

## Pack

Do **not** pack `png/`, `uv/`, or this README. `include.txt` whitelists `*.paa` and `*.cpp` only.
