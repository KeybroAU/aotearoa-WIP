# DayZ food nutrition multipliers (Keybros / Kiwiana)

**Verdict:** Yes — change hunger/thirst (and disease agents) on custom food skins in `config.cpp` by overriding `class Nutrition` on the child class. No Enforce Script is required for normal packaged food/drink retextures. There is no Nutrition field that directly adds stamina, health, or blood.

**Sources used:** Bohemia `Edible_Base` / `FoodStage` / `PlayerStomach` (DayZ-Script-Diff + DayZ Scripts Wiki); vanilla `DZ/gear/food` & drinks config patterns; aotearoa-WIP `KeybrosKiwiKai`. Project Dayz-rag MCP was unavailable for this pass.

---

## Where hunger, thirst, and “boosts” live

| Player-facing idea | Config field | Digestion effect |
|---|---|---|
| Hunger | `energy` | Added to `GetStatEnergy()` over time |
| Thirst | `water` | Added to `GetStatWater()` over time |
| Stomach fullness | `fullnessIndex` | Stomach volume (`fullnessIndex * remaining quantity`) |
| Disease / “bad food” | `agents`, `agentsPerDigest` | Agent bits applied while digesting |
| Poison (legacy) | `toxicity` | Digested separately; marked obsolete in vanilla debug text |
| Diet weighting | `nutritionalIndex` | Stored on profile; **not** used in `PlayerStomach.GetNutritions` energy/water math |
| Digestion speed factor | `digestibility` | Multiplies digestion points per tick (`0` → treated as `1`) |

**“Boosts” clarification:** Vanilla food does **not** grant stamina, health, or blood through `Nutrition`. Energy and water are the hunger/thirst pools (0–5000). High energy/water only *indirectly* help blood regen via player modifiers. Stamina is a separate handler. Instant heal/stamina needs custom script.

**Keybros V stamina (script):** `Keybro_SodaCan_V` (parent `Keybro_SodaCan_VEnergyBase`) runs `OnConsume` → `KeybrosVStaminaMdfr` (~5 min fill + zero stamina drain, epi-style). Tune `LIFETIME` in `KeybrosKiwiKai/scripts/4_World/Classes/PlayerModifiers/KeybrosVStaminaMdfr.c`. Future V skins should inherit `Keybro_SodaCan_VEnergyBase`.

Runtime path (no FoodStages):

1. Eat/drink → `PlayerStomach.AddToStomach`
2. Profile from `CfgVehicles <ClassName> Nutrition` via `Edible_Base.GetNutritionalProfile`
3. Each tick: energy/water from profile are `/ 100`, then × consumed quantity → `GetStatEnergy()` / `GetStatWater()`

So raw `energy = 400` is not “+400 hunger instantly”; quantity + digestibility + tick rate matter.

---

## Config vs scripts

| Approach | When |
|---|---|
| **`config.cpp` `class Nutrition`** | Packaged cans, chips, cereal, soda — Keybros case |
| **`Food` / `FoodStages` + `nutrition_properties[]`** | Cookable meat/fruit with Raw/Baked/… stages |
| **Scripts** | Only for custom consume logic, special agents, or non-standard items |

**Staged food array order** (`nutrition_properties[]`):

`{ fullnessIndex, energy, water, nutritionalIndex, toxicity, agents, digestibility, agentsPerDigest }`

Keybros parents (`Chips`, `SodaCan_*`, `*Can_Opened`, cereal, etc.) use the flat `Nutrition` block, not FoodStages.

---

## Inherit + override (Keybros pattern)

`KeybrosKiwiKai/config.cpp` currently only sets `scope`, names, and `hiddenSelectionsTextures`. It does **not** declare `Nutrition`, so every skin keeps the **vanilla parent** values (e.g. `Keybro_SodaCan_LnP` → `SodaCan_Cola`; `Keybro_Can_WattiesBeans_Opened` → `BakedBeansCan_Opened`).

To change values, add `class Nutrition` on the **child** (config inheritance replaces nested classes when you redefine them):

```cpp
class Keybro_SodaCan_LiftPlus: SodaCan_Kvass
{
	scope = 2;
	displayName = "Lift Plus";
	descriptionShort = "Sharp citrus energy drink.";
	hiddenSelections[] = {"camoGround"};
	hiddenSelectionsTextures[] = {"KeybrosKiwiKai\\data\\sodacan_liftplus_co.paa"};

	class Nutrition
	{
		fullnessIndex = 1;
		energy = 80;   // more hunger fill than stock soda
		water = 89;
		nutritionalIndex = 1;
		toxicity = 0;
		// agents = 0;           // optional; disease bitmask
		// digestibility = 1;    // optional
		// agentsPerDigest = 0;  // optional
	};
};
```

Opened tin example (nutrition lives on **opened** classes; closed cans usually have `varQuantityMax = 0` and no edible Nutrition):

```cpp
class Keybro_Can_WattiesBeans_Opened: BakedBeansCan_Opened
{
	scope = 2;
	displayName = "Wattie's Baked Beans";
	descriptionShort = "Wattie's baked beans in tomato sauce.";
	hiddenSelections[] = {"camoGround"};
	hiddenSelectionsTextures[] = {"KeybrosKiwiKai\\data\\watties_beans.paa"};

	class Nutrition
	{
		fullnessIndex = 1.5;
		energy = 123;  // start from parent, then tune
		water = 70;
		nutritionalIndex = 1;
		toxicity = 0;
	};
};
```

Vanilla-scale reference (1.0-era dump; always re-check current `DZ/gear/food` / `DZ/gear/drinks` on your build):

- Soda base: roughly `energy ≈ 43.5`, `water ≈ 89`
- `BakedBeansCan_Opened`: `fullnessIndex 1.5`, `energy 123`, `water 70`
- `TacticalBaconCan_Opened`: `fullnessIndex 2`, `energy 548`, `water 12.5`
- Cereal box: `fullnessIndex 2.5`, `energy 399`, `water 3`

Older soda dumps used `totalVolume`; current script reads **`fullnessIndex`** — prefer that name.

---

## Caveats (CE / types / balance)

1. **Server CE / types.xml** — Nutrition is **not** in `types.xml`. Loot is separate (`KeybrosKiwiKai/ce/types.xml`). Changing nutrition does not change spawn rates; changing CE does not change hunger/thirst.
2. **Opened vs closed** — Override Nutrition on `*_Opened` (and ready-to-eat items). Closed `*Can` skins stay non-edible like vanilla.
3. **Quantity** — Inherited `varQuantityInit` / `Max` caps how much can be eaten; raising energy without changing quantity still changes per-unit yield.
4. **Balance** — Stacking high `energy`/`water` on common Town food makes early-game trivial. Prefer small deltas vs parent unless the item is meant to be premium.
5. **Agents** — Raising `agents` can add food poisoning / disease; leave `0` unless intentional.
6. **No script needed** for multipliers; avoid `modded class` unless you need behaviour vanilla config cannot express.
7. **Verify on the live build** — Unpack current `DZ_Gear_Food` / `DZ_Gear_Drinks` (or use in-game food nutrition debug) before shipping numbers; community dumps can lag the live game.

---

## Repo status (aotearoa-WIP)

- Food skins: `/agent/repos/aotearoa-WIP/KeybrosKiwiKai/config.cpp` — inherit-only textures today.
- CE kit: `/agent/repos/aotearoa-WIP/KeybrosKiwiKai/ce/types.xml` — spawn only; unrelated to Nutrition.
- To tune hunger/thirst later: add `class Nutrition` on the specific `Keybro_*` classes (opened cans + sodas/chips/etc. as needed). No PR from this research note.
