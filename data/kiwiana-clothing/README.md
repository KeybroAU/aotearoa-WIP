# Kiwiana / KeybroGaming clothing textures

Starter diffuse-style fabric PNGs (1024×1024 RGB) for DayZ clothing reskins in GIMP. Photoreal fabric weave look — albedo / diffuse print layers only (not normal or specular). No official brand logos or trademarks.

## Target garments

1. **T-shirt** — chest/back prints + sleeve tiles
2. **Hoodie** — torso panel + sleeve/banding tiles
3. **Pants** — thigh/leg panels + solid/camo base fills

## Style directions

| Direction | Look | Key files |
|-----------|------|-----------|
| **A — Black kit / silver fern** | Black jersey vibe; silver fern; no All Blacks / Adidas / NZR marks | `fern-black-print`, `jersey-fern-chest`, `jersey-fern-sleeve`, `hoodie-torso-fern`, `kiwi-bird-print`, `koru-band`, `nz-geo-panel` |
| **B — NZ hunting / outdoor** | Earth tones, bush camo (generic outdoor apparel; no real brand marks) | `hunting-bush-camo`, `hunting-earth-solid`, `fern-olive-print`, `pants-thigh-camo`, `koru-tile` |
| **Bonus** | NZ tradie hi-vis | `hivis-tradie` |
| **C — KeybroGaming merch** | Black tee; KeybroGaming wordmark + **keybrogaming.com**; fern/kiwi accents | `keybrogaming-tee-chest`, `keybrogaming-tee-sleeve`, `keybrogaming-tee-back` |
| **D — Fonterra hi-vis** | Hi-vis tee / hoodie / beanie with Fonterra print layers | `fonterra-hivis-tee-print`, `fonterra-hivis-hoodie-print`, `fonterra-beanie-black-print`, `fonterra-logo-flat` |

## File index

| File | For | Tee | Hoodie | Pants |
|------|-----|-----|--------|-------|
| `fern-black-print.png` | Silver fern on black jersey | chest/back | torso accent | — |
| `jersey-fern-chest.png` | Athletic black kit chest fern | **primary chest** | torso | — |
| `jersey-fern-sleeve.png` | Black jersey fern sleeve tile | sleeves | sleeves | — |
| `hoodie-torso-fern.png` | Black fleece torso fern | — | **primary torso** | — |
| `kiwi-bird-print.png` | Kiwi bird chest/back graphic | chest/back | back print | — |
| `koru-band.png` | Koru/kowhaiwhai banding strip | sleeve band | hem / sleeve | thigh stripe |
| `koru-tile.png` | Subtle koru tile on charcoal | sleeves / fill | sleeves / fill | pocket fill |
| `nz-geo-panel.png` | Black / white / red geometric panel | chest panel | chest panel | — |
| `hunting-bush-camo.png` | Bush camo + fern accents | fill | fill | fill |
| `hunting-earth-solid.png` | Olive-khaki outdoor solid | base dye | base dye | base dye |
| `fern-olive-print.png` | Fern print on olive/bush | chest | torso | — |
| `pants-thigh-camo.png` | Hunting camo thigh panel | — | — | **primary thigh** |
| `hivis-tradie.png` | Hi-vis orange + black workwear | accent | accent | — |
| `keybrogaming-tee-chest.png` | KeybroGaming chest + URL | **primary chest** | torso accent | — |
| `keybrogaming-tee-sleeve.png` | KeybroGaming sleeve + URL | sleeves | sleeves | — |
| `keybrogaming-tee-back.png` | KeybroGaming back + URL | **back** | back print | — |
| `fonterra-hivis-tee-print.png` | Fonterra hi-vis tee print | **primary chest** | — | — |
| `fonterra-hivis-hoodie-print.png` | Fonterra hi-vis hoodie print | — | **primary torso** | — |
| `fonterra-beanie-black-print.png` | Fonterra black beanie print | — | — | beanie |
| `fonterra-logo-flat.png` | Flat Fonterra logo (print source) | accent | accent | beanie |

## Fonterra hi-vis

Print layers for a Fonterra-branded hi-vis tee, hoodie, and black beanie:

- Tee: `fonterra-hivis-tee-print.png`
- Hoodie: `fonterra-hivis-hoodie-print.png`
- Beanie: `fonterra-beanie-black-print.png`
- Flat logo source: `fonterra-logo-flat.png`
- UV draft (tee): `uv/tshirt_fonterra_hivis_co_draft.png`

Use the UV draft as the bottom layer in GIMP, then place `fonterra-hivis-tee-print` (or `gimp-layers/fonterra-logo-layer.png`) over the chest islands.

Food/drink wave 2: dense opaque **1024×1024** flats from real packaging photos (`refs/<kebab>.png`). Bundaberg = **single bottle** front label (not 4-pack). Smirnoff Ice Double Black = Harri single-can photo, flat crop only. Matching `*-print.png` / `*-flat.png` synced. Brand marks kept from photos (no AI logo redraw).
## GIMP brand layers (`gimp-layers/`)

Flat **wrapper** panels (L&P model): **exactly 1024×1024**, fully opaque / dense RGB — stretch-safe in GIMP. Not 3D can photos (no condensation / cylinder curve). Open the UV base, then **File → Open as Layers**. When scaling, use **Cubic** or **NoHalo**.

| Layer file | Use |
|------------|-----|
| `lp-lemon-paeroa-layer.png` | L&P Lemon & Paeroa (wrapper model) |
| `fonterra-logo-layer.png` | Fonterra mark on hi-vis tee / hoodie / beanie |
| `billy-maverick-black-layer.png` | Billy Maverick (black) |
| `billy-maverick-navy-layer.png` | Billy Maverick (navy) |
| `east-india-pale-ale-layer.png` | East India Pale Ale |
| `export-gold-layer.png` | Export Gold |
| `great-northern-layer.png` | Great Northern |
| `monster-zero-ultra-layer.png` | Monster Zero Ultra |
| `speights-gold-medal-layer.png` | Speight's Gold Medal |
| `steinlager-classic-layer.png` | Steinlager Classic |
| `tooheys-new-layer.png` | Tooheys New |
| `william-cody-bourbon-cola-layer.png` | William Cody Bourbon & Cola |
| `jack-daniels-cola-wrapper.png` | Jack Daniel's Tennessee Whiskey & Cola (Harri can photo, flat crop) |
| `xxxx-gold-layer.png` | XXXX Gold |
| `tip-top-hokey-pokey-layer.png` | Tip Top Hokey Pokey (NZ) |
| `whittakers-creamy-milk-layer.png` | Whittaker's Creamy Milk (NZ) |
| `marmite-nz-layer.png` | Sanitarium Marmite (NZ) |
| `watties-baked-beans-layer.png` | Wattie's Baked Beans (NZ) |
| `v-original-layer.png` | V Original energy (NZ) |
| `bluebird-originals-layer.png` | Bluebird Originals Ready Salted (NZ) |
| `anchor-butter-layer.png` | Anchor Butter (NZ) |
| `pics-peanut-butter-layer.png` | Pic's Peanut Butter (NZ) |
| `vegemite-layer.png` | Vegemite (AU) |
| `tim-tam-original-layer.png` | Arnott's Tim Tam Original (AU) |
| `milo-layer.png` | Nestlé Milo Classic NZ |
| `bundaberg-ginger-beer-layer.png` | Bundaberg Ginger Beer (AU) |
| `bundaberg-original-cola-wrapper.png` | Bundaberg Original & Cola rum (AU; also `bundaberg-original-cola-layer.png`) |
| `weet-bix-layer.png` | Sanitarium Weet-Bix (NZ/AU) |
| `cherry-ripe-layer.png` | Cadbury Cherry Ripe (AU) |
| `taranaki-draught-layer.png` | Taranaki Draught (NZ, single can) |
| `smirnoff-ice-double-black-vstyle-wrap.png` | Smirnoff Ice Double Black flat unrolled wrap (V-layout) |
| `hard-rated-alcoholic-lemon-vstyle-wrap.png` | Hard Rated Alcoholic Lemon flat unrolled wrap |
| `suntory-196-double-lemon-vstyle-wrap.png` | Suntory -196 Double Lemon flat unrolled wrap |
| `canadian-club-dry-vstyle-wrap.png` | Canadian Club Dry flat unrolled wrap |
| `jim-beam-bourbon-cola-vstyle-wrap.png` | Jim Beam Bourbon & Cola flat unrolled wrap |
| `jameson-dry-lime-vstyle-wrap.png` | Jameson Dry & Lime flat unrolled wrap |
| `corona-extra-vstyle-wrap.png` | Corona Extra flat unrolled wrap |
| `carlton-dry-vstyle-wrap.png` | Carlton Dry flat unrolled wrap |
| `tooheys-extra-dry-vstyle-wrap.png` | Tooheys Extra Dry flat unrolled wrap |
| `victoria-bitter-vstyle-wrap.png` | Victoria Bitter flat unrolled wrap |
| `bundaberg-original-cola-vstyle-wrap.png` | Bundaberg Original & Cola flat unrolled wrap |
| `jack-daniels-cola-vstyle-wrap.png` | Jack Daniel's Cola flat unrolled wrap |
| `smirnoff-ice-double-black-layer.png` | Smirnoff Ice Double Black (Harri can photo, flat crop) |
| `smirnoff-ice-double-black-wrapper.png` | Same panel (wrapper alias) |
| `suntory-196-double-lemon-layer.png` | Suntory -196 Double Lemon (Harri can photo; flat crop) |
| `suntory-196-double-lemon-wrapper.png` | Same as layer (wrapper alias) |
| `tooheys-extra-dry-layer.png` | Tooheys Extra Dry (Harri can photo, flat crop) |
| `tooheys-extra-dry-wrapper.png` | Same panel (wrapper alias) |
| `canadian-club-dry-layer.png` | Canadian Club Dry (Harri can photo, flat crop) |
| `canadian-club-dry-wrapper.png` | Same panel (wrapper alias) |
| `carlton-dry-layer.png` | Carlton Dry Lower Carb (Harri can photo, flat crop) |
| `carlton-dry-wrapper.png` | Same panel (wrapper alias) |
| `corona-extra-layer.png` | Corona Extra (Harri bottle/label photo, condensation flattened) |
| `corona-extra-wrapper.png` | Same panel (wrapper alias) |
| `jim-beam-bourbon-cola-wrapper.png` (also `*-layer.png`) | Jim Beam Bourbon & Cola (Harri can photo → opaque 1024² white) |
| `victoria-bitter-layer.png` | Victoria Bitter (Harri can photo, flat crop) |
| `victoria-bitter-wrapper.png` | Same panel (wrapper alias) |
| `jameson-dry-lime-wrapper.png` | Jameson Irish Whiskey Dry & Lime (RTD can; also `jameson-dry-lime-layer.png`) |

Food/drink wave 2: dense opaque **1024×1024** flats from packaging photos (`refs/<kebab>.png`). RTD/beer **`*-vstyle-wrap.png`**: flat unrolled print templates (**896×1200**) matching V Energy wrap layout (front panel + optional side mark; no 3D can photos). Brand marks kept; no V-green rebrand. Matching wrappers/refs synced where present.
Food/drink wave 2: dense opaque **1024×1024** flats from real packaging photos (`refs/<kebab>.png`). Bundaberg = **single bottle** front label (not 4-pack). Matching `*-print.png` synced. Brand marks kept from photos (no AI logo redraw).
Harri RTD can photo: `refs/suntory-196-double-lemon-can.png` → opaque 1024² wrapper (`gimp-layers/suntory-196-double-lemon-wrapper.png`); photo used as-is (flat crop / clarity only, no redesign).
Food/drink wave 2: dense opaque **1024×1024** flats from real packaging photos (`refs/<kebab>.png`). Bundaberg = **single bottle** front label (not 4-pack). Tooheys Extra Dry = Harri single-can photo, flat crop only. Matching `*-print.png` / `*-flat.png` synced. Brand marks kept from photos (no AI logo redraw).
Food/drink wave 2: dense opaque **1024×1024** flats from real packaging photos (`refs/<kebab>.png`). Bundaberg = **single bottle** front label (not 4-pack). Canadian Club Dry = Harri single-can photo, flat crop only onto opaque white 1024². Matching `*-print.png` / `*-flat.png` synced. Brand marks kept from photos (no AI logo redraw).
Food/drink wave 2: dense opaque **1024×1024** flats from real packaging photos (`refs/<kebab>.png`). Bundaberg = **single bottle** front label (not 4-pack). Carlton Dry = Harri single-can photo, flat crop only. Matching `*-print.png` / `*-flat.png` synced. Brand marks kept from photos (no AI logo redraw).
Food/drink wave 2: dense opaque **1024×1024** flats from real packaging photos (`refs/<kebab>.png`). Bundaberg = **single bottle** front label (not 4-pack). Corona Extra = Harri bottle/label photo, flat crop + condensation flatten. Matching `*-print.png` / `*-flat.png` synced. Brand marks kept from photos (no AI logo redraw).
Food/drink wave 2: dense opaque **1024×1024** flats from real packaging photos (`refs/<kebab>.png`). Bundaberg = **single bottle** front label (not 4-pack). Jim Beam Bourbon & Cola = Harri can photo flat-cropped onto opaque white (`refs/jim-beam-bourbon-cola-can.png`; also `jim-beam-bourbon-cola-flat.png` / `*-print.png`). Matching `*-print.png` synced. Brand marks kept from photos (no AI logo redraw).
Food/drink wave 2: dense opaque **1024×1024** flats from real packaging photos (`refs/<kebab>.png`). Bundaberg = **single bottle** front label (not 4-pack). Victoria Bitter = Harri single-can photo, flat crop only (condensation flattened). Matching `*-print.png` / `*-flat.png` synced. Brand marks kept from photos (no AI logo redraw).

Scale / position over UV islands (Cubic/NoHalo), soft-erase outside, blend, then export merged PNG → `.paa` as usual.

## KeybroGaming tee

Black/dark jersey merch layers with the KEYBROGAMING wordmark and exact URL `keybrogaming.com`:

- Chest: `keybrogaming-tee-chest.png`
- Sleeve: `keybrogaming-tee-sleeve.png`
- Back: `keybrogaming-tee-back.png`

Use as print layers over a black tee UV base. No third-party brand marks.

## DayZ addon

Packed addon scaffold: [`KeybrosKiwiClothing/`](../../KeybrosKiwiClothing/). Config class `Tshirt_keybrogaming` expects `KeybrosKiwiClothing\data\tshirt_keybro_co.paa` (produce from the KeybroGaming tee PNGs over the vanilla tee UV — see `KeybrosKiwiClothing/data/README.md`).

## GIMP → DayZ

1. Convert the vanilla clothing `_co.paa` (or equivalent diffuse) to PNG with TexView2 / ImageToPAA.
2. In GIMP, open the UV base as the bottom layer; open a pack texture as a new layer.
3. Scale / position over the UV islands (chest, back, sleeves, thighs); for `gimp-layers/` wrappers use **Cubic** or **NoHalo**; soft-erase outside.
4. Blend with **Multiply**, **Overlay**, or **Normal** at reduced opacity so fabric weave still reads.
5. Export merged PNG (1024 or upscale to 2048 if needed).
6. Convert PNG → `.paa` into `KeybrosKiwiClothing/data/` (e.g. `tshirt_keybro_co.paa`) and point `hiddenSelectionsTextures[]` at `KeybrosKiwiClothing\data\<name>_co.paa`.

Suggested starter combos:

| Garment | Direction A | Direction B |
|---------|-------------|-------------|
| **T-shirt** | `jersey-fern-chest` + `jersey-fern-sleeve` | `fern-olive-print` + `hunting-earth-solid` |
| **Hoodie** | `hoodie-torso-fern` + `koru-band` | `hunting-bush-camo` + `fern-olive-print` |
| **Pants** | black fill + `koru-band` thigh stripe | `pants-thigh-camo` over bush/earth |
| **T-shirt (KeybroGaming)** | `keybrogaming-tee-chest` + sleeve (+ optional back) | — |
