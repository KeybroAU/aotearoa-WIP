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
| `Skirt_Kilt.p3d` | `Skirt_Kilt` **ground / inventory** (`model=`) | Like vanilla `Skirt_g.p3d`. Keep Skirt_ColorBase hiddenSelections. `model.cfg` class `Skirt_Kilt` (no skeleton). |
| `Skirt_Kilt_M.p3d` | `Skirt_Kilt` **worn male** (`ClothingTypes.male`) | Harri Desktop exact basename (uppercase `M`). Character-weighted clothing mesh, not the ground prop. `model.cfg` class `Skirt_Kilt_M` (`DayzTemporarySkeleton`, sections `camoMale` / `zbytek`). |
| `Skirt_Kilt_F.p3d` | `Skirt_Kilt` **worn female** (`ClothingTypes.female`) | Harri Desktop exact basename (uppercase `F`). Female body weights/fit. `model.cfg` class `Skirt_Kilt_F` (`DayzTemporarySkeleton`, sections `camoFemale` / `zbytek`). |
| `model.cfg` | Worn skeleton + sections | Same folder as the p3ds so binarize finds it. Class names match p3d basenames. |

### Desktop drop (exact basenames — case-sensitive on Linux)

Harri’s MerkGod Desktop files (pack these into `MerkGod\data\`):

| File | Role |
|---|---|
| `Skirt_Kilt.p3d` | Ground / inventory (`model=`) |
| `Skirt_Kilt_M.p3d` | Worn male (`ClothingTypes.male`) |
| `Skirt_Kilt_F.p3d` | Worn female (`ClothingTypes.female`) |
| `Kilt_Texture.paa` | Diffuse for all three selections |

Config paths must match these basenames exactly — DayZ on Linux servers is case-sensitive (`_m` ≠ `_M`). Do **not** leave `ClothingTypes` on vanilla `\dz\characters\pants\Skirt_m.p3d` / `Skirt_f.p3d`.

Kilt pack binaries are in this folder (from Harri’s upload: `Kilt_G.p3d` → `Skirt_Kilt.p3d`; worn `Skirt_Kilt_M/F.p3d`; `Kilt_Texture.paa`). Other Desktop GIMP PAAs still drop here before packing.

## Source / UV (not packed)

| File | Notes |
|---|---|
| `sombrero_merkgod_co.png` + `uv/sombrero_cowboyhat_co.png` | Cowboy-hat UV cutout if re-baking |
| `uv/cowboyhat_vanilla_co_ref.jpg` | Vanilla cowboy-hat `_co` layout reference |
| `png/flat_*` / `png/photo_*` | Print / draped refs for future UV work |

## Pack

Do **not** pack `png/`, `uv/`, or this README. `include.txt` whitelists `*.paa`, `*.p3d`, `*.cpp`, and `*.cfg` / `data\*.cfg` so `data\model.cfg` ships with the meshes.
