# Steam Workshop Description — MerkGodTunicTest (9-Item Custom Clothing Pack, `v10`)

- **Mod:** `MerkGodTunicTest`
- **Steam Workshop ID:** `3861587819` (https://steamcommunity.com/sharedfiles/filedetails/?id=3861587819)
- **Live Build (`v10`):** Commit `c80a89c09e1b6ebbb905b28ed09a00c05045f8a8` · Manifest ID `7818922660113386862` · PBO `52,912,353` B (SHA-256 `ABE15F22F26D55B31F149DA1399607EDB548965F28BF8A77D4F9EACADF99834D`) · Key `Keybro.bikey`
- **Showcase Images:** `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/one-piece-robe/workshop/`
  - `workshop_cover.jpg` / `workshop_cover.png` — Full pack hero banner
  - `workshop_clean_showcase.jpg` / `workshop_clean_showcase.png` — Clean One-Piece Jesus Robe
  - `workshop_blood_showcase.jpg` / `workshop_blood_showcase.png` — Blood-Stained One-Piece Jesus Robe
  - `workshop_platecarrier_showcase.jpg` / `workshop_platecarrier_showcase.png` — Blood-Stained Sacred Heart Plate Carrier & Pouches
  - `workshop_sombrero_showcase.jpg` / `workshop_sombrero_showcase.png` — Wide-Brim Sombrero Showcase

---

## Short Plain-Text Summary (`v10` Workshop Changelog)

v10: Added two new custom footwear items (bringing the pack to 9 items): `MerkGod_Boots` (tall distressed brown leather boots with custom PBR maps, damage states, and Male/Female/Ground models) and `MerkGod_Sandals` (weathered leather Jesus sandals with bare-foot `personality` skin support, custom PBR maps, and Male/Female/Ground models). Updated `ce/types.xml` for all 9 classes; all 7 existing items remain untouched.

---

## Live Steam Workshop Description (BBCode, 7,915 chars)

```bbcode
[h1]MerkGod Custom Clothing Pack[/h1]
Custom DayZ clothing, footwear, and tactical gear pack featuring the [b]Clean[/b] and [b]Blood-Stained One-Piece Jesus Robes[/b], the [b]Highland Tartan Kilt[/b], [b]Distressed Leather Boots[/b], [b]Weathered Leather Jesus Sandals[/b], the [b]Blood-Stained Sacred Heart Plate Carrier & Pouches[/b], and the [b]Black Charro[/b] & [b]Golden Straw Mexican Sombreros[/b].

[h1]What's Included (9 Active Items)[/h1]
[list]
[*][b]Clean & Blood-Stained One-Piece Jesus Robes[/b] — woven cream linen tunics with the [b]Sacred Heart[/b] chest emblem, draped crimson wool cape, custom cloth materials, and an open lower front cut to show a worn kilt. Dedicated Male, Female, and ground models across 5 LODs.
[*][b]Highland Tartan Kilt[/b] — pleated Highland wool tartan kilt with leather belt and full-dress sporran, custom PBR maps ([code]_co[/code], [code]_nohq[/code], [code]_smdi[/code], [code]_as[/code]), and dedicated Male, Female (1st- & 3rd-person), and ground models.
[*][b]Distressed Leather Boots[/b] — tall distressed brown leather boots with worn laces, thick soles, full PBR leather materials + damage states, vanilla boot protection & knife slot, and dedicated Male, Female, and ground models.
[*][b]Weathered Leather Jesus Sandals[/b] — hand-stitched weathered leather sandals with bare-foot [code]personality[/code] skin preservation, custom PBR maps + damage states, and dedicated Male, Female, and ground models.
[*][b]Blood-Stained Sacred Heart Plate Carrier & Pouches[/b] — blood-spattered white ballistic fabric reskin of the vanilla Plate Carrier and Pouches on a shared 2048x2048 atlas with front & mirrored rear Sacred Heart emblems.
[*][b]Black Charro & Golden Straw Mexican Sombreros[/b] — wide-brim sombreros (worn & ground models) with fixed upper-brim UV layout in [b]Black Charro[/b] and [b]Golden Straw Mexican[/b] variants.
[*][b]Server-Ready Extras[/b] — vanilla-only dependencies, ready-to-merge [code]ce/types.xml[/code] covering all 9 items, and [code]Keybro.bikey[/code].
[/list]

[h1]Classnames (9 Active Items)[/h1]
[list]
[*][b]Clean One-Piece Jesus Robe:[/b] [code]MerkGod_JesusOnePieceRobe[/code]
[*][b]Blood-Stained One-Piece Jesus Robe:[/b] [code]MerkGod_JesusOnePieceRobeBlood[/code]
[*][b]Highland Tartan Kilt:[/b] [code]MerkGod_Kilt[/code]
[*][b]Distressed Leather Boots:[/b] [code]MerkGod_Boots[/code]
[*][b]Weathered Leather Sandals:[/b] [code]MerkGod_Sandals[/code]
[*][b]Blood-Stained Sacred Heart Plate Carrier:[/b] [code]MerkGod_PlateCarrierVest_Blood[/code]
[*][b]Blood-Stained Plate Carrier Pouches:[/b] [code]MerkGod_PlateCarrierPouches_Blood[/code]
[*][b]Charro Sombrero (Black):[/b] [code]MerkGod_SombreroWide[/code]
[*][b]Mexican Sombrero (Straw):[/b] [code]MerkGod_SombreroWide_Mexican[/code]
[/list]

[h1]Installation & Server Admin Notes[/h1]
[list]
[*]Subscribe to [b]MerkGodTunicTest[/b] and enable [code]@MerkGodTunicTest[/code] in your DayZ Launcher.
[*]Servers: add [code]-mod=@MerkGodTunicTest[/code], copy [code]keys/Keybro.bikey[/code] into your server's [code]keys/[/code] folder, and copy [code]ce/types.xml[/code] into your mission (register in [code]cfgeconomycore.xml[/code] or merge below).
[/list]

[h1]types.xml Snippet[/h1]
[code]
<?xml version="1.0" encoding="UTF-8" standalone="yes" ?>
<!--
  Central Economy loot for MerkGodTunicTest (9 active items).
  Not packed into the PBO. Copy ce/ into the mission and register it in cfgeconomycore.xml.
-->
<types>
  <type name="MerkGod_JesusOnePieceRobe">
    <nominal>3</nominal>
    <lifetime>14400</lifetime>
    <restock>0</restock>
    <min>1</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0" />
    <category name="clothes" />
    <usage name="Town" />
    <usage name="Village" />
    <value name="Tier2" />
  </type>
  <type name="MerkGod_JesusOnePieceRobeBlood">
    <nominal>2</nominal>
    <lifetime>14400</lifetime>
    <restock>0</restock>
    <min>1</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0" />
    <category name="clothes" />
    <usage name="Town" />
    <usage name="Village" />
    <value name="Tier2" />
  </type>
  <type name="MerkGod_PlateCarrierVest_Blood">
    <nominal>2</nominal>
    <lifetime>14400</lifetime>
    <restock>1800</restock>
    <min>1</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0" />
    <category name="clothes" />
    <usage name="Military" />
    <value name="Tier3" />
    <value name="Tier4" />
  </type>
  <type name="MerkGod_PlateCarrierPouches_Blood">
    <nominal>3</nominal>
    <lifetime>14400</lifetime>
    <restock>1800</restock>
    <min>1</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0" />
    <category name="clothes" />
    <usage name="Military" />
    <value name="Tier3" />
    <value name="Tier4" />
  </type>
  <type name="MerkGod_SombreroWide">
    <nominal>4</nominal>
    <lifetime>14400</lifetime>
    <restock>0</restock>
    <min>2</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0" />
    <category name="clothes" />
    <usage name="Town" />
    <usage name="Village" />
    <usage name="Farm" />
    <value name="Tier2" />
    <value name="Tier3" />
  </type>
  <type name="MerkGod_SombreroWide_Mexican">
    <nominal>4</nominal>
    <lifetime>14400</lifetime>
    <restock>0</restock>
    <min>2</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0" />
    <category name="clothes" />
    <usage name="Town" />
    <usage name="Village" />
    <usage name="Farm" />
    <value name="Tier2" />
    <value name="Tier3" />
  </type>
  <type name="MerkGod_Kilt">
    <nominal>5</nominal>
    <lifetime>14400</lifetime>
    <restock>0</restock>
    <min>2</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0" />
    <category name="clothes" />
    <usage name="Town" />
    <usage name="Village" />
    <value name="Tier2" />
    <value name="Tier3" />
  </type>
  <type name="MerkGod_Boots">
    <nominal>4</nominal>
    <lifetime>14400</lifetime>
    <restock>0</restock>
    <min>2</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0" />
    <category name="clothes" />
    <usage name="Town" />
    <usage name="Village" />
    <usage name="Farm" />
    <usage name="Hunting" />
    <value name="Tier2" />
    <value name="Tier3" />
  </type>
  <type name="MerkGod_Sandals">
    <nominal>5</nominal>
    <lifetime>14400</lifetime>
    <restock>0</restock>
    <min>2</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0" />
    <category name="clothes" />
    <usage name="Town" />
    <usage name="Village" />
    <value name="Tier1" />
    <value name="Tier2" />
  </type>
</types>
[/code]

[h1]Permissions[/h1]
This mod may not be repacked, re-uploaded, or redistributed without permission.
```
