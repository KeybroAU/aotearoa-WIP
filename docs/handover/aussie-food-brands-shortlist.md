# Aussie food brands shortlist (NEW) — KEY-96

**Updated:** 2026-12-27 (Australia/Brisbane AEST)  
**Wave 1 shipped (`KeybroAU/aotearoa-WIP` `main`, PR #80, commit `c184d4f`):** 7 Grade A Aussie skins merged into `KeybrosKiwiKai` (`Keybro_SodaCan_XXXXBitter`, `Keybro_SodaCan_PureBlonde`, `Keybro_Chips_SmithsOriginal`, `Keybro_Chips_RedRockDeliHoneySoy`, `Keybro_Chips_RedRockDeliSweetChilli`, `Keybro_Chips_RedRockDeliSeaSalt`, `Keybro_Zagorky_MonteCarlo`).  
**Wave 2 in progress (cloud):** upgrading 5 weak refs and prepping UV sheets ahead of `ImageToPAA` once `DESKTOP-9A5BBKB` is back online.

**Original date:** 2026-12-14 (Australia/Brisbane)  
**Ask:** Harri — find more Aussie food brands; separate `aussie-layers` folder first (no config/PR unless clean stubs later).  
**Checked against:** `KeybrosKiwiKai/config.cpp` displayNames + KEY-89 shortlist (`docs/kiwi-aussie-food-reskin-shortlist.md`).  
**Prefs:** real packaging only; flat crop / clarity — no AI reinterpretation (`preferences.md`).

**Drink packaging rule (Harri 2026-12-14):** soft drinks / beer / RTDs / energy = **cans only**. No bottles (bottles only if spirits are added later). Bottle masters backed up under each product `refs/backup/`.

**Flat labels (Harri 2026-12-14):** active drink can layers are orthographic **flat UV rectangles** (KEY-91 camoGround style) — scanline cylinder unwrap, metal rims trimmed, transparent outside. Before/after: `media/food-drink/_qa/key96-can-flatten-ba/`.

**Media root:** `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/`

---

## Already shipped (do not re-add)

Includes KEY-89 P0/P1 already in config: Vegemite, Bundaberg Ginger Beer + Rum & Cola, XXXX (Gold), Tooheys Extra Dry / New, Tim Tam, Cherry Ripe, Cadbury Crunchie/Flake/Picnic, Caramello Koala, Violet Crumble, Cheezels, Twisties, Thins, Doritos, Arnott’s Scotch Finger / Iced VoVo / Shapes / Vita-Weat, Solo, Passiona, Mother, Hahn, Allen’s Party Mix, Fantales, Clinkers, Chicos, Promite, Bonox, John West, Spam, etc.

**Skipped duplicates:** Vegemite (exists). Tim Tam base exists — **Double Coat** listed as variant only.

---

## Priority shortlist (NEW) — layers produced

Quality key: **A** = supermarket/retailer flat master · **B** = usable OFF/studio but phone-angled or 3D bag · **Can** = confirmed aluminum can pack shot (drinks).

| # | Product | Parent hint | Quality | Layer path |
|---|---|---|---|---|
| 1 | **Smith’s Original** Crinkle | `Chips` | A | `chips/smiths-original/layers/` |
| 2 | **Smith’s Salt & Vinegar** | `Chips` | B | `chips/smiths-salt-vinegar/layers/` |
| 3 | **Smith’s Barbecue** | `Chips` | B | `chips/smiths-barbecue/layers/` |
| 4 | **Red Rock Deli Sea Salt** | `Chips` | A (Coles) | `chips/red-rock-deli-sea-salt/layers/` |
| 5 | **Red Rock Deli Honey Soy Chicken** | `Chips` | A (Coles) | `chips/red-rock-deli-honey-soy/layers/` |
| 6 | **Red Rock Deli Sweet Chilli & Sour Cream** | `Chips` | A (Coles) | `chips/red-rock-deli-sweet-chilli/layers/` |
| 7 | **Arnott’s Monte Carlo** | `Crackers` | A (retailer) | `biscuits/arnotts-monte-carlo/layers/` |
| 8 | **Arnott’s Mint Slice** | `Crackers` / `ZagorkyChocolate` | B | `biscuits/arnotts-mint-slice/layers/` |
| 9 | **Arnott’s Jatz** | `Crackers` | B | `biscuits/arnotts-jatz/layers/` |
| 10 | **Arnott’s Wagon Wheels** | `Zagorky` / `Crackers` | B | `biscuits/arnotts-wagon-wheels/layers/` |
| 11 | **Arnott’s Tiny Teddy Choc** | `Crackers` | B | `biscuits/arnotts-tiny-teddy/layers/` |
| 12 | **Arnott’s SAO** | `Crackers` | B | `biscuits/arnotts-sao/layers/` |
| 13 | **Arnott’s Kingston** | `Crackers` | B | `biscuits/arnotts-kingston/layers/` |
| 14 | **Arnott’s Delta Cream** | `Crackers` | B | `biscuits/arnotts-delta-cream/layers/` |
| 15 | **Arnott’s Tim Tam Double Coat** | `ZagorkyChocolate` | B | `biscuits/arnotts-tim-tam-double-coat/layers/` |
| 16 | **Cadbury Twirl** | `Zagorky` | B | `chocolate/cadbury-twirl/layers/` |
| 17 | **Cadbury Boost** | `ZagorkyPeanuts` | B | `chocolate/cadbury-boost/layers/` |
| 18 | **Cadbury Dairy Milk Hazelnut** | `ZagorkyPeanuts` | B | `chocolate/cadbury-dairy-milk-hazelnut/layers/` |
| 19 | **Bundaberg Lemon Lime & Bitters** mini can | `SodaCan_*` | **Can** (Coles 4395578) | `soda/bundaberg-lemon-lime-bitters/layers/` |
| 20 | **Bundaberg Passionfruit** mini can | `SodaCan_*` | **Can** (OFF) | `soda/bundaberg-passionfruit/layers/` |
| 21 | **XXXX Bitter** can (gap vs XXXX Gold) | `SodaCan_Cola` | **Can** (Dan Murphy 65604) | `beer/xxxx-bitter/layers/` |
| 22 | **Pure Blonde** Ultra Low Carb can | `SodaCan_Cola` | **Can** (Dan Murphy 921675) | `beer/pure-blonde/layers/` |
| 23 | **Coopers Pale Ale** can | `SodaCan_Cola` | **Can** (OFF; confirmed) | `beer/coopers-pale-ale/layers/` |
| 24 | **Allen’s Snakes Alive** | `Crackers` (lolly UV) | B | `lollies/allens-snakes-alive/layers/` |
| 25 | **Aeroplane Jelly Raspberry** | `PowderedMilk` / `UnknownFoodCan` | B | `lollies/aeroplane-jelly-raspberry/layers/` |
| 26 | **Darrell Lea Soft Eating Liquorice** | `Crackers` | B | `lollies/darrell-lea-soft-eating/layers/` |
| 27 | **Nestlé Milo drink powder** (tin ≠ cereal) | `PowderedMilk` | B | `staples/milo-drink-powder/layers/` |
| 28 | **Bega Peanut Butter Crunchy** | `Marmalade` / PB can | B | `spreads/bega-peanut-butter-crunchy/layers/` |

### Held — bottle-only (no can SKU; active layers removed)

| Product | Path | Why held |
|---|---|---|
| **Bundaberg Guava** | `soda/bundaberg-guava/` + `HOLD-BOTTLE-ONLY.txt` | Bottle-only on shelves; not in mini-can range |
| **Bundaberg Burgundee Creaming Soda** | `soda/bundaberg-creaming-soda/` + `HOLD-BOTTLE-ONLY.txt` | Bottle-only; no can master without inventing art |

Bottle backups: each product `refs/backup/*-before-cans-only-*`

Full absolute root for every path above:

`/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/`

---

## Still wanted (no clean master this pass)

| Product | Notes |
|---|---|
| **Samboy** Salt & Vinegar / BBQ | Classic AU chip; OFF search thin |
| **XXXX Summer Bright** / Summer Bright Lager | Extra XXXX SKU |
| **Tooheys Old** | Gap vs Extra Dry / New |
| **Bundaberg Sarsaparilla** / **Pink Grapefruit** mini cans | Pink GF has mini cans — good can-flavour fill when a clean pack shot lands |
| **Bundaberg Guava / Creaming Soda** cans | Held until real can SKUs + pack shot exists |
| **Cadbury Freddo** (AU wrap) | UK Freddo packs dominated OFF |
| **Natural Chip Co** / **Kettle** AU | Optional premium aisle |
| **Rosella** / **Fountain** tomato sauce | Mesh stretch (`UnknownFoodCan`) |
| **SPC** fruit / baked beans | Tin aisle |

---

## Recommended next wire order (when Harri says go)

1. **Chips:** Smith’s Original + Red Rock Deli trio (strongest flat masters).  
2. **Arnott’s:** Monte Carlo + Jatz (biscuit/cracker UV).  
3. **Can drinks:** Bundaberg LLB + Passionfruit mini cans, XXXX Bitter can, Pure Blonde can, Coopers can.  
4. Cadbury Twirl / Boost after a cleaner flat wrap if Harri has a photo.

**Config/PR:** Wave 1 (7 Grade A skins) merged in PR #80 (`c184d4f`). Wave 2 ref upgrades & UV sheets in prep in the cloud ahead of `ImageToPAA` on `DESKTOP-9A5BBKB`.

---

## Gallery

See embeds below (same paths as layers).

### Chips — Smith’s Original

![Smith's Original](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chips/smiths-original/layers/smiths-original-layer.png)

`/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chips/smiths-original/layers/smiths-original-layer.png`

### Chips — Smith’s Salt & Vinegar

![Smith's Salt & Vinegar](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chips/smiths-salt-vinegar/layers/smiths-salt-vinegar-layer.png)

### Chips — Smith’s Barbecue

![Smith's Barbecue](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chips/smiths-barbecue/layers/smiths-barbecue-layer.png)

### Chips — Red Rock Deli Sea Salt

![Red Rock Deli Sea Salt](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chips/red-rock-deli-sea-salt/layers/red-rock-deli-sea-salt-layer.png)

### Chips — Red Rock Deli Honey Soy Chicken

![Red Rock Deli Honey Soy](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chips/red-rock-deli-honey-soy/layers/red-rock-deli-honey-soy-layer.png)

### Chips — Red Rock Deli Sweet Chilli & Sour Cream

![Red Rock Deli Sweet Chilli](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chips/red-rock-deli-sweet-chilli/layers/red-rock-deli-sweet-chilli-layer.png)

### Biscuits — Arnott’s Monte Carlo

![Arnott's Monte Carlo](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/biscuits/arnotts-monte-carlo/layers/arnotts-monte-carlo-layer.png)

### Biscuits — Arnott’s Mint Slice

![Arnott's Mint Slice](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/biscuits/arnotts-mint-slice/layers/arnotts-mint-slice-layer.png)

### Biscuits — Arnott’s Jatz

![Arnott's Jatz](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/biscuits/arnotts-jatz/layers/arnotts-jatz-layer.png)

### Biscuits — Arnott’s Wagon Wheels

![Arnott's Wagon Wheels](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/biscuits/arnotts-wagon-wheels/layers/arnotts-wagon-wheels-layer.png)

### Biscuits — Arnott’s Tiny Teddy

![Arnott's Tiny Teddy](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/biscuits/arnotts-tiny-teddy/layers/arnotts-tiny-teddy-layer.png)

### Biscuits — Arnott’s SAO

![Arnott's SAO](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/biscuits/arnotts-sao/layers/arnotts-sao-layer.png)

### Biscuits — Arnott’s Kingston

![Arnott's Kingston](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/biscuits/arnotts-kingston/layers/arnotts-kingston-layer.png)

### Biscuits — Arnott’s Delta Cream

![Arnott's Delta Cream](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/biscuits/arnotts-delta-cream/layers/arnotts-delta-cream-layer.png)

### Biscuits — Arnott’s Tim Tam Double Coat

![Tim Tam Double Coat](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/biscuits/arnotts-tim-tam-double-coat/layers/arnotts-tim-tam-double-coat-layer.png)

### Chocolate — Cadbury Twirl

![Cadbury Twirl](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chocolate/cadbury-twirl/layers/cadbury-twirl-layer.png)

### Chocolate — Cadbury Boost

![Cadbury Boost](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chocolate/cadbury-boost/layers/cadbury-boost-layer.png)

### Chocolate — Cadbury Dairy Milk Hazelnut

![Cadbury Dairy Milk Hazelnut](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/chocolate/cadbury-dairy-milk-hazelnut/layers/cadbury-dairy-milk-hazelnut-layer.png)

### Flatten before/after (sample)

![XXXX Bitter flatten](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/_qa/key96-can-flatten-ba/xxxx-bitter-ba.png)

![Pure Blonde flatten](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/_qa/key96-can-flatten-ba/pure-blonde-ba.png)

![Bundaberg LLB flatten](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/_qa/key96-can-flatten-ba/bundaberg-lemon-lime-bitters-ba.png)

### Soda — Bundaberg Lemon Lime & Bitters (mini **can**, flat UV)

![Bundaberg LLB can](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/soda/bundaberg-lemon-lime-bitters/layers/bundaberg-lemon-lime-bitters-layer.png)

`/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/soda/bundaberg-lemon-lime-bitters/layers/bundaberg-lemon-lime-bitters-layer.png`

### Soda — Bundaberg Passionfruit (mini **can**, flat UV)

![Bundaberg Passionfruit can](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/soda/bundaberg-passionfruit/layers/bundaberg-passionfruit-layer.png)

### Soda — Bundaberg Guava / Creaming Soda

**Held (bottle-only).** Active layers removed. Backups: `soda/bundaberg-guava/refs/backup/`, `soda/bundaberg-creaming-soda/refs/backup/`. See `HOLD-BOTTLE-ONLY.txt` in each folder.

### Beer — XXXX Bitter (**can**, flat UV)

![XXXX Bitter can](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/beer/xxxx-bitter/layers/xxxx-bitter-layer.png)

### Beer — Pure Blonde Ultra Low Carb (**can**, flat UV)

![Pure Blonde can](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/beer/pure-blonde/layers/pure-blonde-layer.png)

### Beer — Coopers Pale Ale (**can**, flat UV)

![Coopers Pale Ale can](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/beer/coopers-pale-ale/layers/coopers-pale-ale-layer.png)

### Lollies — Allen’s Snakes Alive

![Allen's Snakes Alive](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/lollies/allens-snakes-alive/layers/allens-snakes-alive-layer.png)

### Lollies — Aeroplane Jelly Raspberry

![Aeroplane Jelly](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/lollies/aeroplane-jelly-raspberry/layers/aeroplane-jelly-raspberry-layer.png)

### Lollies — Darrell Lea Soft Eating Liquorice

![Darrell Lea](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/lollies/darrell-lea-soft-eating/layers/darrell-lea-soft-eating-layer.png)

### Staples — Milo drink powder

![Milo drink powder](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/staples/milo-drink-powder/layers/milo-drink-powder-layer.png)

### Spreads — Bega Peanut Butter Crunchy

![Bega Peanut Butter](/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/aussie-layers/spreads/bega-peanut-butter-crunchy/layers/bega-peanut-butter-crunchy-layer.png)
