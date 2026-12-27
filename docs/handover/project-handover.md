# Project handover

Updated 2026-12-27 (Sunday, Australia/Brisbane AEST).

## KeybrosKiwiKai (`KeybroAU/aotearoa-WIP` `main`)

- **PR #80 merged (`c184d4f`)** — 7 Grade A Aussie food & drink skins added to `KeybrosKiwiKai`:
  - `Keybro_SodaCan_XXXXBitter`
  - `Keybro_SodaCan_PureBlonde`
  - `Keybro_Chips_SmithsOriginal`
  - `Keybro_Chips_RedRockDeliHoneySoy`
  - `Keybro_Chips_RedRockDeliSweetChilli`
  - `Keybro_Chips_RedRockDeliSeaSalt`
  - `Keybro_Zagorky_MonteCarlo`
- **PR #81 merged (`f3711ba` / `3135cef`)** — Wave 1 NZ & AU meat pies and sausage rolls with cook-and-unwrap loop:
  - **25 classes:** 15 wrapped meat pies, 8 wrapped sausage rolls, and 2 unwrapped pastry items (`Keybro_MeatPie_Unwrapped`, `Keybro_SausageRoll_Unwrapped`).
  - **Assets:** 4 custom ODOL v56-verified MLOD `.p3d` models (`meat_pie.p3d`, `sausage_roll.p3d`, `meat_pie_unwrapped.p3d`, `sausage_roll_unwrapped.p3d`), 45 `.paa` textures, 18 `.rvmat` materials, and `data/model.cfg`.
  - **Scripts (`4_World`):** `Keybro_PiesAndRolls.c`, `ActionKeybroUnwrapFood.c`, and `ActionConstructor.c` — items spawn raw, cook in a pot, pan, fireplace, smoker, or on a stick to baked or burned, and a continuous `"Unwrap"` action swaps the in-hand item to the edible unwrapped pastry while preserving food stage, temperature, and health.
  - **Config & CE:** updated `KeybrosKiwiKai/config.cpp`, `KeybrosKiwiKai/ce/types.xml` (109 total entries), and `KeybrosKiwiKai/include.txt`.
- **Staged refs:** 49 additional verified NZ/AU single-wrap pie & sausage roll reference shots plus contact sheets are staged in `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/food-drink/pies-sausage-rolls/refs/` and cataloged in `pies-sausage-rolls-shortlist.md`.
- **Next step once `DESKTOP-9A5BBKB` is back online:**
  - Pack and sign `@KeybrosKiwiKai` PBO for live DayZ testing.
  - Run `ImageToPAA` on Wave 2 Aussie food skins.

## MerkGodTunicTest (`KeybroAU/KeybrosCustomClothing` `main`)

- **Steam Workshop [`3861587819`](https://steamcommunity.com/sharedfiles/filedetails/?id=3861587819) live at `v11`** (`ManifestID 4832958850036931572`).
- **9 spawnable classes:** `MerkGod_JesusOnePieceRobe`, `MerkGod_JesusOnePieceRobeBlood`, `MerkGod_PlateCarrierVest_Blood`, `MerkGod_PlateCarrierPouches_Blood`, `MerkGod_SombreroWide`, `MerkGod_SombreroWide_Mexican`, `MerkGod_Kilt`, `MerkGod_Boots`, `MerkGod_Sandals`.
- **`v11` fixes & packaging:** `jesus_boots_g.p3d` inventory preview (`invview`) direction fixed; plain non-AI Workshop BBCode description live; refreshed 10-image Workshop gallery (cover + 9 previews); server-owner share folder `MerkGod_Clothing` + `.zip` staged on Desktop.
- Detailed build history and hashes: `jesus-tunic-handover.md`.

## Active / paused work

- **Kiwi clothing packs & Warriors outfit** (NZ hunting & fishing outdoor clothing pack + NZ Warriors rugby jersey, shorts, boots, and socks): paused on `DESKTOP-9A5BBKB` (`Temp\kiwiclothing-packs`) waiting for `agent worker start` to reconnect.
- **Aussie Wave 2 food skins prep:** running in the cloud (upgrading 5 weak refs and preparing UV sheets ahead of `ImageToPAA` on `DESKTOP-9A5BBKB`).

## Standing preferences

- **Git identity:** push and commit strictly as `KeybroAU <harrievansdrift@gmail.com>` (never Grok Build or Cursor).
- **Copy & naming:** plain, short, casual human-style text for Workshop descriptions, share folders, and READMEs — no marketing fluff or numbered AI prefixes.
- **Food & drink packaging:** real packaging only (flat crop and clarity clean, no AI regeneration; cans only for drinks).

## Related briefs

- `jesus-tunic-handover.md` — `MerkGodTunicTest` full build & Workshop history
- `pies-sausage-rolls-shortlist.md` — NZ/AU meat pie & sausage roll ref catalog (49 refs)
- `aussie-food-brands-shortlist.md` — Aussie food skins shortlist (Wave 1 shipped, Wave 2 in prep)
- `workshop-onepiece-robe-description.md` — live `MerkGodTunicTest` v11 BBCode description
- `merkgodtunictest-types.xml` — standalone 9-item `types.xml`
