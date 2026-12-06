# KeybrosKiwiKai

New Zealand food and drink reskins for DayZ. Layout matches KeybrosKiwiClothing: `$PBOPREFIX$`, `config.cpp`, `mod.cpp`, textures in `data\`.

## Smirnof can (blank/silver fix)

| | Name |
|---|---|
| Class / CE | `Keybro_SodaCan_Smirnof` |
| Packed PAA (config path) | `data\SodaCan_Smirrnof.paa` (**triple** `r`) |
| Alias also in `data\` | `SodaCan_Smirnof.paa` (same bytes) |

If Item Manager shows a silver can, the PBO is missing `SodaCan_Smirrnof.paa` under prefix `KeybrosKiwiKai\data\`. Rebuild after the file is in this `data\` folder.

## Pack

In a Command Prompt, with `<DayZ Tools>` replaced by the Steam folder `steamapps\common\DayZ Tools` and `<folder>` by this `KeybrosKiwiKai` folder:

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@KeybrosKiwiKai\addons -prefix=KeybrosKiwiKai -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@KeybrosKiwiKai\mod.cpp` (beside `addons`, not inside the PBO).

`include.txt` packs `*.paa` under `data\`. Confirm the built PBO contains `KeybrosKiwiKai\data\SodaCan_Smirrnof.paa` before testing in-game.
