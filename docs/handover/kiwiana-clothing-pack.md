# Kiwiana clothing texture pack (PNG)

Starter diffuse-style fabric PNGs for DayZ clothing reskins in GIMP. All files are **1024×1024** square RGB PNGs under `media/kiwiana-clothing/`. Photoreal fabric weave look (not flat vector). No official brand logos or trademarks.

## Target garments (Harri)

Primary DayZ clothing types for this pack:

1. **T-shirt** — chest/back prints + sleeve tiles  
2. **Hoodie** — torso panel + sleeve/banding tiles  
3. **Pants** — thigh/leg panels + solid/camo base fills  

## Two style directions

| Direction | Look | Best files |
|-----------|------|------------|
| **A — Black kit / silver fern** | All Blacks–style black jersey vibe; silver fern; **no** All Blacks / Adidas / NZR marks | `fern-black-print`, `jersey-fern-chest`, `jersey-fern-sleeve`, `hoodie-torso-fern`, `kiwi-bird-print`, `koru-band`, `nz-geo-panel` |
| **B — NZ hunting / outdoor** | Earth tones, bush camo, outdoor apparel print (generic Swazi / Hunters Element–adjacent; **no** real brand marks) | `hunting-bush-camo`, `hunting-earth-solid`, `fern-olive-print`, `pants-thigh-camo`, `koru-tile` |
| **Bonus** | NZ tradie hi-vis | `hivis-tradie` |
| **C — KeybroGaming merch** | Black tee base; KeybroGaming wordmark + **keybrogaming.com**; NZ gaming merch vibe (fern/kiwi accents); no third-party logos | `keybrogaming-tee-chest`, `keybrogaming-tee-sleeve`, `keybrogaming-tee-back` |
| **D — Drink / food wrapper tee prints** | Flat **wrapper** panels like L&P (`refs/lp-wrapper-model.jpg`): solid fills, **exactly 1024×1024**, dense/opaque for GIMP Scale (Cubic/NoHalo); brand traits kept; no 3D can photo / condensation | Drinks: L&P, Speights, Steinlager, William Cody’s, Billy Maverick (navy/black), Great Northern, XXXX Gold, Export Gold, East India Pale Ale, Tooheys New, Tooheys Extra Dry (Harri can photo), Monster Zero Ultra, V Original, Bundaberg Ginger Beer (single bottle), Taranaki Draught (single can), Smirnoff Ice Double Black (Harri can photo), Canadian Club Dry (Harri can photo), Carlton Dry (Harri can photo), Corona Extra (Harri bottle/label photo), Jim Beam Bourbon & Cola (Harri can photo), Victoria Bitter (Harri can photo). Food: Tip Top, Whittaker’s, Marmite NZ, Wattie’s, Bluebird, Anchor, Pic’s, Vegemite, Tim Tam, Milo, Weet-Bix, Cherry Ripe → `gimp-layers/*-layer.png` / `*-wrapper.png` |
| **E — Fonterra hi-vis** | Harri’s Fonterra photo → cleaned transparent GIMP layer; neon yellow/orange tradie tee & hoodie + black beanie; no logo redesign | `gimp-layers/fonterra-logo-layer`, `fonterra-hivis-tee-print`, `fonterra-hivis-hoodie-print`, `fonterra-beanie-black-print`, `uv/tshirt_fonterra_hivis_co_draft` |

## File index

| File | For | Tee | Hoodie | Pants | Notes |
|------|-----|-----|--------|-------|-------|
| `fern-black-print.png` | Silver fern on black jersey | chest/back | torso accent | — | Direction A print layer |
| `jersey-fern-chest.png` | Athletic black kit chest fern | **primary chest** | torso | — | Direction A hero chest |
| `jersey-fern-sleeve.png` | Black jersey fern sleeve tile | sleeves | sleeves | — | Direction A sleeve-friendly |
| `hoodie-torso-fern.png` | Black fleece torso fern | — | **primary torso** | — | Direction A hoodie panel |
| `kiwi-bird-print.png` | Kiwi bird chest/back graphic | chest/back | back print | — | Direction A graphic |
| `koru-band.png` | Koru/kowhaiwhai banding strip | sleeve band | hem / sleeve | thigh stripe | Stylized wearable pattern (not sacred carving) |
| `koru-tile.png` | Subtle koru tile on charcoal fleece | sleeves / fill | sleeves / fill | pocket fill | Direction B–friendly tile |
| `nz-geo-panel.png` | Black / white / red geometric panel | chest panel | chest panel | — | Flag-inspired colours, not a literal flag |
| `hunting-bush-camo.png` | Bush camo + fern accents | full body fill | full body fill | full body fill | Direction B base/camo |
| `hunting-earth-solid.png` | Olive-khaki outdoor solid fabric | base dye | base dye | base dye | Direction B solid fill |
| `fern-olive-print.png` | Fern print on olive/bush fabric | chest | torso | — | Direction B print |
| `pants-thigh-camo.png` | Hunting camo thigh panel | — | — | **primary thigh** | Direction B pants panel |
| `hivis-tradie.png` | Hi-vis orange + black workwear | accent panel | accent panel | — | Bonus tradie vibe |
| `keybrogaming-tee-chest.png` | KeybroGaming chest print + URL | **primary chest** | torso accent | — | Direction C hero chest; includes `keybrogaming.com` |
| `keybrogaming-tee-sleeve.png` | KeybroGaming sleeve tile + URL | sleeves | sleeves | — | Direction C sleeve-friendly |
| `keybrogaming-tee-back.png` | KeybroGaming back print + URL | **back** | back print | — | Direction C back; kiwi + generic controller silhouette (no console brands) |
| `gimp-layers/fonterra-logo-layer.png` | Cleaned Fonterra lockup (transparent) | overlay | overlay | — | From `refs/fonterra-logo.jpg`; blue BG keyed; traits kept |
| `fonterra-logo-flat.png` | Same lockup on white 1024² | GIMP flat | — | — | Convenience RGB flat of cleaned layer |
| `fonterra-hivis-tee-print.png` | Hi-vis tee fabric + Fonterra chest | **primary chest** | — | — | Fabric base + composited layer |
| `fonterra-hivis-hoodie-print.png` | Hi-vis hoodie torso + Fonterra | — | **primary torso** | — | Fabric base + composited layer |
| `fonterra-beanie-black-print.png` | Black beanie knit + Fonterra | — | — | — | Beanie panel; white tagline reads on black |
| `uv/tshirt_fonterra_hivis_co_draft.png` | Hi-vis UV bake + chest logo | UV draft | — | — | On `tshirt_vanilla_co_ref` islands |

Absolute paths:

- `/cursor/stores/self/media/kiwiana-clothing/fern-black-print.png`
- `/cursor/stores/self/media/kiwiana-clothing/jersey-fern-chest.png`
- `/cursor/stores/self/media/kiwiana-clothing/jersey-fern-sleeve.png`
- `/cursor/stores/self/media/kiwiana-clothing/hoodie-torso-fern.png`
- `/cursor/stores/self/media/kiwiana-clothing/kiwi-bird-print.png`
- `/cursor/stores/self/media/kiwiana-clothing/koru-band.png`
- `/cursor/stores/self/media/kiwiana-clothing/koru-tile.png`
- `/cursor/stores/self/media/kiwiana-clothing/nz-geo-panel.png`
- `/cursor/stores/self/media/kiwiana-clothing/hunting-bush-camo.png`
- `/cursor/stores/self/media/kiwiana-clothing/hunting-earth-solid.png`
- `/cursor/stores/self/media/kiwiana-clothing/fern-olive-print.png`
- `/cursor/stores/self/media/kiwiana-clothing/pants-thigh-camo.png`
- `/cursor/stores/self/media/kiwiana-clothing/hivis-tradie.png`
- `/cursor/stores/self/media/kiwiana-clothing/keybrogaming-tee-chest.png`
- `/cursor/stores/self/media/kiwiana-clothing/keybrogaming-tee-sleeve.png`
- `/cursor/stores/self/media/kiwiana-clothing/keybrogaming-tee-back.png`
- `/cursor/stores/self/media/kiwiana-clothing/gimp-layers/fonterra-logo-layer.png`
- `/cursor/stores/self/media/kiwiana-clothing/fonterra-logo-flat.png`
- `/cursor/stores/self/media/kiwiana-clothing/fonterra-hivis-tee-print.png`
- `/cursor/stores/self/media/kiwiana-clothing/fonterra-hivis-hoodie-print.png`
- `/cursor/stores/self/media/kiwiana-clothing/fonterra-beanie-black-print.png`
- `/cursor/stores/self/media/kiwiana-clothing/uv/tshirt_fonterra_hivis_co_draft.png`
- `/cursor/stores/self/media/kiwiana-clothing/refs/fonterra-logo.jpg`

(` /cursor/stores/self` → Project store `bc-c4db33bf-33f8-4084-b78f-d5357c9288eb`)

## GIMP workflow (DayZ reskin)

1. Convert the vanilla clothing `_co.paa` (or equivalent diffuse) to PNG with **TexView2** or **ImageToPAA** tools (PNG only in this pack — do not invent `.paa` here).
2. In GIMP, open the UV base PNG as the bottom layer.
3. Open a pack texture as a new layer (or **File → Open as Layers**).
4. Scale / position over the UV islands you need (chest, back, sleeves, thighs). For Direction D wrappers use **Cubic** or **NoHalo** interpolation (layers are dense/opaque). Soft-erase outside the islands.
5. Blend: try **Multiply**, **Overlay**, or **Normal** at reduced opacity so fabric weave from the base still reads.
6. For Direction A kits: black base + fern/kiwi print layers on chest/back; `jersey-fern-sleeve` or `koru-band` on sleeves.
7. For Direction B kits: `hunting-earth-solid` or `hunting-bush-camo` as fill; `fern-olive-print` on hoodie/tee chest; `pants-thigh-camo` on pant thighs.
8. Export merged PNG (keep square power-of-two: **1024** or upscale to **2048** if your UV is that size).
9. Convert PNG → `.paa` with TexView2 / ImageToPAA and place in your mod’s texture path; point `hiddenSelectionsTextures[]` at the new `_co` (or your mod’s naming).

## Suggested starter combos

| Garment | Direction A | Direction B |
|---------|-------------|-------------|
| **T-shirt** | `jersey-fern-chest` + `jersey-fern-sleeve` | `fern-olive-print` + `hunting-earth-solid` |
| **Hoodie** | `hoodie-torso-fern` + `koru-band` | `hunting-bush-camo` + `fern-olive-print` |
| **Pants** | black fill + `koru-band` thigh stripe | `pants-thigh-camo` over `hunting-bush-camo` / `hunting-earth-solid` |
| **T-shirt (KeybroGaming)** | `keybrogaming-tee-chest` + `keybrogaming-tee-sleeve` (+ optional `keybrogaming-tee-back`) | — |

## KeybroGaming tee skin

Black/dark jersey merch layer for DayZ tee UV work in GIMP:

- Chest: `keybrogaming-tee-chest.png` — KEYBROGAMING wordmark, silver fern, exact URL `keybrogaming.com`
- Sleeve: `keybrogaming-tee-sleeve.png` — sleeve tile with brand + URL over subtle fern field
- Back: `keybrogaming-tee-back.png` — larger back print with kiwi accent + URL

Use as print layers over a black tee UV base (Multiply / Overlay / Normal). No third-party brand marks.

## Fonterra hi-vis (Direction E)

Harri’s Fonterra photo (`refs/fonterra-logo.jpg`) cleaned to a **dense 1024×1024** GIMP layer (blue photo background removed, logo on white; traits kept). **No AI logo redesign.**

| Asset | Path |
|-------|------|
| GIMP layer (use this; 1024² opaque) | `gimp-layers/fonterra-logo-layer.png` |
| Flat RGB copy | `fonterra-logo-flat.png` |
| Hi-vis tee print | `fonterra-hivis-tee-print.png` |
| Hi-vis hoodie print | `fonterra-hivis-hoodie-print.png` |
| Black beanie print | `fonterra-beanie-black-print.png` |
| UV draft | `uv/tshirt_fonterra_hivis_co_draft.png` → suggested `_co` `tshirt_fonterra_hivis_co` |

**GIMP:** open fabric UV / print PNG → open `fonterra-logo-layer.png` as layer → scale on chest → export → TexView2 / ImageToPAA.

## Drink wrapper tee prints (Direction D)

**Format (Harri):** every drink GIMP layer is a **flat WRAPPER** panel like L&P (`refs/lp-wrapper-model.jpg`) — solid fills, **exactly 1024×1024**, dense/fully opaque PNG (no sparse alpha). Not a photo of a 3D can: no condensation, no cylinder curve, no metal rim. Brand traits kept; clarity tidy only.

Prefer **`gimp-layers/*-layer.png`**. Matching `*-print.png` files are synced. UV drafts stamp layers on the front torso of `uv/tshirt_vanilla_co_ref.jpg`.

| GIMP layer | UV draft | Suggested `_co` |
|------------|----------|-----------------|
| `gimp-layers/lp-lemon-paeroa-layer.png` | `uv/tshirt_lp_lemon_paeroa_co_draft.png` | `tshirt_lp_lemon_paeroa_co` |
| `gimp-layers/speights-gold-medal-layer.png` | `uv/tshirt_speights_co_draft.png` | `tshirt_speights_co` |
| `gimp-layers/steinlager-classic-layer.png` | `uv/tshirt_steinlager_co_draft.png` | `tshirt_steinlager_co` |
| `gimp-layers/william-cody-bourbon-cola-layer.png` | `uv/tshirt_william_cody_co_draft.png` | `tshirt_william_cody_co` |
| `gimp-layers/billy-maverick-navy-layer.png` | `uv/tshirt_billy_maverick_navy_co_draft.png` | `tshirt_billy_maverick_navy_co` |
| `gimp-layers/billy-maverick-black-layer.png` | `uv/tshirt_billy_maverick_black_co_draft.png` | `tshirt_billy_maverick_black_co` |
| `gimp-layers/great-northern-layer.png` | `uv/tshirt_great_northern_co_draft.png` | `tshirt_great_northern_co` |
| `gimp-layers/xxxx-gold-layer.png` | `uv/tshirt_xxxx_gold_co_draft.png` | `tshirt_xxxx_gold_co` |
| `gimp-layers/export-gold-layer.png` | `uv/tshirt_export_gold_co_draft.png` | `tshirt_export_gold_co` |
| `gimp-layers/east-india-pale-ale-layer.png` | `uv/tshirt_east_india_pale_ale_co_draft.png` | `tshirt_east_india_pale_ale_co` |
| `gimp-layers/tooheys-new-layer.png` | `uv/tshirt_tooheys_new_co_draft.png` | `tshirt_tooheys_new_co` |
| `gimp-layers/monster-zero-ultra-layer.png` | `uv/tshirt_monster_zero_ultra_co_draft.png` | `tshirt_monster_zero_ultra_co` |
| `gimp-layers/fonterra-logo-layer.png` | (logo layer; hi-vis tee draft separate) | — |
| `gimp-layers/tip-top-hokey-pokey-layer.png` | — | `tshirt_tip_top_hokey_pokey_co` |
| `gimp-layers/whittakers-creamy-milk-layer.png` | — | `tshirt_whittakers_creamy_milk_co` |
| `gimp-layers/marmite-nz-layer.png` | — | `tshirt_marmite_nz_co` |
| `gimp-layers/watties-baked-beans-layer.png` | — | `tshirt_watties_baked_beans_co` |
| `gimp-layers/v-original-layer.png` | — | `tshirt_v_original_co` |
| `gimp-layers/bluebird-originals-layer.png` | — | `tshirt_bluebird_originals_co` |
| `gimp-layers/anchor-butter-layer.png` | — | `tshirt_anchor_butter_co` |
| `gimp-layers/pics-peanut-butter-layer.png` | — | `tshirt_pics_peanut_butter_co` |
| `gimp-layers/vegemite-layer.png` | — | `tshirt_vegemite_co` |
| `gimp-layers/tim-tam-original-layer.png` | — | `tshirt_tim_tam_original_co` |
| `gimp-layers/milo-layer.png` | — | `tshirt_milo_co` |
| `gimp-layers/bundaberg-ginger-beer-layer.png` | — | `tshirt_bundaberg_ginger_beer_co` |
| `gimp-layers/weet-bix-layer.png` | — | `tshirt_weet_bix_co` |
| `gimp-layers/cherry-ripe-layer.png` | — | `tshirt_cherry_ripe_co` |
| `gimp-layers/taranaki-draught-layer.png` | — | `tshirt_taranaki_draught_co` |
| `gimp-layers/smirnoff-ice-double-black-wrapper.png` (also `*-layer.png`) | — | `tshirt_smirnoff_ice_double_black_co` |
| `gimp-layers/suntory-196-double-lemon-wrapper.png` (also `*-layer.png`) | — | `tshirt_suntory_196_double_lemon_co` |
| `gimp-layers/tooheys-extra-dry-wrapper.png` (also `*-layer.png`) | — | `tshirt_tooheys_extra_dry_co` |
| `gimp-layers/canadian-club-dry-wrapper.png` (also `*-layer.png`) | — | `tshirt_canadian_club_dry_co` |
| `gimp-layers/carlton-dry-wrapper.png` (also `*-layer.png`) | — | `tshirt_carlton_dry_co` |
| `gimp-layers/jim-beam-bourbon-cola-wrapper.png` (also `*-layer.png`) | — | `tshirt_jim_beam_bourbon_cola_co` |
| `gimp-layers/victoria-bitter-wrapper.png` (also `*-layer.png`) | — | `tshirt_victoria_bitter_co` |

**Food/drink wave 2 sources:** real supermarket packaging photos (Foodstuffs NZ / Coles CDN) + collector single-can photo for Taranaki Draught (`refs/<kebab>.png` + `.jpg`). Bundaberg uses a **single-bottle** front label (not 4-pack). Smirnoff Ice Double Black uses Harri’s provided can photo (`refs/smirnoff-ice-double-black-can.png`) — flat crop only onto opaque 1024² black (also `smirnoff-ice-double-black-flat.png`). Suntory -196 Double Lemon uses Harri’s can photo (`refs/suntory-196-double-lemon-can.png`) — flat crop only onto opaque 1024² (also `suntory-196-double-lemon-flat.png` / `*-print.png`). Tooheys Extra Dry uses Harri’s can photo (`refs/tooheys-extra-dry-can.png`) — flat crop only onto opaque 1024² black (also `tooheys-extra-dry-flat.png` / `*-print.png`). Canadian Club Dry uses Harri’s provided can photo (`refs/canadian-club-dry-can.png`) — flat crop only onto opaque 1024² white (also `canadian-club-dry-flat.png` / `*-print.png`). Carlton Dry uses Harri’s can photo (`refs/carlton-dry-can.png`) — flat crop only onto opaque 1024² black (also `carlton-dry-flat.png` / `*-print.png`). Jim Beam Bourbon & Cola uses Harri’s provided can photo (`refs/jim-beam-bourbon-cola-can.png`) — flat crop only onto opaque 1024² white (also `jim-beam-bourbon-cola-flat.png` / `*-print.png`). Victoria Bitter uses Harri’s can photo (`refs/victoria-bitter-can.png`) — flat crop onto opaque 1024² brand green with condensation flattened (also `victoria-bitter-flat.png` / `*-print.png`). Cleaned to dense opaque 1024² flats — brand marks kept from photos (no AI logo redraw).

**GIMP scale (important):** use **Cubic** or **NoHalo** when scaling these layers. Layers are **dense** (fully opaque RGB fills) so they stretch without salt/pepper transparent holes. Avoid soft/half-transparent interiors.

**GIMP → `.paa` reminder:** File → Open as Layers the `*-layer.png` over UV base, Multiply/Overlay as needed, export PNG, convert with TexView2 / ImageToPAA to e.g. `tshirt_speights_co.paa` (same pattern as `tshirt_keybro_co.paa`). Point `hiddenSelectionsTextures[]` at the new `_co`.

Absolute paths: `/cursor/stores/self/media/kiwiana-clothing/gimp-layers/` and `.../uv/`.

## Notes

- These are **albedo / diffuse print layers**, not normal or specular maps.
- Keep designs large enough to read on clothing UV scale; avoid shrinking prints until they look like noise in-game.
- Directions A–C: no copyrighted brand logos; do not add Adidas / All Blacks / NZR / real hunting-brand marks when painting further in GIMP.
- Direction D: Harri private DayZ drink **wrapper** reskins — all `gimp-layers/*-layer.png` are **1024×1024** dense opaque flats (L&P model); keep GIMP→`.paa` naming as `tshirt_<brand>_co`.

## Follow-up

Confirm which vanilla (or mod) **classnames** to target first for each type (e.g. specific hoodie / tee / pants).
