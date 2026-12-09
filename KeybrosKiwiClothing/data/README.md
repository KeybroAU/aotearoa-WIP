# KeybrosKiwiClothing textures

Packed textures for this addon go here as `.paa` files. AddonBuilder only packs `*.paa` (see `../include.txt`).

Drop Harri’s clothing inventory PAAs here with these exact filenames:

| File | Class |
|---|---|
| `tshirt_keybro_co.paa` | `Tshirt_keybrogaming` |
| `tshirt_AB_co.paa` | `Tshirt_AB` |
| `tshirt_black_ZEN.paa` | `Tshirt_black_ZEN` |
| `tshirt_chch_co.paa` | `Tshirt_chch` |
| `tshirt_HF.paa` | `Tshirt_HF` |
| `tshirt_kiwi.paa` | `Tshirt_kiwi` |
| `tshirt_kiwicamo.paa` | `Tshirt_kiwicamo` |
| `tshirt_kiwi_bush_co.paa` | `Tshirt_kiwi_bush` |
| `tshirt_kiwi_swamp_co.paa` | `Tshirt_kiwi_swamp` |
| `tshirt_kiwi_alpine_co.paa` | `Tshirt_kiwi_alpine` |
| `tshirt_kiwi_coastal_co.paa` | `Tshirt_kiwi_coastal` |
| `tshirt_kiwi_dusk_co.paa` | `Tshirt_kiwi_dusk` |
| `tshirt_kiwi_volcanic_co.paa` | `Tshirt_kiwi_volcanic` |
| `tshirt_kiwi_tussock_co.paa` | `Tshirt_kiwi_tussock` |
| `tshirt_kiwide.paa` | `Tshirt_kiwide_classic` |
| `tshirt_kiwide_black.paa` | `Tshirt_kiwide_black` |
| `tshirt_kiwide_blk2.paa` | `Tshirt_kiwide_blk2` |
| `tshirt_white_co.paa` | `Tshirt_white` |
| `tshirt_ZenBlack.paa` | `Tshirt_ZenBlack` |
| `hoodie_fonterra.paa` | `Hoodie_fonterra` |
| `hoodie_kiwi_bush_co.paa` | `Hoodie_kiwi_bush` |
| `hoodie_kiwi_swamp_co.paa` | `Hoodie_kiwi_swamp` |
| `hoodie_kiwi_alpine_co.paa` | `Hoodie_kiwi_alpine` |
| `hoodie_kiwi_coastal_co.paa` | `Hoodie_kiwi_coastal` |
| `hoodie_kiwi_dusk_co.paa` | `Hoodie_kiwi_dusk` |
| `hoodie_kiwi_volcanic_co.paa` | `Hoodie_kiwi_volcanic` |
| `hoodie_kiwi_tussock_co.paa` | `Hoodie_kiwi_tussock` |
| `BeanieHat_fonterra.paa` | `BeanieHat_fonterra` |
| `ballisticvest_kiwicamo.paa` | `PlateCarrierVest_kiwicamo` |
| `mich2001_kiwi.paa` | `BallisticHelmet_kiwi` |
| `tortila_Kiwide.paa` | `TortillaBag_tortila_Kiwide` |

## Kiwi terrain camo — ImageToPAA targets (KEY-61)

Print-layer sources (Project store `media/clothing-layers/kiwi-camo/`): pattern-fill the tee/hoodie UV `_co` islands in GIMP, then convert with ImageToPAA / TexView2 into these exact `data\` filenames before packing:

| Colourway | Source PNG | Tee PAA | Hoodie PAA |
|---|---|---|---|
| Bush | `bush/kiwi-bush-fern-undergrowth.png` | `tshirt_kiwi_bush_co.paa` | `hoodie_kiwi_bush_co.paa` |
| Swamp | `swamp/kiwi-swamp-raupo-reed.png` | `tshirt_kiwi_swamp_co.paa` | `hoodie_kiwi_swamp_co.paa` |
| Alpine | `alpine/kiwi-alpine-schist.png` | `tshirt_kiwi_alpine_co.paa` | `hoodie_kiwi_alpine_co.paa` |
| Coastal | `coastal/kiwi-coastal-kelp.png` | `tshirt_kiwi_coastal_co.paa` | `hoodie_kiwi_coastal_co.paa` |
| Dusk | `dusk/kiwi-dusk-twilight.png` | `tshirt_kiwi_dusk_co.paa` | `hoodie_kiwi_dusk_co.paa` |
| Volcanic | `volcanic/kiwi-volcanic-scoria.png` | `tshirt_kiwi_volcanic_co.paa` | `hoodie_kiwi_volcanic_co.paa` |
| Tussock | `tussock/kiwi-tussock-gold.png` | `tshirt_kiwi_tussock_co.paa` | `hoodie_kiwi_tussock_co.paa` |

Expected drop-in list (14 files):

```
tshirt_kiwi_bush_co.paa
tshirt_kiwi_swamp_co.paa
tshirt_kiwi_alpine_co.paa
tshirt_kiwi_coastal_co.paa
tshirt_kiwi_dusk_co.paa
tshirt_kiwi_volcanic_co.paa
tshirt_kiwi_tussock_co.paa
hoodie_kiwi_bush_co.paa
hoodie_kiwi_swamp_co.paa
hoodie_kiwi_alpine_co.paa
hoodie_kiwi_coastal_co.paa
hoodie_kiwi_dusk_co.paa
hoodie_kiwi_volcanic_co.paa
hoodie_kiwi_tussock_co.paa
```

Pants are not wired (no pants parent/pattern in this pack yet).

## Notes

- Config paths are `KeybrosKiwiClothing\data\<file>.paa`.
- If the inventory only has `mich2001_kiwi.png`, convert it to `mich2001_kiwi.paa` before packing.
- Do not pack the duplicate `tshirt_keybro_co.png` — use the `.paa` only.
- Print-layer PNGs for GIMP work stay in the Project store under `media/clothing-layers/` (not packed).
- `include.txt` already whitelists `*.paa` / `data\*.paa` — no include change needed for the new camo PAAs.
