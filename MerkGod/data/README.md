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

| Config `.p3d` | Class / role | Notes |
|---|---|---|
| `Skirt_Kilt.p3d` | `Skirt_Kilt` **ground / inventory** (`model=`) | Like vanilla `Skirt_g.p3d`. Keep Skirt_ColorBase hiddenSelections. |
| `Skirt_Kilt_m.p3d` | `Skirt_Kilt` **worn male** (`ClothingTypes.male`) | Like vanilla `Skirt_m.p3d`. Must be character-weighted clothing mesh, not the ground prop. |
| `Skirt_Kilt_f.p3d` | `Skirt_Kilt` **worn female** (`ClothingTypes.female`) | Like vanilla `Skirt_f.p3d`. Same as male but female body weights/fit. |

### Harri export checklist (Desktop → `MerkGod\data\`)

Repo currently ships config paths for all three. Only the ground mesh (`Skirt_Kilt.p3d`) was previously named in Desktop/docs — **export and drop the two worn meshes** or inventory will show the long kilt while the character still fails / falls back badly when worn:

1. From the finished kilt Object Builder source, save/export **male worn** as `Skirt_Kilt_m.p3d` (vanilla skirt male skeleton / LODs).
2. Export **female worn** as `Skirt_Kilt_f.p3d`.
3. Keep ground as `Skirt_Kilt.p3d` (inventory / world proxy).
4. Do **not** leave `ClothingTypes` on vanilla `\dz\characters\pants\Skirt_m.p3d` / `Skirt_f.p3d` — that is the short-skirt bug this config fixes.

If you only have one worn mesh for now, duplicate it to both `_m` and `_f` basenames for packing, then refine female fit later. Naming matches `MerkGod\data\` + `Skirt_Kilt*` Desktop family (not `kilt_g` / `kilt_m` aliases).

Drop Harri’s Desktop GIMP PAAs / finished `.p3d` into this folder (exact basenames) before packing.

## Source / UV (not packed)

| File | Notes |
|---|---|
| `sombrero_merkgod_co.png` + `uv/sombrero_cowboyhat_co.png` | Cowboy-hat UV cutout if re-baking |
| `uv/cowboyhat_vanilla_co_ref.jpg` | Vanilla cowboy-hat `_co` layout reference |
| `png/flat_*` / `png/photo_*` | Print / draped refs for future UV work |

## Pack

Do **not** pack `png/`, `uv/`, or this README. `include.txt` whitelists `*.paa`, `*.p3d`, and `*.cpp`.
