# KeybrosKiwiKai packed textures

Put Harri’s `.paa` files in this folder before AddonBuilder pack. Source `.png` files stay out of the PBO (`include.txt` only packs `*.paa`).

Ready Salted and Munchos keep a **double underscore** in the filename (`chips__bluebird_salted_co.paa`, `chips_munchos__tomato_co.paa`).

Required for the reported white/silver items:

| File | Class |
|---|---|
| `chips__bluebird_salted_co.paa` | `Keybro_Chips_BluebirdReadySalted` |
| `powdered_milk_anchor_co.paa` | `Keybro_PowderedMilk_Anchor` |
| `SodaCan_Smirnof.paa` | `Keybro_SodaCan_Smirnof` |

Config paths are `KeybrosKiwiKai\data\<file>`. Pack with `-prefix=KeybrosKiwiKai` (see `KeybrosKiwiClothing/README.md` for the AddonBuilder pattern).
