# KeybrosKiwiKai

New Zealand food and drink reskins for DayZ. Layout matches KeybrosKiwiClothing: `$PBOPREFIX$`, `config.cpp`, `mod.cpp`, textures in `data\`, scripts in `scripts\`, mission CE in `ce\`.

## If new items “are in config” but not in-game

Config + PAAs + a fresh PBO are **not enough** for world loot. Split the symptom:

| What you see | Cause | Fix |
|---|---|---|
| Class **missing** from admin spawn / Item Manager | Client/server not loading this `@KeybrosKiwiKai` (Workshop stale copy, wrong launch path, or PBO without `config.cpp`) | Launch the Desktop `@KeybrosKiwiKai` you just built; confirm `addons\KeybrosKiwiKai.pbo` timestamp; extract PBO and check `config.bin` / classnames |
| Class **spawns** but white / silver / wrong texture | PAA missing under `KeybrosKiwiKai\data\` **inside the PBO**, or filename ≠ config path | See `data/README.md`; rename `&` / underscore mismatches; rebuild |
| Class works in admin spawn but **never on the map** | `ce/types.xml` is **not packed into the PBO** | Install CE on the **server mission** (below) |

### Central Economy (required for map spawn)

`types.xml` in the AddonBuilder source folder (or next to `config.cpp` on the Desktop) does **nothing** by itself. Copy repo CE onto the mission:

```
mpmissions\<mission>\keybroskai_ce\types.xml
```

Use the file from `KeybrosKiwiKai/ce/types.xml` (77 spawnable classes). In that mission’s `cfgeconomycore.xml`, inside `<economycore>`:

```xml
<ce folder="keybroskai_ce">
    <file name="types.xml" type="types" />
</ce>
```

Restart the server. Existing persistence may keep old loot until restock / wipe — admin-spawn the classname to confirm the mod itself is fine.

Opened tin and jar variants (`*_Opened`) are in CE with `nominal` 0, `crafted="1"` and a 9000 second lifetime, matching vanilla opened cans. Only closed cans spawn.

### Clean pack folder (Desktop)

Keep the AddonBuilder source folder lean. Required:

- `config.cpp`, `$PBOPREFIX$`, `include.txt`, `mod.cpp`
- `data\*.paa` (textures config points at)
- `scripts\` (V energy stamina — required because `CfgMods` loads `KeybrosKiwiKai/scripts/4_World`)

Move out of the pack root before building: `labels\`, `reskinned completed\`, `co-dayz files\`, loose PAAs/PNGs beside `config.cpp`, `textures.lst`, and any `types` / `types.xml` copy (CE is mission-side only).

`include.txt` whitelists `*.cpp`, `*.c`, `$PBOPREFIX$`, `*.paa`, `data\*.paa`, `scripts\*\*`. Junk folders are skipped; root `types.xml` is **not** packed and is **not** read by the game from the mod.

### Ampersand filename

Do **not** ship `salted_Cheese&Bacon.paa`. Config expects:

`KeybrosKiwiKai\data\salted_CheeseBacon.paa`

On the Desktop: rename `data\salted_Cheese&Bacon.paa` → `salted_CheeseBacon.paa`, then rebuild.

## V energy stamina boost

| | |
|---|---|
| Classes | `Keybro_SodaCan_V` (and any future child of `Keybro_SodaCan_VEnergyBase`) |
| Effect | Fill stamina + zero stamina drain for **5 minutes** (vanilla epi-style depletion multiplier) |
| Duration | `KeybrosVStaminaMdfr.LIFETIME` in `scripts/4_World/Classes/PlayerModifiers/KeybrosVStaminaMdfr.c` (seconds) |
| Strength | Uses `EStaminaMultiplierTypes.EPINEPHRINE` (vanilla multiplier `0`). Change activate/deactivate there only if you register a custom stamina multiplier. |

Nutrition `energy`/`water` alone cannot grant stamina — this is Enforce Script (`OnConsume` → custom modifier). Copy `scripts\` into the Desktop pack folder or V stamina will not run (food classes still load from config).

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

After pack, spot-check the PBO contains at least:

- `KeybrosKiwiKai\config.cpp` or binarized config
- `KeybrosKiwiKai\data\canned_Fruitsalad.paa`
- `KeybrosKiwiKai\data\watties_beans.paa`
- `KeybrosKiwiKai\data\SodaCan_Smirrnof.paa`
- `KeybrosKiwiKai\scripts\4_World\...` (for V stamina)

`types.xml` will **not** be inside the PBO — that is expected.
