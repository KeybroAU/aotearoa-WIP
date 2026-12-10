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

Convert Project-store `*-print.png` panels with ImageToPAA into `data\` before pack:

| File | Class |
|---|---|
| `chips_grain_waves_co.paa` | `Keybro_Chips_GrainWaves` |
| `chips_rashuns_co.paa` | `Keybro_Chips_Rashuns` |
| `chips_burger_rings_co.paa` | `Keybro_Chips_BurgerRings` |
| `crackers_shapes_co.paa` | `Keybro_Crackers_Shapes` |
| `crackers_cookie_time_co.paa` | `Keybro_Crackers_CookieTime` |
| `canned_fruit_salad_pams.paa` | `Keybro_Can_PamsFruitSalad` (+ `_Opened`) |

PNG sources: `media/food-drink/food/{chips,chocolate,tinned}/…`

## Smirnof spelling

Harri’s upload is `SodaCan_Smirrnof.paa` (**triple** `r`). `config.cpp` points at that exact name.

`SodaCan_Smirnof.paa` (**double** `r`) is kept as an identical alias for older packs / docs. The live texture path is the triple-`r` file.

Class / CE type stay `Keybro_SodaCan_Smirnof` (two `r`s, one `f`) — do not rename the class.

Config paths are `KeybrosKiwiKai\data\<file>`. See `../README.md` for the AddonBuilder command.
