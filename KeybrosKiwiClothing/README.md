# KeybrosKiwiClothing

DayZ clothing reskins by Keybro, [Keybrogaming.com](https://keybrogaming.com).

Layout matches [KeybrosKiwiKai](https://github.com/KeybroAU/aotearoa-food/tree/main/KeybrosKiwiKai): `$PBOPREFIX$`, `config.cpp`, `mod.cpp`, textures in `data\`.

Harri’s clothing PAA inventory skins live here under `data\` with the exact basenames from the inventory folder. The separate `kiwide/` pack still owns `Tshirt_kiwide` / `TortillaBag_kiwide` / etc. (with `*_co.paa` names); this pack uses sibling classnames where those would collide.

## Classname → texture

| Class | Vanilla parent | Texture (`KeybrosKiwiClothing\data\…`) |
|---|---|---|
| `Tshirt_keybrogaming` | `Tshirt_ColorBase` | `tshirt_keybro_co.paa` (ignore duplicate `.png`) |
| `Tshirt_AB` | `Tshirt_ColorBase` | `tshirt_AB_co.paa` |
| `Tshirt_black_ZEN` | `Tshirt_ColorBase` | `tshirt_black_ZEN.paa` |
| `Tshirt_chch` | `Tshirt_ColorBase` | `tshirt_chch_co.paa` |
| `Tshirt_HF` | `Tshirt_ColorBase` | `tshirt_HF.paa` |
| `Tshirt_kiwi` | `Tshirt_ColorBase` | `tshirt_kiwi.paa` |
| `Tshirt_kiwicamo` | `Tshirt_ColorBase` | `tshirt_kiwicamo.paa` |
| `Tshirt_kiwi_bush` | `Tshirt_ColorBase` | `tshirt_kiwi_bush_co.paa` |
| `Tshirt_kiwi_swamp` | `Tshirt_ColorBase` | `tshirt_kiwi_swamp_co.paa` |
| `Tshirt_kiwi_alpine` | `Tshirt_ColorBase` | `tshirt_kiwi_alpine_co.paa` |
| `Tshirt_kiwi_coastal` | `Tshirt_ColorBase` | `tshirt_kiwi_coastal_co.paa` |
| `Tshirt_kiwi_dusk` | `Tshirt_ColorBase` | `tshirt_kiwi_dusk_co.paa` |
| `Tshirt_kiwi_volcanic` | `Tshirt_ColorBase` | `tshirt_kiwi_volcanic_co.paa` |
| `Tshirt_kiwi_tussock` | `Tshirt_ColorBase` | `tshirt_kiwi_tussock_co.paa` |
| `Tshirt_kiwide_classic` | `Tshirt_ColorBase` | `tshirt_kiwide.paa` |
| `Tshirt_kiwide_black` | `Tshirt_ColorBase` | `tshirt_kiwide_black.paa` |
| `Tshirt_kiwide_blk2` | `Tshirt_ColorBase` | `tshirt_kiwide_blk2.paa` |
| `Tshirt_white` | `Tshirt_ColorBase` | `tshirt_white_co.paa` |
| `Tshirt_ZenBlack` | `Tshirt_ColorBase` | `tshirt_ZenBlack.paa` |
| `Hoodie_fonterra` | `Hoodie_ColorBase` | `hoodie_fonterra.paa` |
| `Hoodie_kiwi_bush` | `Hoodie_ColorBase` | `hoodie_kiwi_bush_co.paa` |
| `Hoodie_kiwi_swamp` | `Hoodie_ColorBase` | `hoodie_kiwi_swamp_co.paa` |
| `Hoodie_kiwi_alpine` | `Hoodie_ColorBase` | `hoodie_kiwi_alpine_co.paa` |
| `Hoodie_kiwi_coastal` | `Hoodie_ColorBase` | `hoodie_kiwi_coastal_co.paa` |
| `Hoodie_kiwi_dusk` | `Hoodie_ColorBase` | `hoodie_kiwi_dusk_co.paa` |
| `Hoodie_kiwi_volcanic` | `Hoodie_ColorBase` | `hoodie_kiwi_volcanic_co.paa` |
| `Hoodie_kiwi_tussock` | `Hoodie_ColorBase` | `hoodie_kiwi_tussock_co.paa` |
| `BeanieHat_fonterra` | `BeanieHat_ColorBase` | `BeanieHat_fonterra.paa` |
| `PlateCarrierVest_kiwicamo` | `PlateCarrierVest` | `ballisticvest_kiwicamo.paa` |
| `BallisticHelmet_kiwi` | `BallisticHelmet_ColorBase` | `mich2001_kiwi.paa` (source also `mich2001_kiwi.png`) |
| `TortillaBag_tortila_Kiwide` | `TortillaBag` | `tortila_Kiwide.paa` |

## Pack notes

- Copy Harri’s inventory `.paa` files into `data\` using the names above.
- `mich2001_kiwi` may only exist as `.png` in the inventory — convert to `mich2001_kiwi.paa` with ImageToPAA / TexView2 before packing. Config always references the `.paa`.
- `tshirt_keybro_co` may appear as both `.paa` and `.png`; pack only the `.paa`.
- **Kiwi terrain camo** (7 colourways × tee + hoodie): UV-map the Project store print layers under `media/clothing-layers/kiwi-camo/`, then ImageToPAA into the `*_co.paa` names above. Pants are not wired yet (no pants pattern in this pack). See `data/README.md` for the full PNG → PAA list.

## Pack

`include.txt` is an AddonBuilder **whitelist**. It must list `*.cpp` and `$PBOPREFIX$` as well as `*.paa` — otherwise the PBO packs textures only and classes never load.

In a Command Prompt, with `<DayZ Tools>` replaced by the Steam folder `steamapps\common\DayZ Tools` and `<folder>` by this `KeybrosKiwiClothing` folder:

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@KeybrosKiwiClothing\addons -prefix=KeybrosKiwiClothing -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@KeybrosKiwiClothing\mod.cpp` (beside `addons`, not inside the PBO).

Notes:
- PBO **prefix** must stay `KeybrosKiwiClothing` (matches `hiddenSelectionsTextures` and `$PBOPREFIX$`). The server `@` folder can be named `@KeybroKiwianaClothing` or `@KeybrosKiwiClothing` — that name does not rewrite texture paths.
- After packing, confirm the PBO contains `config.cpp` and `KeybrosKiwiClothing\data\*.paa` (not only PAAs).
- Source PNGs and READMEs stay out of the PBO.
