# KeybrosKiwiKai packed textures

Put Harri’s `.paa` files in this folder before AddonBuilder pack. Source `.png` files stay out of the PBO (`include.txt` only packs `*.paa`).

Ready Salted, Munchos, and Anchor milk keep a **double underscore** in the filename (`chips__bluebird_salted_co.paa`, `chips_munchos__tomato_co.paa`, `powdered_milk__anchor_co.paa`).

Required for the reported white/silver items:

| File | Class |
|---|---|
| `chips__bluebird_salted_co.paa` | `Keybro_Chips_BluebirdReadySalted` |
| `powdered_milk__anchor_co.paa` | `Keybro_PowderedMilk_Anchor` |
| `SodaCan_Smirrnof.paa` | `Keybro_SodaCan_Smirnof` |

## Smirnof spelling

Harri’s upload is `SodaCan_Smirrnof.paa` (**triple** `r`). `config.cpp` points at that exact name.

`SodaCan_Smirnof.paa` (**double** `r`) is kept as an identical alias for older packs / docs. The live texture path is the triple-`r` file.

Class / CE type stay `Keybro_SodaCan_Smirnof` (two `r`s, one `f`) — do not rename the class.

Config paths are `KeybrosKiwiKai\data\<file>`. See `../README.md` for the AddonBuilder command.
