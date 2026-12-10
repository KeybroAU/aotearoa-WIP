# KeybrosPlateCarrierSlots

Standalone DayZ config addon: lets **plate carrier pouches** attach into the vanilla **Holster** slot (`VestHolster`) as a second pouch set. Pack and edit separately from `KeybrosKiwiClothing` / `kiwide`.

## What changes

| Class | Change |
|---|---|
| `PlateCarrierPouches` | `inventorySlot[] += { "VestHolster" }` |
| `PlateCarrierVest` (+ Keybro children) | Unchanged — already has `VestHolster` |

Keybro reskins (`PlateCarrierVest_kiwicamo`, `PlateCarrierVest_kiwide`) inherit from `PlateCarrierVest`, so they pick this up with no classname list here.

## requiredAddons

```
DZ_Data
DZ_Characters
DZ_Characters_Vests
```

No hard dependency on the clothing skin PBOs.

## Pack (separate PBO)

`include.txt` is an AddonBuilder **whitelist** — it lists `*.cpp` and `$PBOPREFIX$` so the PBO gets `config.cpp` (there are no textures in this pack).

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@KeybrosPlateCarrierSlots\addons -prefix=KeybrosPlateCarrierSlots -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@KeybrosPlateCarrierSlots\mod.cpp` (beside `addons`, not inside the PBO).

Load order: after vanilla characters/vests. Load beside (not inside) `@KeybrosKiwiClothing` / `@kiwide`.

## In-game check

1. Equip a plate carrier (vanilla or Keybro camo).
2. Attach one `PlateCarrierPouches` to the normal pouch slot.
3. Attach a second `PlateCarrierPouches` to the holster slot.
