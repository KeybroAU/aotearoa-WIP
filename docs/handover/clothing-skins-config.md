# Clothing skins config (Harri inventory)

DayZ `config.cpp` for Harri’s clothing PAA inventory lives in the aotearoa-WIP repo:

`/agent/repos/aotearoa-WIP/KeybrosKiwiClothing/config.cpp`

Branch: `cursor/clothing-skins-config-38ec`

Inventory reference: `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/internal/clothing-paa-inventory-ref.png`

## Classname → texture

| Class | Vanilla parent | Texture |
|---|---|---|
| `Tshirt_keybrogaming` | `Tshirt_ColorBase` | `tshirt_keybro_co.paa` |
| `Tshirt_AB` | `Tshirt_ColorBase` | `tshirt_AB_co.paa` |
| `Tshirt_black_ZEN` | `Tshirt_ColorBase` | `tshirt_black_ZEN.paa` |
| `Tshirt_chch` | `Tshirt_ColorBase` | `tshirt_chch_co.paa` |
| `Tshirt_HF` | `Tshirt_ColorBase` | `tshirt_HF.paa` |
| `Tshirt_kiwi` | `Tshirt_ColorBase` | `tshirt_kiwi.paa` |
| `Tshirt_kiwicamo` | `Tshirt_ColorBase` | `tshirt_kiwicamo.paa` |
| `Tshirt_kiwide_classic` | `Tshirt_ColorBase` | `tshirt_kiwide.paa` |
| `Tshirt_kiwide_black` | `Tshirt_ColorBase` | `tshirt_kiwide_black.paa` |
| `Tshirt_kiwide_blk2` | `Tshirt_ColorBase` | `tshirt_kiwide_blk2.paa` |
| `Tshirt_white` | `Tshirt_ColorBase` | `tshirt_white_co.paa` |
| `Tshirt_ZenBlack` | `Tshirt_ColorBase` | `tshirt_ZenBlack.paa` |
| `Hoodie_fonterra` | `Hoodie_ColorBase` | `hoodie_fonterra.paa` |
| `BeanieHat_fonterra` | `BeanieHat_ColorBase` | `BeanieHat_fonterra.paa` |
| `PlateCarrierVest_kiwicamo` | `PlateCarrierVest` | `ballisticvest_kiwicamo.paa` |
| `BallisticHelmet_kiwi` | `BallisticHelmet_ColorBase` | `mich2001_kiwi.paa` (also source `.png`) |
| `TortillaBag_tortila_Kiwide` | `TortillaBag` | `tortila_Kiwide.paa` |

All texture paths: `KeybrosKiwiClothing\data\<file>`.

## Collision notes vs `kiwide/` pack

| This pack | Separate `kiwide/` pack |
|---|---|
| `Tshirt_kiwide_classic` → `tshirt_kiwide.paa` | `Tshirt_kiwide` → `tshirt_kiwide_co.paa` |
| `TortillaBag_tortila_Kiwide` → `tortila_Kiwide.paa` | `TortillaBag_kiwide` → `tortilla_kiwide_co.paa` |
| `PlateCarrierVest_kiwicamo` → camo vest | `PlateCarrierVest_kiwide` → `ballisticvest_kiwide_co.paa` |
