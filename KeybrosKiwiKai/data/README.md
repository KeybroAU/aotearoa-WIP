# KeybrosKiwiKai packed textures

Put Harri’s `.paa` files in this folder before AddonBuilder pack. Source `.png` files stay out of the PBO (`include.txt` only packs `*.paa`).

Ready Salted, Munchos, and Anchor milk keep a **double underscore** in the filename (`chips__bluebird_salted_co.paa`, `chips_munchos__tomato_co.paa`, `powdered_milk__anchor_co.paa`).

Required for the reported white/silver items:

| File | Class |
|---|---|
| `chips__bluebird_salted_co.paa` | `Keybro_Chips_BluebirdReadySalted` |
| `powdered_milk__anchor_co.paa` | `Keybro_PowderedMilk_Anchor` |
| `SodaCan_Smirrnof.paa` | `Keybro_SodaCan_Smirnof` |

## Snack wave (KEY-60) — expected PAAs

Legacy Chips classnames kept for CE; Harri’s asset-list salted remounts use Crackers (below).

| File | Class |
|---|---|
| `chips_grain_waves_co.paa` | `Keybro_Chips_GrainWaves` |
| `chips_rashuns_co.paa` | `Keybro_Chips_Rashuns` |
| `chips_burger_rings_co.paa` | `Keybro_Chips_BurgerRings` |
| `crackers_shapes_co.paa` | `Keybro_Crackers_Shapes` |
| `crackers_cookie_time_co.paa` | `Keybro_Crackers_CookieTime` |
| `canned_Fruitsalad.paa` | `Keybro_Can_PamsFruitSalad` (+ `_Opened`) |

## Salted crackers + lollies (Harri asset list)

All inherit vanilla `Crackers` (same UV as `salted_crackers_thins_co` / salted packs). Not CandyBox.

| File | Class |
|---|---|
| `salted_BurgerRings.paa` | `Keybro_Crackers_BurgerRings` |
| `salted_GrainWaves.paa` | `Keybro_Crackers_GrainWaves` |
| `salted_Rashuns.paa` | `Keybro_Crackers_Rashuns` |
| `salted_ChickenCrimpy.paa` | `Keybro_Crackers_ChickenCrimpy` |
| `salted_CheeseBacon.paa` | `Keybro_Crackers_CheeseBacon` (rename local `salted_Cheese&Bacon.paa` — no `&`) |
| `salted_pizza.paa` | `Keybro_Crackers_Pizza` |
| `salted_ToffeePops.paa` | `Keybro_Crackers_ToffeePops` |
| `Jetplanes.paa` | `Keybro_Crackers_Jetplanes` |
| `Minties.paa` | `Keybro_Crackers_Minties` |
| `WineGums.paa` | `Keybro_Crackers_WineGums` |
| `FruitBurst.paa` | `Keybro_Crackers_FruitBurst` |
| `LollyScramble.paa` | `Keybro_Crackers_LollyScramble` |
| `PineappleLumps.paa` | `Keybro_Crackers_PineappleLumps` |
| `HokeyPokey.paa` | `Keybro_Crackers_HokeyPokey` |
| `MilkBottles.paa` | `Keybro_Crackers_MilkBottles` |
| `Milkshakes.paa` | `Keybro_Crackers_Milkshakes` |
| `TangyFruits.paa` | `Keybro_Crackers_TangyFruits` — **often missing from Harri’s 71-PAA dump**; convert Library `media/…/lollies/tangy-fruits/tangy-fruits-print.png` |
| `zagorky_Spaceman.paa` | `Keybro_Crackers_Spaceman` (Library: `media/…/lollies/spaceman/`) |

`crackers_shapes_co.paa` / `crackers_cookie_time_co.paa` (KEY-60 table above) are **not** the same files as `salted_*` flavour packs — Shapes BBQ and Cookie Time need those stems or they load white.

## Cereal / extras from asset list

| File | Class |
|---|---|
| `cerealbox_HoneyPuff.paa` | `Keybro_Cereal_HoneyPuffs` |
| `cerealbox_Milo.paa` | `Keybro_Cereal_Milo` |
| `cerealbox_NUTRIGRAIN.paa` | `Keybro_Cereal_NutriGrain` |
| `RiceCrispies.paa` | `Keybro_Cereal_RiceCrispies` |
| `zagorky_CherryRipe.paa` | `Keybro_Zagorky_CherryRipe` |
| `FoodCan_250g_TUX_CO.paa` | `Keybro_Can_Tux` (+ `_Opened`) |

PNG sources: `media/food-drink/food/{chips,chocolate,tinned,lollies,cereal}/…`

## Smirnof spelling

Harri’s upload is `SodaCan_Smirrnof.paa` (**triple** `r`). `config.cpp` points at that exact name.

`SodaCan_Smirnof.paa` (**double** `r`) is kept as an identical alias for older packs / docs. The live texture path is the triple-`r` file.

Class / CE type stay `Keybro_SodaCan_Smirnof` (two `r`s, one `f`) — do not rename the class.

Config paths are `KeybrosKiwiKai\data\<file>`. See `../README.md` for the AddonBuilder command.
