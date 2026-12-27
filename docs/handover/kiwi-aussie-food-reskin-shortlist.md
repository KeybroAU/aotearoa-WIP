# KeybrosKiwiKai — NZ/AU grocery reskin shortlist (NEW)

**Date:** 2026-12-14 (Australia/Brisbane)  
**Task:** KEY-89 — more food reskin ideas  
**Constraint:** Real brand packaging only (Harri photos / supermarket masters). Flat crop + clarity clean — no AI reinterpretations (`preferences.md`).  
**Already covered:** sodas/RTDs/energy, beers listed in the brief, chips (Bluebird/Munchos/Grain Waves/Rashuns/Burger Rings), crackers/biscuits (Shrewsbury/Thins/Shapes×4/Cookie Time/Toffee Pops), lolly Crackers pack, staples (risotto/Anchor powder/Manuka/cereals), Zagorky chocolate set, tins (Whiskers/Tux/Hellers/Sealord/Pam’s/Wattie’s/PB). Do **not** re-suggest those as new.

**Vanilla parents in use / available:** `SodaCan_*`, `Chips`, `Crackers`, `BoxCerealCrunchin`, `Zagorky` / `ZagorkyChocolate` / `ZagorkyPeanuts`, `Rice`, `PowderedMilk`, `Honey`, `Marmalade` (jar — unused so far), canned parents (`CatFoodCan`, `DogFoodCan`, `TacticalBaconCan`, `TunaCan`, `SardinesCan`, `PeachesCan`, `BakedBeansCan`, `SpaghettiCan`, `UnknownFoodCan`).

---

## Priority 0 — Media already in Project store, not yet a KiwiKai class

Wire these first: layers/refs already under `media/food-drink/`. Config + CE + PAA only.

| # | Product | Market | Vanilla parent | Media path | Why |
|---|---|---|---|---|---|
| 1 | **Vegemite** | AU (NZ shelves too) | `Marmalade` | `food/spreads/vegemite/` | Iconic AU jar; jar mesh fits; packaging ready |
| 2 | **Sanitarium Marmite (NZ)** | NZ | `Marmalade` | `food/spreads/marmite-nz/` | NZ counterpart to Vegemite; same mesh |
| 3 | **Bundaberg Ginger Beer** | AU/NZ | `SodaCan_Kvass` / `SodaCan_Cola` | `drinks/soda/bundaberg-ginger-beer/` | Soft drink (not Bundy Rum & Cola RTD); can/bottle label already flattened |
| 4 | **Victoria Bitter (VB)** | AU | `SodaCan_Cola` | `drinks/beer/victoria-bitter/` | Harri can photo already cropped |
| 5 | **Jameson Irish Whiskey Dry & Lime** | AU/NZ | `SodaCan_Cola` | `drinks/rtd/jameson-dry-lime/` | RTD gap; wrap/layer present |
| 6 | **V Energy Guarana** | NZ/AU | `Keybro_SodaCan_VEnergyBase` | `drinks/energy/v-energy-guarana/` | Script parent already anticipates Guarana skins |
| 7 | **Corona Extra** | AU/NZ | `SodaCan_Cola` | `drinks/beer/corona-extra/` | Label layer ready (note: bottle→can UV stretch like other beer skins) |
| 8 | **Tooheys New** | AU | `SodaCan_Cola` | `drinks/beer/tooheys-new/` | Distinct from Tooheys Extra Dry already shipped |

**Hold / awkward mesh (media exists, don’t rush):**

| Product | Media | Issue |
|---|---|---|
| Tip Top Hokey Pokey tub | `food/ice-cream/tip-top-hokey-pokey/` | No ice-cream tub parent; tub ≠ can/bar/cracker. Skip unless Harri accepts a stretch (`UnknownFoodCan` / `PowderedMilk`) |
| Anchor Butter | `food/spreads/anchor-butter/` | Brick/tub ≠ jar/can. Prefer skip or late `Marmalade` stretch |
| Pics Peanut Butter | `food/spreads/pics-peanut-butter/` | Category already filled by `Keybro_Can_PB`; only worth it as a branded PB rename/skin if Harri wants Pics specifically |

---

## Priority 1 — High-value NEW grocery (easy to photograph, clean parents)

No Project media yet — supermarket pack shot or Harri photo is enough.

### Spreads / jars (`Marmalade` / `Honey`)

| Product | Parent | Notes |
|---|---|---|
| **Chelsea Golden Syrup** (NZ tin) | `Honey` or `UnknownFoodCan` | Classic NZ pantry; golden tin reads well |
| **Promite** | `Marmalade` | Third yeast-spread beat after Vegemite/Marmite |
| **Bonox** | `Marmalade` or `UnknownFoodCan` | AU beef-extract jar/tin nostalgia |

### Chips (`Chips`)

| Product | Notes |
|---|---|
| **Cheezels** | AU/NZ ring-cheese classic; bag UV like Burger Rings |
| **Twisties Cheese** (or Chicken) | Instantly recognisable; Bluebird/Smith’s aisle neighbour |
| **Thins Light & Tangy** or **Original** | Thin-cut bag; fills “Thins” name gap without overlapping Bluebird |
| **Doritos Cheese Supreme** | Ubiquitous AU/NZ; bold bag art photographs cleanly |
| **CC’s** (Dutch Cheese / Original) | NZ party-bag staple |

### Crackers / biscuits (`Crackers`)

| Product | Notes |
|---|---|
| **Griffin’s Gingernuts** | NZ biscuit tin culture; square pack → cracker UV |
| **Griffin’s Super Wine** | Soft plain biscuit; everyday NZ |
| **Arnott’s Scotch Finger** | AU/NZ biscuit aisle hero |
| **Arnott’s Monte Carlo** or **Iced VoVo** | Strong brand recognition; VoVo is very AU |
| **Cabin Bread / Cabin Crackers** | NZ savoury staple |
| **Vita-Weat** | Crispbread pack maps cleanly |

### Chocolate bars (`Zagorky` / `ZagorkyChocolate` / `ZagorkyPeanuts`)

| Product | Parent | Notes |
|---|---|---|
| **Cadbury Crunchie** | `ZagorkyChocolate` | Honeycomb bar — NZ/AU classic |
| **Cadbury Flake** | `Zagorky` | Simple wrapper |
| **Cadbury Picnic** | `ZagorkyPeanuts` | Nut/chewy bar fit |
| **Violet Crumble** | `ZagorkyChocolate` | AU honeycomb rival to Crunchie |
| **Nestlé Aero** (mint or milk) | `ZagorkyChocolate` | Common fridge bar |
| **Caramello Koala** | `ZagorkyChocolate` | AU kid classic |
| **Whittaker’s Hazella** or **White Macadamia** | `Zagorky` / `ZagorkyPeanuts` | Extend Whittaker’s line without repeating CM/Dark/PS |

### Cereal (`BoxCerealCrunchin`)

| Product | Notes |
|---|---|
| **Kellogg’s Coco Pops** | Box UV already solved for other cereals |
| **Kellogg’s Corn Flakes** | Baseline cereal; easy pack shot |
| **Sanitarium Skippy Cornflakes** | NZ brand beat |
| **Kellogg’s Sultana Bran** | Fills “bran” gap |

### Soft drinks / energy (`SodaCan_*`)

| Product | Notes |
|---|---|
| **Mother** (Original) | AU energy can; distinct from V/Monster |
| **Solo** | AU lemon soft drink can |
| **Passiona** | Passionfruit soda; very AU |
| **Schweppes Lemonade** or **Ginger Ale** | Ubiquitous; clean can art |
| **Powerade Mountain Blast** or **Gatorade** | Sports can if Harri wants gym-aisle loot |

### Beer / RTD (`SodaCan_*`) — only if more cans wanted after P0

| Product | Notes |
|---|---|
| **Lion Red** or **Lion Brown** | NZ pub classics not yet skinned |
| **Monteith’s Original** or **Black** | NZ craft-leaning but still supermarket cans |
| **Woodstock Bourbon & Cola** | NZ RTD staple (gap vs AU bourbon RTDs) |
| **UDL** (Vodka Rush / Lemon) | AU RTD can |
| **Hahn Super Dry** or **Pure Blonde** | AU mid-strength cans |

### Tins (`*Can` parents)

| Product | Parent | Notes |
|---|---|---|
| **Wattie’s Creamed Corn** or **Whole Kernel Corn** | `PeachesCan` / `BakedBeansCan` | Same Wattie’s art language as beans/spaghetti |
| **Wattie’s Tomatoes** (crushed/whole) | `PeachesCan` | Pantry staple |
| **Wattie’s Creamed Rice** | `PeachesCan` / `UnknownFoodCan` | Dessert tin; strong NZ nostalgia |
| **Greenseas** or **John West** tuna | `TunaCan` | Second tuna brand beside Sealord |
| **Palm Corned Beef** | `UnknownFoodCan` / `TacticalBaconCan` | Survival-pantry vibe |
| **Spam** Classic | `UnknownFoodCan` | Sold AU/NZ; instantly readable |
| **Carnation Evaporated Milk** | `PowderedMilk` or `UnknownFoodCan` | Tin silhouette close enough |

### Staples

| Product | Parent | Notes |
|---|---|---|
| **SunRice** (white long grain) | `Rice` | Beside risotto rice |
| **Gregg’s Instant Coffee** jar | Skip unless jar parent accepted (`Marmalade` stretch) | Mesh mismatch risk |

### Lollies (`Crackers` — same salted-cracker UV convention)

| Product | Notes |
|---|---|
| **Jaffas** | NZ cinema classic; bag or box |
| **Allen’s Party Mix** or **Snakes Alive** | AU lolly bag |
| **Chicos** | AU |
| **Spearmint Leaves** | AU leaf sweets |
| **Fantales** | Wrapper bag / box |
| **Clinkers** | AU |

---

## Priority 2 — Nice-to-have / flavour variants (after P0–P1)

- Bluebird Sour Cream & Onion / Twisties BBQ  
- Shapes **Nacho Cheese** / **Chicken Crowns** (if still on shelves)  
- Monster **Ultra Paradise** / **Mango Loco** (energy colour variants)  
- Steinlager **Pure** / Speight’s **Summit**  
- Nestlé **Milo** drink powder tin → `PowderedMilk` (distinct from Milo cereal box)  
- **Chocolate Fish** (NZ) → `ZagorkyChocolate` or `Crackers`  
- **L&P soft drink bottle label** already have can — skip unless Harri wants multi-SKU  

---

## Explicitly out of scope (per prefs / brief)

- All Blacks or other trademark-heavy redesigns needing invented art  
- AI-regenerated “inspired by” packaging  
- Re-listing anything already in the covered list / current `KeybrosKiwiKai` `CfgPatches` units  
- Ice-cream tubs / butter bricks until Harri picks a deliberate mesh stretch  

---

## Recommended build order

1. **P0 spreads:** Vegemite + Marmite NZ → introduce `Marmalade` parent to the mod.  
2. **P0 cans:** Bundaberg Ginger Beer, VB, Jameson Dry & Lime, V Guarana, Corona, Tooheys New.  
3. **P1 pantry icons:** Chelsea Golden Syrup, Cheezels or Twisties, Crunchie/Flake, Griffin’s Gingernuts, Wattie’s Creamed Corn/Rice.  
4. **P1 loot variety:** Mother/Solo, Lion Red, Woodstock, Coco Pops, Jaffas.

**Harri ask:** Confirm P0 wire-up first (media already exists), then which P1 category to photograph next (chips vs chocolate vs tins).
