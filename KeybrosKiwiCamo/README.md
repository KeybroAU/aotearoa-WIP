# KeybrosKiwiCamo

Standalone DayZ retexture pack (DevilZ DayZ Retexture Tool export): **19** kiwi-camo items. Pack and edit separately from `KeybrosKiwiClothing` / slot addons.

## Pack as `@KeybrosKiwiCamo`

Textures are expected under `KeybrosKiwiCamo/data/*.paa` (same basenames as in `config.cpp`).

`include.txt` is an AddonBuilder **whitelist**. It must list `*.cpp` and `$PBOPREFIX$` as well as `*.paa` — otherwise the PBO packs textures only and classes never load.

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@KeybrosKiwiCamo\addons -prefix=KeybrosKiwiCamo -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@KeybrosKiwiCamo\mod.cpp` (beside `addons`, not inside the PBO).

PBO **prefix** must stay `KeybrosKiwiCamo` (matches `hiddenSelectionsTextures` and `$PBOPREFIX$`).

## Classnames (19)

| Class | Parent | Texture (`data\…`) |
|---|---|---|
| `KiwiCamo_Mich2001` | `Mich2001Helmet` | `KiwiCamo_Mich2001_co.paa` |
| `KiwiCamo_Tortilla` | `TortillaBag_Desert` | `KiwiCamo_Tortilla_co.paa` |
| `KiwiCamo_Balaclava` | `BalaclavaMask_BDU` | `KiwiCamo_Balaclava_co.paa` |
| `Kiwicamo_Cargo_Pants` | `CargoPants_Black` | `Kiwicamo_Cargo_Pants_co.paa` |
| `KiwiCamo_Hunting_Jacket` | `HuntingJacket_Brown` | `KiwiCamo_Hunting_Jacket_co.paa` |
| `KiwiCamo_Plate_Carrier` | `PlateCarrierVest_Green` | `KiwiCamo_Plate_Carrier_co.paa` |
| `KiwiCamo_Pouches` | `PlateCarrierPouches_Winter` | `KiwiCamo_Pouches_co.paa` |
| `KiwiCamo_Tactical_Shirt` | `TacticalShirt_Olive` | `KiwiCamo_Tactical_Shirt_co.paa` |
| `KiwiCamo_T_Shirt` | `TShirt_Black` | `KiwiCamo_T_Shirt_co.paa` |
| `KiwiCamo_Hoodie` | `Hoodie_Brown` | `KiwiCamo_Hoodie_co.paa` |
| `KiwiCamo_NBC_Jacket` | `NBCJacketWhite` | `KiwiCamo_NBC_Jacket_co.paa` |
| `KiwiCamo_NBC_Pants` | `NBCPantsWhite` | `KiwiCamo_NBC_Pants_co.paa` |
| `KiwiCamo_NBC_Gloves` | `NBCGlovesGray` | `KiwiCamo_NBC_Gloves_co.paa` |
| `KiwiCamo_NBC_Boots` | `NBCBootsWhite` | `KiwiCamo_NBC_Boots_co.paa` |
| `KiwiCamo_NBC_Hood` | `NBCHoodWhite` | `KiwiCamo_NBC_Hood_co.paa` |
| `KiwiCamo_Gas_Mask` | `GP5GasMask` | `KiwiCamo_Gas_Mask_co.paa` |
| `KiwiCamo_Ghillie_Wrap` | `GhillieAtt_Tan` | `KiwiCamo_Ghillie_Wrap_co.paa` |
| `KiwiCamo_Tactical_Gloves` | `TacticalGloves_Black` | `KiwiCamo_Tactical_Gloves_co.paa` |
| `KiwiCamo_M4A1` | `M4A1` | `KiwiCamo_M4A1_co.paa` |

Drop ImageToPAA outputs into `data\` using those exact names before packing. See `data/README.md`.
