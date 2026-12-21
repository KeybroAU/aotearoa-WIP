# MerkGod `data/`

Config references `MerkGod\data\<exact-basename>.paa` matching Harri’s MerkGod Desktop\data GIMP PAA drop.

## Required PAAs (pack these)

| Config `.paa` | Class | Notes |
|---|---|---|
| `tshirt_TunicBlood.paa` | `Tshirt_TunicBlood` | Blood tunic on tee UV |
| `tshirt_TunicBloodheart.paa` | `Tshirt_TunicBloodheart` | Blood + Sacred Heart |
| `tshirt_black_ZEN.paa` | `Tshirt_black_ZEN` | Zen black tee |
| `tshirt_ZenBlack.paa` | `Tshirt_ZenBlack` | Zenarchist black tee |
| `Kilt_Texture.paa` | `Skirt_Kilt` | Plaid kilt diffuse for custom `Skirt_Kilt.p3d` |
| `sombrero_merkgod_co.paa` | `MerkGod_Sombrero` | Cowboy-hat UV; PNG source also here |

## Required models (pack these)

| Config `.p3d` | Class | Notes |
|---|---|---|
| `Skirt_Kilt.p3d` | `Skirt_Kilt` | Finished kilt mesh; keep Skirt_ColorBase hiddenSelections |

Drop Harri’s Desktop GIMP PAAs / finished `.p3d` into this folder (exact basenames) before packing.

## Source / UV (not packed)

| File | Notes |
|---|---|
| `sombrero_merkgod_co.png` + `uv/sombrero_cowboyhat_co.png` | Cowboy-hat UV cutout if re-baking |
| `uv/cowboyhat_vanilla_co_ref.jpg` | Vanilla cowboy-hat `_co` layout reference |
| `png/flat_*` / `png/photo_*` | Print / draped refs for future UV work |

## Pack

Do **not** pack `png/`, `uv/`, or this README. `include.txt` whitelists `*.paa`, `*.p3d`, and `*.cpp`.
