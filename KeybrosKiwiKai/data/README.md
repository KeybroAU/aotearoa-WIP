# KeybrosKiwiKai packed textures

Put Harri’s `.paa` files in this folder before AddonBuilder pack. Source `.png` files stay out of the PBO (`include.txt` only packs `*.paa`).

## KEY-91 ImageToPAA sources (`data/png/`)

Flattened packaging PNGs named to match `config.cpp` texture stems (no `.paa` yet). Convert with ImageToPAA into sibling `data/<stem>.paa`, then Desktop / AddonBuilder pack.

Gallery / Library layers: `media/food-drink/.../layers/` and per-brand `paa-ready/`.

Ready Salted, Munchos, and Anchor milk keep a **double underscore** in the filename (`chips__bluebird_salted_co.paa`, `chips_munchos__tomato_co.paa`, `powdered_milk__anchor_co.paa`).

Required for the reported white/silver items:

| File | Class |
|---|---|
| `chips__bluebird_salted_co.paa` | `Keybro_Chips_BluebirdReadySalted` |
| `powdered_milk__anchor_co.paa` | `Keybro_PowderedMilk_Anchor` |
| `SodaCan_Smirrnof.paa` | `Keybro_SodaCan_Smirnof` |

## Snack wave (KEY-60) — expected PAAs

Grain Waves / Rashuns / Burger Rings: **one class each** via salted Crackers remounts (below). Legacy `Keybro_Chips_*` twins for those three are retired (no double-ups).

| File | Class |
|---|---|
| `salted_BBQShapes.paa` | `Keybro_Crackers_Shapes` — Desktop stem (was `crackers_shapes_co`); PNG source `data/png/crackers_shapes_co.png` |
| `crackers_cookie_time_co.paa` | `Keybro_Crackers_CookieTime` — ImageToPAA from `data/png/crackers_cookie_time_co.png` if missing |
| `canned_Fruitsalad.paa` | `Keybro_Can_PamsFruitSalad` (+ `_Opened`) |

## Salted crackers + lollies (Harri asset list)

All inherit vanilla `Crackers` (same UV as `salted_crackers_thins_co` / salted packs). Not CandyBox.

| File | Class |
|---|---|
| `salted_BurgerRings.paa` | `Keybro_Crackers_BurgerRings` (sole Burger Rings class) |
| `salted_GrainWaves.paa` | `Keybro_Crackers_GrainWaves` (sole Grain Waves class) |
| `salted_Rashuns.paa` | `Keybro_Crackers_Rashuns` (sole Rashuns class) |
| `salted_Cheezels.paa` | `Keybro_Chips_Cheezels` |
| `salted_Twisties_co.paa` | `Keybro_Chips_TwistiesCheese` |
| `salted_DoritosCheeseSupreme.paa` | `Keybro_Chips_DoritosCheeseSupreme` |
| `salted_BBQShapes.paa` | `Keybro_Crackers_Shapes` (Shapes BBQ; Desktop name) |
| `salted_ChickenCrimpy.paa` | `Keybro_Crackers_ChickenCrimpy` |
| `salted_CheeseBacon.paa` | `Keybro_Crackers_CheeseBacon` (rename local `salted_Cheese&Bacon.paa` — no `&`) |
| `salted_pizza.paa` | `Keybro_Crackers_Pizza` |
| `salted_ToffeePops.paa` | `Keybro_Crackers_ToffeePops` |
| `Jetplanes.paa` | `Keybro_Crackers_Jetplanes` |
| `Minties.paa` | `Keybro_Crackers_Minties` |
| `WineGums.paa` | `Keybro_Crackers_WineGums` |
| `FruitBurst.paa` | `Keybro_Crackers_FruitBurst` |
| `LollyScramble.paa` | `Keybro_Crackers_LollyScramble` |
| `PineappleLumps.paa` | `Keybro_Crackers_PineappleLumps` |
| `HokeyPokey.paa` | `Keybro_Crackers_HokeyPokey` |
| `MilkBottles.paa` | `Keybro_Crackers_MilkBottles` |
| `Milkshakes.paa` | `Keybro_Crackers_Milkshakes` |
| `TangyFruits.paa` | `Keybro_Crackers_TangyFruits` — **often missing from Harri’s 71-PAA dump**; convert Library `media/…/lollies/tangy-fruits/tangy-fruits-print.png` |

Shapes BBQ ships as `salted_BBQShapes.paa` (same UV family as other salted packs). `crackers_cookie_time_co.paa` is still separate from salted flavour packs — Cookie Time needs that stem or it loads white.

## Cereal / extras from asset list

| File | Class |
|---|---|
| `cerealbox_HoneyPuff.paa` | `Keybro_Cereal_HoneyPuffs` |
| `cerealbox_Milo.paa` | `Keybro_Cereal_Milo` |
| `cerealbox_NUTRIGRAIN.paa` | `Keybro_Cereal_NutriGrain` |
| `RiceCrispies.paa` | `Keybro_Cereal_RiceCrispies` |
| `zagorky_CherryRipe.paa` | `Keybro_Zagorky_CherryRipe` |
| `zagorky_Spaceman.paa` | `Keybro_Zagorky_Spaceman` (Library: `media/…/lollies/spaceman/`) |
| `FoodCan_250g_TUX_CO.paa` | `Keybro_Can_Tux` (+ `_Opened`) |

PNG sources: `media/food-drink/food/{chips,chocolate,tinned,lollies,cereal}/…`

## Smirnof spelling

Harri’s upload is `SodaCan_Smirrnof.paa` (**triple** `r`). `config.cpp` points at that exact name.

`SodaCan_Smirnof.paa` (**double** `r`) is kept as an identical alias for older packs / docs. The live texture path is the triple-`r` file.

Class / CE type stay `Keybro_SodaCan_Smirnof` (two `r`s, one `f`) — do not rename the class.

Config paths are `KeybrosKiwiKai\data\<file>`. See `../README.md` for the AddonBuilder command.

## KEY-89 shortlist (P0 + P1) — expected PAAs

Repo historically ships few `.paa` files; Harri drops converted PAAs into Desktop `data\` then copy here before pack.
New PAA filenames avoid `&` (Cheese&Bacon-style lesson).

| File | Class | Priority | Media / notes |
|---|---|---|---|
| `marmalade_vegemite_co.paa` | `Keybro_Marmalade_Vegemite` | P0 / ready | Library: media/food-drink/food/spreads/vegemite/ → convert to data/marmalade_vegemite_co.paa |
| `marmalade_marmite_nz_co.paa` | `Keybro_Marmalade_MarmiteNZ` | P0 / ready | Library: media/food-drink/food/spreads/marmite-nz/ → convert to data/marmalade_marmite_nz_co.paa |
| `SodaCan_BundabergGingerBeer.paa` | `Keybro_SodaCan_BundabergGingerBeer` | P0 / ready | Library: media/food-drink/drinks/soda/bundaberg-ginger-beer/ → convert to data/SodaCan_BundabergGingerBeer.paa |
| `SodaCan_VB.paa` | `Keybro_SodaCan_VB` | P0 / ready | Library: media/food-drink/drinks/beer/victoria-bitter/ → convert to data/SodaCan_VB.paa |
| `SodaCan_JamesonDryLime.paa` | `Keybro_SodaCan_JamesonDryLime` | P0 / ready | Library: media/food-drink/drinks/rtd/jameson-dry-lime/ → convert to data/SodaCan_JamesonDryLime.paa |
| `SodaCan_VGuarana.paa` | `Keybro_SodaCan_VGuarana` | P0 / ready | Library: media/food-drink/drinks/energy/v-energy-guarana/ → convert to data/SodaCan_VGuarana.paa |
| `SodaCan_CoronaExtra.paa` | `Keybro_SodaCan_CoronaExtra` | P0 / improved | Improved from Wikimedia bottle; Library layers → data/SodaCan_CoronaExtra.paa |
| `SodaCan_TooheysNew.paa` | `Keybro_SodaCan_TooheysNew` | P0 / ready | Library: media/food-drink/drinks/beer/tooheys-new/ → convert to data/SodaCan_TooheysNew.paa |
| `honey_chelsea_golden_syrup_co.paa` | `Keybro_Honey_ChelseaGoldenSyrup` | P1 / ready | Library: media/food-drink/food/spreads/chelsea-golden-syrup/ → data/honey_chelsea_golden_syrup_co.paa |
| `marmalade_promite_co.paa` | `Keybro_Marmalade_Promite` | P1 / ready | Library: media/food-drink/food/spreads/promite/ → data/marmalade_promite_co.paa |
| `marmalade_bonox_co.paa` | `Keybro_Marmalade_Bonox` | P1 / ready | Library: media/food-drink/food/spreads/bonox/ → data/marmalade_bonox_co.paa |
| `salted_Cheezels.paa` | `Keybro_Chips_Cheezels` (`Crackers` parent) | P1 / ready | Harri dump basename; Crackers UV remount |
| `salted_Twisties_co.paa` | `Keybro_Chips_TwistiesCheese` (`Crackers` parent) | P1 / ready | Harri dump basename; Crackers UV remount |
| `chips_thins_light_tangy_co.paa` | `Keybro_Chips_ThinsLightTangy` | P1 / stub | Agreed PAA name when photo arrives: data/chips_thins_light_tangy_co.paa |
| `salted_DoritosCheeseSupreme.paa` | `Keybro_Chips_DoritosCheeseSupreme` (`Crackers` parent) | P1 / ready | Harri dump basename; Crackers UV remount |
| `chips_ccs_dutch_cheese_co.paa` | `Keybro_Chips_CCsDutchCheese` | P1 / stub | Agreed PAA name when photo arrives: data/chips_ccs_dutch_cheese_co.paa |
| `salted_Gingernuts.paa` | `Keybro_Crackers_Gingernuts` | P1 / ready | Library: media/food-drink/food/biscuits/griffins-gingernuts/ → data/salted_Gingernuts.paa |
| `salted_SuperWine.paa` | `Keybro_Crackers_SuperWine` | P1 / stub | Agreed PAA name when photo arrives: data/salted_SuperWine.paa |
| `salted_ScotchFinger.paa` | `Keybro_Crackers_ScotchFinger` | P1 / ready | Library: media/food-drink/food/biscuits/arnotts-scotch-finger/ → data/salted_ScotchFinger.paa |
| `salted_IcedVoVo.paa` | `Keybro_Crackers_IcedVoVo` | P1 / ready | Library: media/food-drink/food/biscuits/arnotts-iced-vovo/ → data/salted_IcedVoVo.paa |
| `salted_CabinBread.paa` | `Keybro_Crackers_CabinBread` | P1 / stub | Agreed PAA name when photo arrives: data/salted_CabinBread.paa |
| `salted_VitaWeat.paa` | `Keybro_Crackers_VitaWeat` | P1 / stub | Agreed PAA name when photo arrives: data/salted_VitaWeat.paa |
| `zagorky_Crunchie.paa` | `Keybro_Zagorky_Crunchie` | P1 / ready | Library: media/food-drink/food/chocolate/cadbury-crunchie/ → data/zagorky_Crunchie.paa |
| `zagorky_Flake.paa` | `Keybro_Zagorky_Flake` | P1 / stub | Have reference photo; need clean flat pack/wrapper face for Cadbury Flake |
| `zagorky_Picnic.paa` | `Keybro_Zagorky_Picnic` | P1 / ready | Library: media/food-drink/food/chocolate/cadbury-picnic/ → data/zagorky_Picnic.paa |
| `zagorky_VioletCrumble.paa` | `Keybro_Zagorky_VioletCrumble` | P1 / stub | Have reference photo; need clean flat pack/wrapper face for Violet Crumble |
| `zagorky_AeroMint.paa` | `Keybro_Zagorky_AeroMint` | P1 / stub | Have reference photo; need clean flat pack/wrapper face for Nestlé Aero Mint |
| `zagorky_CaramelloKoala.paa` | `Keybro_Zagorky_CaramelloKoala` | P1 / ready | Library: media/food-drink/food/chocolate/caramello-koala/ → data/zagorky_CaramelloKoala.paa |
| `zagorky_Hazella.paa` | `Keybro_Zagorky_Hazella` | P1 / stub | Agreed PAA name when photo arrives: data/zagorky_Hazella.paa |
| `cerealbox_CocoPops.paa` | `Keybro_Cereal_CocoPops` | P1 / stub | Agreed PAA name when photo arrives: data/cerealbox_CocoPops.paa |
| `cerealbox_CornFlakes.paa` | `Keybro_Cereal_CornFlakes` | P1 / stub | Agreed PAA name when photo arrives: data/cerealbox_CornFlakes.paa |
| `cerealbox_SkippyCornflakes.paa` | `Keybro_Cereal_SkippyCornflakes` | P1 / stub | Agreed PAA name when photo arrives: data/cerealbox_SkippyCornflakes.paa |
| `cerealbox_SultanaBran.paa` | `Keybro_Cereal_SultanaBran` | P1 / stub | Agreed PAA name when photo arrives: data/cerealbox_SultanaBran.paa |
| `SodaCan_Mother.paa` | `Keybro_SodaCan_Mother` | P1 / stub | Agreed PAA name when photo arrives: data/SodaCan_Mother.paa |
| `SodaCan_Solo.paa` | `Keybro_SodaCan_Solo` | P1 / ready | Library: media/food-drink/drinks/soda/solo/ → data/SodaCan_Solo.paa |
| `SodaCan_Passiona.paa` | `Keybro_SodaCan_Passiona` | P1 / stub | Agreed PAA name when photo arrives: data/SodaCan_Passiona.paa |
| `SodaCan_SchweppesLemonade.paa` | `Keybro_SodaCan_SchweppesLemonade` | P1 / stub | Agreed PAA name when photo arrives: data/SodaCan_SchweppesLemonade.paa |
| `SodaCan_PoweradeMountainBlast.paa` | `Keybro_SodaCan_PoweradeMountainBlast` | P1 / stub | Agreed PAA name when photo arrives: data/SodaCan_PoweradeMountainBlast.paa |
| `SodaCan_LionRed.paa` | `Keybro_SodaCan_LionRed` | P1 / stub | Agreed PAA name when photo arrives: data/SodaCan_LionRed.paa |
| `SodaCan_MonteithsOriginal.paa` | `Keybro_SodaCan_MonteithsOriginal` | P1 / stub | Agreed PAA name when photo arrives: data/SodaCan_MonteithsOriginal.paa |
| `SodaCan_Woodstock.paa` | `Keybro_SodaCan_Woodstock` | P1 / stub | Agreed PAA name when photo arrives: data/SodaCan_Woodstock.paa |
| `SodaCan_UDLVodkaRush.paa` | `Keybro_SodaCan_UDLVodkaRush` | P1 / stub | Agreed PAA name when photo arrives: data/SodaCan_UDLVodkaRush.paa |
| `SodaCan_HahnSuperDry.paa` | `Keybro_SodaCan_HahnSuperDry` | P1 / ready | Library: media/food-drink/drinks/beer/hahn-super-dry/ → data/SodaCan_HahnSuperDry.paa |
| `canned_WattiesCreamedCorn.paa` | `Keybro_Can_WattiesCreamedCorn` | P1 / stub | Agreed PAA name when photo arrives: data/canned_WattiesCreamedCorn.paa |
| `canned_WattiesTomatoes.paa` | `Keybro_Can_WattiesTomatoes` | P1 / stub | Agreed PAA name when photo arrives: data/canned_WattiesTomatoes.paa |
| `canned_WattiesCreamedRice.paa` | `Keybro_Can_WattiesCreamedRice` | P1 / stub | Agreed PAA name when photo arrives: data/canned_WattiesCreamedRice.paa |
| `tuna_johnwest_co.paa` | `Keybro_Can_JohnWestTuna` | P1 / ready | Library: media/food-drink/food/tinned/john-west-tuna/ → data/tuna_johnwest_co.paa |
| `canned_PalmCornedBeef.paa` | `Keybro_Can_PalmCornedBeef` | P1 / stub | Agreed PAA name when photo arrives: data/canned_PalmCornedBeef.paa |
| `canned_Spam.paa` | `Keybro_Can_Spam` | P1 / ready | Library: media/food-drink/food/tinned/spam-classic/ → data/canned_Spam.paa |
| `powdered_milk_carnation_evap_co.paa` | `Keybro_PowderedMilk_Carnation` | P1 / stub | Agreed PAA name when photo arrives: data/powdered_milk_carnation_evap_co.paa |
| `rice_sunrice_co.paa` | `Keybro_Rice_SunRice` | P1 / stub | Agreed PAA name when photo arrives: data/rice_sunrice_co.paa |
| `Jaffas.paa` | `Keybro_Crackers_Jaffas` | P1 / ready | Library: media/food-drink/food/lollies/jaffas/ → data/Jaffas.paa |
| `AllensPartyMix.paa` | `Keybro_Crackers_AllensPartyMix` | P1 / stub | Have reference photo; need clean flat pack/wrapper face for Allen's Party Mix |
| `Chicos.paa` | `Keybro_Crackers_Chicos` | P1 / stub | Agreed PAA name when photo arrives: data/Chicos.paa |
| `SpearmintLeaves.paa` | `Keybro_Crackers_SpearmintLeaves` | P1 / stub | Agreed PAA name when photo arrives: data/SpearmintLeaves.paa |
| `Fantales.paa` | `Keybro_Crackers_Fantales` | P1 / stub | Agreed PAA name when photo arrives: data/Fantales.paa |
| `Clinkers.paa` | `Keybro_Crackers_Clinkers` | P1 / stub | Agreed PAA name when photo arrives: data/Clinkers.paa |
