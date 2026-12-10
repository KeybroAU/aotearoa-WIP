# KeybrosTacticalBeltSlots

Standalone DayZ config addon: lets vanilla **First Aid Kit** (`FirstAidKit`) attach to the **Tactical Belt** (`MilitaryBelt`) in the knife-sheath slot **or** the canteen slot.

Edit only this folder — it is not part of `KeybrosKiwiClothing`.

## What it does

| Side | Class | Change |
|---|---|---|
| Host belt | `MilitaryBelt` | Already has `Belt_Back` + `Belt_Left` (no change; commented template in `config.cpp` if you need to add them) |
| Attachable | `FirstAidKit` | `inventorySlot[] += { "Belt_Back", "Belt_Left" }` |

Slot names (reuse vanilla proxies/icons):

- `Belt_Back` — sheath spot (ghost: knifeholster)
- `Belt_Left` — canteen spot

## requiredAddons

```
DZ_Data
DZ_Characters
DZ_Characters_Belts
DZ_Gear_Containers
```

Listed in `CfgPatches` so this PBO loads after vanilla belt + First Aid Kit definitions.

## Pack as its own PBO

`include.txt` is an AddonBuilder **whitelist**. It must list `*.cpp` and `$PBOPREFIX$` — otherwise the PBO packs empty / without config.

In a Command Prompt, with `<DayZ Tools>` = Steam `steamapps\common\DayZ Tools` and `<folder>` = this `KeybrosTacticalBeltSlots` folder:

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@KeybrosTacticalBeltSlots\addons -prefix=KeybrosTacticalBeltSlots -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@KeybrosTacticalBeltSlots\mod.cpp` (beside `addons`, not inside the PBO).

Load order: anywhere after vanilla `DZ_Characters_Belts` / `DZ_Gear_Containers` (the `requiredAddons` entries enforce that).

## Harri edit tips

- Swap belt classname in `config.cpp` if you add a Keybro retexture of `MilitaryBelt`.
- To allow another medical kit: copy the `FirstAidKit` block and change the class name (forward-declare its parent if not `Container_Base`).
- Never replace `attachments[]` / `inventorySlot[]` with `=` — always `+=`.
