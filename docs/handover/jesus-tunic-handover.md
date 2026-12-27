# MerkGod Jesus tunic handover

Updated 2026-12-27 8:15 PM Brisbane.

## Current status (27 Dec, 8:15 PM Brisbane)
1. **`v11` (boots ground/inventory preview direction fix on `jesus_boots_g.p3d` only) — LIVE on Steam Workshop [`3861587819`](https://steamcommunity.com/sharedfiles/filedetails/?id=3861587819) (`ManifestID 4832958850036931572`)**:
   - Updated ONLY `MerkGodTunicTest\data\jesus_boots_g.p3d` (`7,920,023` B, SHA-256 `67EB312FAFA905043A7754BF6DE2804D8718957F8C128AF24390063ECDE85694`): rotated 180° around Y across all 9 LODs so toes/laces face `+Z`, and Memory LOD `invview` set to front-3/4 elevated camera eye `(0.344, 0.413, 0.416)` matching vanilla DayZ ground boots. All other 16 `.p3d`s, `config.cpp`, `model.cfg`, `types.xml`, `.paa`s, and `.rvmat`s untouched.
   - **Verification (`v11`)**: `binarize.exe` 0 errors / 0 bad warnings / 0 `inf`/`-nan`; `texHeaders.bin` (17 headers, `3,609` B); PBO `52,911,677` B, SHA-256 `3A34142A9492A12465279DE03EF735A28B806DA77B7C3D45E54AADAE51E0B876`, `DSCheckSignatures OK` across pack/publish/`DayZServer`; full LZO1X ODOL v56 verification passed **17 / 17** packed models (`jesus_boots_g.p3d` `LOD0 = 13,610`, `Mem1e15 = OK`, `invview = (0.344, 0.413, 0.416)`, zero regressions on the other 16 models).
   - **Server & Workshop (`v11`)**: Synced to `DayZServer\@MerkGodTunicTest`; Steam Workshop `3861587819` live at `ManifestID 4832958850036931572` (`52,917,881` B, Public, tags `Mod,Character,Equipment`, cover intact, plain non-AI 1,799-char BBCode description).
   - **Refreshed Workshop Gallery (27 Dec, 6:31 PM Brisbane, metadata-only)**: Added 5 new verified showcase JPGs (`gallery_ingame_boots_clean.jpg`, `gallery_ingame_sandals_clean.jpg` — both cleanly cropped around the character with zero UI panels/tooltips — plus `gallery_kilt_showcase.jpg`, `gallery_boots_showcase.jpg`, `gallery_sandals_showcase.jpg`, archived in `media/jesus-tunic/workshop-gallery-v11/`) alongside the 4 existing robe/vest/sombrero showcase images (**10 total Workshop images**: cover + 9 gallery previews, `ManifestID 4832958850036931572` untouched).
   - **Server-owner share kit (27 Dec)**: Plain `MerkGod_Clothing` share folder and matching `.zip` staged on Desktop for direct handoff to server owners.
2. **`v10` (9-item `MerkGodTunicTest` pack: adds `MerkGod_Boots` tall distressed leather boots & `MerkGod_Sandals` weathered leather Jesus sandals) — superseded by `v11` above**:
   - **New 8th & 9th spawn classes** (all 7 existing `v9` items untouched; `"DZ_Characters_Shoes"` added to `requiredAddons[]`):
     - `MerkGod_Boots` (`"MerkGod Distressed Leather Boots"`, inherits `MilitaryBoots_ColorBase`, `Feet` slot, `itemSize[] = {4, 4}`, `weight = 1100`, `heatIsolation = 0.7`, vanilla boot `GlobalArmor` + knife slot + `DamageSystem` `healthLevels` -> `jesus_boots*.rvmat`). Uses `jesus_boots_{m,f,g}.p3d`, 4 PBR `.paa` maps (`jesus_boots_{co,nohq,smdi,as}.paa`), and 3 `.rvmat`s (`jesus_boots{,_damage,_destruct}.rvmat`), merged cleanly into `MerkGodTunicTest\data\model.cfg`.
     - `MerkGod_Sandals` (`"MerkGod Leather Sandals"`, inherits `Sneakers_ColorBase`, `Feet` slot, `itemSize[] = {3, 2}`, `weight = 350`, `heatIsolation = 0.15`, `hiddenSelections[] = {"camoGround","camoMale","camoFemale","personality"}` with `""` at index 3 in both `hiddenSelectionsTextures[]` and `hiddenSelectionsMaterials[]` + `DamageSystem` `healthLevels` -> `jesus_sandals*.rvmat` only, preserving bare-foot `personality` skin). Uses `jesus_sandals_{m,f,g}.p3d`, 4 PBR `.paa` maps (`jesus_sandals_{co,nohq,smdi,as}.paa`), and 3 `.rvmat`s (`jesus_sandals{,_damage,_destruct}.rvmat`), merged into `model.cfg`.
   - **9 active spawn classes** (XML-validated across `MerkGodTunicTest\ce\types.xml`, `docs/merkgodtunictest-types.xml`, publish staging, and `DayZServer`): `MerkGod_JesusOnePieceRobe`, `MerkGod_JesusOnePieceRobeBlood`, `MerkGod_PlateCarrierVest_Blood`, `MerkGod_PlateCarrierPouches_Blood`, `MerkGod_SombreroWide`, `MerkGod_SombreroWide_Mexican`, `MerkGod_Kilt`, `MerkGod_Boots`, `MerkGod_Sandals`.
   - **Verification (`v10`)**: All 6 new `.rvmat`s validated with `CfgConvert.exe`; `binarize.exe` 0 errors / 0 bad warnings / 0 `inf`/`-nan`; `texHeaders.bin` (17 headers, `3,609` B); PBO `52,912,353` B, SHA-256 `ABE15F22F26D55B31F149DA1399607EDB548965F28BF8A77D4F9EACADF99834D` (`50` files, no raw `config.cpp`/`model.cfg`), `DSCheckSignatures OK` in pack/publish/`DayZServer`; debinarized `config.bin` verified; full LZO1X ODOL v56 verification passed **17 / 17** packed `.p3d`s (`special=0x0`, `autoCenter=0`, `clipOr=0x0`, `DayzTemporarySkeleton(159)` on all worn models, `0` NaN/Inf, `0` unweighted, `rem=0`, zero `merkgod\data\` leftovers).
   - **Git, Server & Workshop (`v10`)**: Committed & pushed to `KeybroAU/KeybrosCustomClothing` `main` commit `c80a89c09e1b6ebbb905b28ed09a00c05045f8a8` strictly as `KeybroAU <harrievansdrift@gmail.com>` (`aotearoa-WIP` untouched); synced to `DayZServer\@MerkGodTunicTest`; Steam Workshop `3861587819` live at `ManifestID 7818922660113386862` (`52,918,557` B, Public, tags/cover/4 gallery images intact, updated 7,915-char 9-item BBCode description).
2. **`v9` (Highland Kilt sporran bone-weight fix on `Skirt_Kilt_M.p3d` & `Skirt_Kilt_F.p3d` only) — superseded by `v10` above**:
   - Updated ONLY `Skirt_Kilt_M.p3d` (`10,878,437` B, ODOL LOD0 `11,152` verts) and `Skirt_Kilt_F.p3d` (`10,940,341` B, ODOL LOD0 `11,184` verts) so the sporran tracks the pelvis cleanly during movement. Clean `bin_v9`/`pack_v9` (`27,217,623` B, SHA-256 `E2A91AE2F8A0092E0C518BD79222B19378353AB22C98FBE6735EC4A96329964F`, `DSCheckSignatures OK`, 11/11 ODOL v56 PASS), committed & pushed to `KeybroAU/KeybrosCustomClothing` `main` commit `30f8df3b74327e2c1a2d20a466199d52d4072488`, Workshop `ManifestID 6739672359627550851`.
3. **`v8` (7-item `MerkGodTunicTest` pack: adds `MerkGod_Kilt` Highland Tartan Kilt v2) — superseded by `v9`/`v10` above**:
   - **New 7th spawn class**: `MerkGod_Kilt` (`"MerkGod Highland Kilt"`, inherits `Skirt_ColorBase`, `"DZ_Characters_Pants"` in `requiredAddons[]`, `Legs` slot, `itemSize/itemsCargoSize {4, 2}`, `weight = 650`, `heatIsolation = 0.5`). Uses retargeted `MerkGodTunicTest\data\Skirt_Kilt{_M,_F,}.p3d`, 4 `2048x2048` PBR `.paa` maps (`kilt_co/nohq/smdi/as.paa`), custom `kilt*.rvmat` + `DamageSystem.GlobalHealth.Health.healthLevels` + `GlobalArmor`, and merged `model.cfg`.
   - **Kilt v2 geometry & sporran placement**: 24 sculpted asymmetric 3D knife pleats, front apron overlap with inner tartan lining, 360° pebbled leather belt + Celtic brass buckle, sculpted full-dress fur sporran (arched Celtic pewter cantle, 3 pewter bells + chains + fur tassels, draped hip chain, centered 6.0 cm M / 5.9 cm F below buckle, 0.0 mm robe clipping and 0 leg clipping across poses), Highland sword kilt pin, and neatly folded ground kilt (`Skirt_Kilt.p3d`). Source deliverables remain staged in `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/internal/kilt-realism-v2/` and renders in `media/jesus-tunic/kilt/realism-v2/` (pre-upgrade backup under `media/jesus-tunic/kilt/refs/backup/before-realism-v2/`).
   - **7 active spawn classes** (validated across `MerkGodTunicTest\ce\types.xml`, `docs/merkgodtunictest-types.xml`, publish staging, and `DayZServer`): `MerkGod_JesusOnePieceRobe`, `MerkGod_JesusOnePieceRobeBlood`, `MerkGod_PlateCarrierVest_Blood`, `MerkGod_PlateCarrierPouches_Blood`, `MerkGod_SombreroWide`, `MerkGod_SombreroWide_Mexican`, `MerkGod_Kilt`. All 6 existing `v7` items untouched.
   - **Verification (`v8`)**: `binarize.exe` 0 errors / 0 bad warnings; `texHeaders.bin` (9 headers, `1,913` B); PBO `27,037,523` B, SHA-256 `66AA2D55A59C46C9C14AF66C6C74CEF4ACF0B9C17A37F496D4876372A3D768B6`, `DSCheckSignatures OK`; debinarized `config.bin` verified; full LZO1X ODOL v56 verification passed on all 11 packed `.p3d`s (6 robes + 2 sombreros + 3 kilts, zero `merkgod\data\` leftovers).
   - **Git, Server & Workshop (`v8`)**: Committed & pushed to `KeybroAU/KeybrosCustomClothing` `main` commit `f10c069d10b9868b30ee9975171592ea8343b765` strictly as `KeybroAU <harrievansdrift@gmail.com>` (`aotearoa-WIP` untouched); synced to `DayZServer\@MerkGodTunicTest`; Steam Workshop `3861587819` live at `ManifestID 3265763651842341582` (`27,042,610` B, Public, tags/cover/4 gallery images/7,479-char 7-item BBCode intact).
2. **`v7` (6-item `MerkGodTunicTest` pack: realistic blood robe + Black Charro & Golden Straw Mexican Sombreros) — superseded by `v8` above**:
   - **New/updated `.paa` textures** (verified identical across store, repo, `P:\`, and packed PBO):
     - `robe_onepiece_blood_co.paa` (`blood-v2`, `2,218,116` B, SHA-256 `98DEE0E8D02ACB9F61539A5597F7ACF9F829D9CB682F4B8A5B2B711EFF5F2050`): photoreal woven-linen soak, directional splatter, downward gravity drips, oxidized oxblood-to-rust tones, crisp Sacred Heart.
     - `sombrero_merkgod_co.paa` (`black-v2`, `1,080,176` B, SHA-256 `F9762109E04546731A6712747A7838A60DFDC17C61B4B28A4D9A3E0DD61C3A86`): deep jet-black woven palm/felt with gold/silver charro embroidery and woven Saltillo sarape hatband (`MerkGod_SombreroWide`, `"MerkGod Charro Sombrero (Black)"`).
     - `sombrero_merkgod_mexican_co.paa` (`mexican-v2`, `1,374,545` B, SHA-256 `2EDA191AE39A1C82C3615CA43F9F15F17DEACBD22F30CA869B728D9C0F5475D0`): golden palm straw Mexican charro/fiesta sombrero (`MerkGod_SombreroWide_Mexican`, `"MerkGod Mexican Sombrero (Straw)"`, inheriting via verified 100%-coverage `hiddenSelections` on `Sombrero.p3d` / `Sombrero_g.p3d`).
     - Plate carrier, pouches, clean robe, all 6 robe `.p3d`s, and custom `robe_onepiece*.rvmat` left untouched.
   - **6 active spawn classes** (validated across `MerkGodTunicTest\ce\types.xml`, `docs/merkgodtunictest-types.xml`, publish, and `DayZServer`): `MerkGod_JesusOnePieceRobe`, `MerkGod_JesusOnePieceRobeBlood`, `MerkGod_PlateCarrierVest_Blood`, `MerkGod_PlateCarrierPouches_Blood`, `MerkGod_SombreroWide`, `MerkGod_SombreroWide_Mexican`.
   - **Verification (`v7`)**: `binarize.exe` 0 errors / 0 bad warnings; `texHeaders.bin` (5 headers, `1,097` B); PBO `16,234,465` B, SHA-256 `9807203F83DF08DCDD92427007830E2F5B42F19170D959B6A1BBD2F04BD70B72`, `DSCheckSignatures OK`; debinarized `config.bin` verified; full LZO1X ODOL v56 verification passed on all 8 `.p3d`s (6 robes + 2 sombreros).
   - **Git, Server & Workshop (`v7`)**: Committed & pushed to `KeybroAU/KeybrosCustomClothing` `main` commit `a9ee355c43f5787d747babb4ba3edc46498a1f04` strictly as `KeybroAU <harrievansdrift@gmail.com>` (`aotearoa-WIP` untouched); synced to `DayZServer\@MerkGodTunicTest`; Steam Workshop `3861587819` live at `ManifestID 7680838680849565360` (`16,239,027` B, Public, tags/cover/4 gallery images/5,834-char BBCode intact).
2. **`KEY-144` (Crash, A-pose, orientation & VPP preview fix) — VERIFIED FIXED IN-GAME (`done`)**:
   - Confirmed from Harri's 16 live in-game DayZ screenshots (both clean and blood robes equipped, arms animated naturally, main-menu sitting pose works, open front shows legs cleanly, Sacred Heart plate carrier + pouches + sombrero all equip together, inventory icons work, zero crashes).
3. **`KEY-145` (`v6` custom `.rvmat` + `DamageSystem` override release) — included in `v7` (`for-review`, awaiting Harri's quick in-game check)**:
   - Custom `MerkGodTunicTest\data\robe_onepiece*.rvmat` + `hiddenSelectionsMaterials[]` + `DamageSystem.GlobalHealth.Health.healthLevels[]` (preserving `GlobalArmor`) in `config.cpp`, removing vanilla `wintermilitarycoat` normal/shadow ghosting (`e0bfa225800699d2b5ae09ce4e0c0704f72f0882`).

## One-piece robe client crash & A-pose forensic diagnosis (26 Dec, 8:57 PM Brisbane)

Confirmed from Harri's local client crash dumps (`20:30:14` and `20:36:22` AEST, `C0000005 ACCESS_VIOLATION` in `DayZ_x64.exe` `enf::MatSuper::slot[6]` -> `0x3c0c7c`/`0x3c0cda`), hosted server RPT (server never crashed), and ODOL v56 decompression vs all 276 vanilla worn clothing P3Ds:
- **Skeleton & weights are NOT missing**: `model.cfg` ran cleanly, `DayzTemporarySkeleton` (159 bones) matches vanilla `wintermilitarycoat_m.p3d` byte-for-byte, and `vertexBoneRef` weights are valid (`0` unweighted, `wsum = 255`).
- **Root cause #1 (Crash + frozen A-pose)**: Every vertex in all 5 LODs of `robe_onepiece_{m,f,blood_m,blood_f}.p3d` carries bogus MLOD `ptFlags = 0x11` (`POINT_ON_SURFACE | POINT_KEEP_HEIGHT`, inherited from `robe_onepiece_f_armpit_clean_c79_c.p3d`). `binarize.exe` stamped `ModelInfo.special = 0x2`, `clipOr = 0x0c800100`, `LOD.flags = 0x2`, and `Section.special = 0xc0120000` (static terrain-conforming prop flags — 0/276 vanilla clothes and NOT `Sombrero.p3d`).
- **Root cause #2 (`NaN`s in `ModelInfo`)**: Missing empty `1e13` Geometry LOD with `autocenter = 0` caused `ModelInfo.autoCenter = 1` and two literal IEEE-754 `NaN` floats (`(nan, nan, -10.0)`).
- **Additional P3D/PBO defects**: LOD 0 over vanilla cap (`22,388` ODOL verts vs vanilla max `21,589`), `1,702` zero-area UV tris (`binarize.exe` `inf`/`-nan` texel warning), duplicate `#UVSet#` (UV0+UV1), zero-length normals, zero-area 3D faces, female LOD 4 using `woolcoat.rvmat`, `396 KB` of face arrays inside bone selections, and missing `texHeaders.bin` in PBO.
- **Blank VPP 3D preview (`robe_onepiece_g.p3d` & `robe_onepiece_blood_g.p3d`)**: Memory LOD `invview` sits at `Y = 1.341 m` (`1.1+ m` above the folded robe at `Y = 0.06–0.26 m`), and `boundingbox_min`/`boundingbox_max` are inverted.
- **Visual mesh issue**: Chunky red chest bib, thin dangling side ribbons, and male thigh/sleeve clipping are baked into the exported `c79_c` / `refit_c79_v1` mesh geometry itself.

## Steam Workshop publish (LIVE — 5-item pack + full page + `meta.cpp`)

26 Dec 2026, 8:23 PM Brisbane: **Steam Workshop item [`3861587819`](https://steamcommunity.com/sharedfiles/filedetails/?id=3861587819) (`MerkGodTunicTest`) is LIVE with `meta.cpp` (`publishedid = 3861587819;`), all 5 active pack items, cover preview, all 4 gallery showcase images, BBCode description, and changelog.**
- Mod content (republished 8:22 PM Brisbane with `meta.cpp` added after `115 Missing PBO` launcher auto-load diagnosis): GitHub commit `77ec46fb6e0a533027c2fa92777d849cb0f7af0a` on top of `b08c957d172a5d28dfa5416ecc8d1d387577a1ce` (strictly `KeybroAU <harrievansdrift@gmail.com>`), Manifest ID `7243710550351170634`, `20,538,828` bytes (`+104` B `meta.cpp`), unchanged PBO SHA-256 `BD87175D...8A9`, `DSCheckSignatures OK` against `Keybro.bikey`, synced to `DayZServer\@MerkGodTunicTest`.
- Workshop page metadata & media (verified intact after `SetItemContent`): main cover (`workshop_cover.jpg`, `hcontent_preview 12898938532722175993`), all 4 additional gallery previews in order (`clean`, `blood`, `platecarrier`, `sombrero`), exact 5,834-char BBCode description, Public visibility, and tags (`Mod`, `Character`, `Equipment`).
- Note for future direct `ISteamUGC` / `SteamLayerWrap` publishes: always include `meta.cpp` with `protocol = 1; publishedid = <id>; name = "<WorkshopTitle>"; timestamp = <.NET UTC binary ticks>;` because raw UGC uploads do not auto-generate it like DayZ Publisher GUI does.
- Exact 5 active spawn classes (zero old winter/kameez/lab coat files):
  - `MerkGod_JesusOnePieceRobe`
  - `MerkGod_JesusOnePieceRobeBlood`
  - `MerkGod_PlateCarrierVest_Blood`
  - `MerkGod_PlateCarrierPouches_Blood`
  - `MerkGod_SombreroWide` (used verified PR #74 UV-fixed MLODs + fixed-reskin `sombrero_merkgod_co.paa`, avoiding the stale nested copy in OneDrive `@MerkGodSombrero`).
- Clean `types.xml` (`2,859` bytes, SHA-256 `306E2469...8FD7`): bundled in `ce/types.xml` and saved standalone at `docs/merkgodtunictest-types.xml`.
- Fresh studio sombrero renders saved at `media/jesus-tunic/sombrero/sombrero_{front,threeq,top}.png`.
- Updated Workshop showcase images (`media/jesus-tunic/one-piece-robe/workshop/workshop_{cover,platecarrier_showcase,sombrero_showcase,clean_showcase,blood_showcase}.{png,jpg}`, pre-expansion set backed up under `workshop/refs/backup/before-pack-expansion/`) and updated 5-item BBCode description + changelog (`docs/workshop-onepiece-robe-description.md`) completed at 8:04 PM Brisbane.

## Blood Plate Carrier & Pouches reskin (ready for review)

26 Dec 2026, 7:47 PM Brisbane: **Blood-stained white fabric + Sacred Heart reskin of vanilla `PlateCarrierVest` and `PlateCarrierPouches` complete and awaiting Harri's review.**
- Both vanilla items share one 2048×2048 texture atlas (`ballisticvest_*_co.paa`).
- Saved to `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/plate-carrier/`:
  - `platecarrier_blood_co.png` (`5,281,059` bytes, SHA-256 `76084C1B048622F9D88DE35D47E8D09ADA8CC754E93E3257D585AE2ED3364021`)
  - `platecarrier_blood_co.paa` (`1,577,056` bytes, SHA-256 `5D1D621D180A99F3C654495A15B93E8AA02D3AA4E5C118D8F4C4D8AD67542C46`, official `ImageToPAA.exe`, round-trip verified)
  - 3D Cycles renders on vanilla `.p3d`s: `platecarrier_front.png`, `platecarrier_with_pouches_front.png`, `platecarrier_back.png`, `platecarrier_side.png`, `platecarrier_pouches.png`.
- Front Sacred Heart sits centered on the chest below the top velcro admin flap and completely unobstructed above mounted pouches; rear Sacred Heart is centered and horizontally mirrored.
- Proposed classes: `MerkGod_PlateCarrierVest_Blood` (`hiddenSelections[] = {"camoGround","camoMale","camoFemale"}`) and `MerkGod_PlateCarrierPouches_Blood` (`hiddenSelections[] = {"camoGround"}`). Not pushed to git or packed yet — waiting for Harri's approval.

## One-piece robe shirt

26 Dec 2026, 7:14 PM Brisbane: **Both clean (`MerkGod_JesusOnePieceRobe`) and blood-stained (`MerkGod_JesusOnePieceRobeBlood`) one-piece Jesus robe sets COMPLETE and pushed to `https://github.com/KeybroAU/KeybrosCustomClothing` `main` strictly as `KeybroAU <harrievansdrift@gmail.com>`.**
- Commit: `33ac0703a753332a80503accb138cedb6ca0a403` (Sat Dec 26 19:11:30 2026 +1000, zero Grok Build / Cursor attribution). `aotearoa-WIP` untouched. Not packed, signed, or published.
- Clean set (`MerkGodTunicTest/data/`):
  - `robe_onepiece_f.p3d`: `25,109,306` bytes, SHA-256 `CD4B1A92158A3F72B461A1B88182BCB5441FC9A3AE91824D10E6016B0E07AE7D`
  - `robe_onepiece_m.p3d`: `25,168,896` bytes, SHA-256 `ABCA34C01539EF21D63EF5B78CC485B6CB2E854AF7D62E3C3CB139F146C9BA5A`
  - `robe_onepiece_g.p3d`: `6,119,305` bytes, SHA-256 `308AED9E5C3B39CFD811A3C07BC797577D67A6FC3CE51ED0E154C24F8B20A26D`
  - `robe_onepiece_co.paa`: `1,546,498` bytes, SHA-256 `5008675EEAAD5A1DD9CB809F3058938A40F618C9213ADD7DD945F08E8A6D23C5`
- Blood-stained duplicate set (`MerkGodTunicTest/data/`, exact copies with embedded texture path rewritten to `robe_onepiece_blood_co.paa` across all LODs):
  - `robe_onepiece_blood_f.p3d`: `25,618,112` bytes, SHA-256 `37463857C45C616779EE6FBF86A960F8001CB638509A0CCA3472A4D33F111615`
  - `robe_onepiece_blood_m.p3d`: `25,677,702` bytes, SHA-256 `FF9F5FA6E1DC30408BBF53E3B6C0DEF93718B07803DF76DB7B847BE4C12DB863`
  - `robe_onepiece_blood_g.p3d`: `6,292,717` bytes, SHA-256 `31BC24DA98DB16294A811E321B103A196BFE211BB7C8A1A33BC9DB00A6D1F2A4`
  - `robe_onepiece_blood_co.paa`: `1,557,128` bytes, SHA-256 `3368FC7326E40A96B2383A50B9AE5958EB7BB412C337B13736AD8264242DEEAF`
- All 4 worn `.p3d`s verified across all 5 visual LODs: `max_bones_per_vert = 4`, `gt4 = 0`, `unnorm(>1.02) = 0`, `unweighted = 0`, PR 79 ankle hem (`Y <= 0.12`) 100% leg/foot with 0 upleg/pelvis, `camofemale`/`camomale` verified. `config.cpp`, `model.cfg`, `ce/types.xml`, `README.md`, and repo `previews/one-piece-robe/` updated. Store blood previews saved in `media/jesus-tunic/one-piece-robe/{female,male}_blood_export_{front,side,back}.png`.

26 Dec 2026, 7:06 PM Brisbane: **Male one-piece robe mesh PASSED visual & geometry check.** File `internal/male-robe-saved/robe_onepiece_m_refit_c79_v1_20261226_190426.p3d`, SHA-256 `353BE9DEA47328DC499066F529463D30F764CBF9AA42E73FC15A88AAC233A50A`, 25,168,896 bytes, exported 7:04 PM Brisbane. Built via regularized 3D biharmonic thin-plate spline refit from passed 5-LOD female `c79_c` using 10,811 exact UV+3D pairs between Bohemia's `robe_winter_f.p3d` and `robe_winter_m.p3d` (`detJ ∈ [0.9204, 1.3982]`, exact inverse-transpose Jacobian normals). All 10 backface-culled views inspected and passed: smooth cream linen, watertight closed armpits, intact sleeves/cuffs, crisp Sacred Heart, clean front opening with no kilt, continuous red cape, `camomale` across all 5 visual LODs, PR 79 hem weights applied. Updated store previews in `media/jesus-tunic/one-piece-robe/male_export_{front,side,back,chest,heart}.png` (previous previews backed up to `refs/backup/before-refit-c79/`). Redundant `mend31` workers (`male` and `male-c`) stopped. `male-alt` now running final `<=4` bones/vertex audit on male `.p3d`, checking texture/material consistency against female final `CD4B1A92`, and pushing both finished one-piece robe `.p3d`s to `https://github.com/KeybroAU/KeybrosCustomClothing` `main` as `KeybroAU`. No pack.

26 Dec 2026, 6:55 PM Brisbane: **Female one-piece robe FINAL (`robe_onepiece_f_final_c79_weights.p3d`) complete.** File `internal/female-robe-saved/robe_onepiece_f_final_c79_weights.p3d`, SHA-256 `CD4B1A92158A3F72B461A1B88182BCB5441FC9A3AE91824D10E6016B0E07AE7D`, 25,109,306 bytes, exported 6:53 PM Brisbane. Retied directly from `robe_onepiece_f_armpit_clean_c79_c.p3d` (`C3076F61...`, untouched) via `py3d` using exact PR #79 (`f75e822`) height bands and `left = +X` side split against `WinterMilitaryCoat_f.p3d`: 4,738 lower hem/skirt verts retied, 2,067 upper `>4`-bone/unnormalized verts capped (`max_bones/v = 4`, `gt4 = 0`, `unnorm = 0` across all 5 visual LODs), 908/908 ankle hem verts on leg+foot with 0 upleg/pelvis, exact geometry/UV/Sacred Heart/material match to `c79_c`, re-import verified with 0 leaks. Male robe still in progress across 3 workers (`male` & `male-c` on `mend31`; `male-alt` refitting passed 5-LOD female `c79_c` to male proportions/weights). No pack.

26 Dec 2026, 6:48 PM Brisbane: **Female one-piece robe mesh PASSED visual & geometry check.** File `internal/female-robe-saved/robe_onepiece_f_armpit_clean_c79_c.p3d`, SHA-256 `C3076F61753EF60661A24F6EE9498F4CC6E81E347EB75D90CEEF5092748836D9`, 24,841,543 bytes, exported 6:44 PM Brisbane. Built from `smooth_close` (untouched). Both armpits cleanly closed with zero leaks (`AUDIT_COARSE_LEAKS=0`, `AUDIT_FINE_C1_LEAKS=0`, `AUDIT_STRAP_POKES=0`), all 5 visual LODs intact, Sacred Heart UVs 100% preserved, front opening clear, draped red cape continuous, no kilt. Updated store previews in `media/jesus-tunic/one-piece-robe/female_export_{front,side,back,chest}.png` (previous previews backed up to `refs/backup/before-c79/`). Redundant female worker (`female-alt`) stopped. Female worker (`female-c`) now checking/retying safe non-crash hem bone weights matching PR 79. Male robe still in progress across 3 parallel approaches (`male` and `male-c` repairing `mend31`; `male-alt` refitting passed 5-LOD female `c79` to male DayZ proportions and bone weights). No pack.

26 Dec 2026, 2:25 PM Brisbane: Harri asked to use as many workers as required. Six mesh workers now share DESKTOP-9A5BBKB. New folders: onepiece-robe-blender-female-c from smooth_close, and onepiece-robe-blender-male-c from mend31. Workers must stay in their own folders and must not stop Blender they did not start. No mesh has passed. No pack.

26 Dec 2026, 2:10 PM Brisbane: Clothing copy pushed to https://github.com/KeybroAU/KeybrosCustomClothing main as KeybroAU, commit c74c41928cb660117458a52b2f7829cdfc17b664. aotearoa-WIP was not changed. One-piece robe was copied and is still unfinished. Female alt save robe_onepiece_f_armpit_reconnect_alt.p3d SHA 441AB85F still has open armpits.

26 Dec 2026, 2:05 PM Brisbane: Git is installed on DESKTOP-9A5BBKB as KeybroAU. A push from the cloud VM would be attributed to Cursor, so clothing pushes to KeybrosCustomClothing must go from the PC as KeybroAU. Harri asked for custom clothing to live on that new repo rather than the WIP repo. The clothing folder list is still being checked. No clothing push yet.

26 Dec 2026, 2:01 PM Brisbane: Harri said the PC is running. DESKTOP-9A5BBKB reconnected. Mesh workers were told to save the newest candidates, without overwriting female smooth_close or male mend31, then continue the armpit and male repairs. No pack.

25 Dec 2026, 7:18 PM Brisbane: Harri said save. DESKTOP-9A5BBKB is offline, so the newest robe candidates were not copied. Store still holds only the earlier best meshes: female smooth_close A25E37C8 and male mend31 B8FFEF32. Female alternate and primary male workers errored. Reconnect the PC before the save can finish. No pack.

25 Dec 2026, 7:04 PM Brisbane: Harri asked to merge what was completed. Merged PR 68 KiwiKai Shapes, PR 79 robe hem bone weights, and PR 73 Jesus t-shirt. Not packed. PR 77 open robe front was not merged: it conflicts with main and still has the crash weights that PR 79 replaced. The one-piece robe is still unfinished and was not merged again.

25 Dec 2026, 6:44 PM Brisbane: primary male worker was idle after the mend134 fail and was resumed from mend31. Female primary worker said a smooth-bridge LOD0 kept the heart UVs and front opening, but side and back still showed protruding flaps, and it was continuing from a contour-skin candidate. Female alternate and male alternate workers were still running. No mesh has passed. No pack.

25 Dec 2026, 4:36 PM Brisbane: primary male worker judged mend134 and it failed. File `robe_onepiece_m_drape_mend134_preview.p3d`, SHA-256 `87AEA2CA2D1916D081D7229AE6FB9AFB7970AB49AD4CCFA185C5C6942BE0BF33`, 20,594,326 bytes. Back cape and Sacred Heart held. Both armpits still showed red, the lip under the heart was a torn shelf, opening edges were shredded, and the sleeve junction still had torn flaps. Not promoted. Store male_export previews were not overwritten. Next male repair stays on mend31. mend130 also failed earlier. All four mesh workers were still running. No pack.

25 Dec 2026, 3:58 PM Brisbane: primary male worker judged mend124 and it failed. File `C:\Users\harri\AppData\Local\Temp\onepiece-robe-blender-male\robe_onepiece_m_drape_mend124_preview.p3d`, SHA-256 `85DB6BF080965CE693060498A98EAA0DD7D03AFEDA107365379B2E18CE1B43AC`, 23,531,432 bytes. Back cape passed. Front, side, chest, and heart failed: shredded sleeve, open armpits, toothed lip, torn opening edges. Gray panel was gone. Store male_export previews were not overwritten. mend31 remains the most intact male base. Male repair was sent back. Female workers and the alternate male worker were still running. No pack.

25 Dec 2026, 3:14 PM Brisbane: Harri asked to push harder and allow more workers. Four mesh workers now share DESKTOP-9A5BBKB. Primary female and male workers keep their own temp folders. Alternate female work is in onepiece-robe-blender-female-alt from smooth_close. Alternate male work is in onepiece-robe-blender-male-alt from mend31. Workers must not stop Blender they did not start, and must not overwrite each other's files. No mesh has passed yet.

25 Dec 2026, 3:08 PM Brisbane: Harri asked for a status report. DESKTOP-9A5BBKB is connected and idle. Both mesh workers had stopped mid-repair with no accepted mesh. Store female_export and male_export previews are still the 24 Dec rejected copies. Saved best meshes are unchanged: female smooth_close A25E37C8, male mend31 B8FFEF32. Female rim-close still left both armpits open. Male mend113 and mend114 failed culled views; the last recorded male step started mend115, with no passing render reported. Mesh work was resumed. Do not pack unless Harri asks.

25 Dec 2026, 7:46 AM Brisbane: Harri said back to work. The saved meshes are still the unfinished set from last night. Female base is `internal/female-robe-saved/robe_onepiece_f_smooth_close.p3d` SHA-256 `A25E37C8C6AF1D2C67F35A4D5AE23166484D51738AA401981096F10104E78782` (armpits still torn). Male base is `internal/male-robe-saved/robe_onepiece_m_drape_mend31_preview.p3d` SHA-256 `B8FFEF320D8524FD12E5311D992D4FE53075F37BEE653B3D87468610D81CB198` (visual LOD only; sleeve, armpits, lip, gray front panel). Blender scripts and the live temp folders live only on the Windows PC. At 7:46 AM no personal self-hosted worker was connected. At 7:47 AM the PC worker reconnected and mesh work resumed from these saved copies: female armpits, then male sleeve, armpits, lip, gray panel, and missing LODs. Do not pack unless Harri asks.

Harri asked for a one-piece robe shirt from the standing reference: cream shirt, Sacred Heart, red cape over the shoulders, long at the back and sides. Sombrero and kilt stay finished and unchanged. The robe must not include the kilt, tartan, or sporran.

9:00 PM Brisbane save. Nothing packed, signed, pushed, published, or merged. Hem weights are not retied. Store `male_export_*` and `female_export_*` previews were left as the earlier rejected copies.

Female best mesh: `internal/female-robe-saved/robe_onepiece_f_smooth_close.p3d`, SHA-256 `A25E37C8C6AF1D2C67F35A4D5AE23166484D51738AA401981096F10104E78782`, 24,553,149 bytes. Cloth is smooth, the Sacred Heart matches the approved stamp, and the front opening is clear. Left and right armpits are still jagged strips with the red cape showing. The live `robe_onepiece_f.p3d` is still the rejected 7:50 PM export, SHA-256 `0B0ECFE7C42A01A8AE2C2BC6239951FEF21BAF45BB12F7F39272D56F88E25728`. Report: `internal/female-robe-sacred-heart.md`.

Male best mesh saved at 9:01 PM Brisbane: `internal/male-robe-saved/robe_onepiece_m_drape_mend31_preview.p3d`, SHA-256 `B8FFEF320D8524FD12E5311D992D4FE53075F37BEE653B3D87468610D81CB198`, 32,916,948 bytes. Renders are `internal/male-robe-saved/mend31_{front,side,back,chest,heart}.png`. Visual check of those renders: the back cape reads as continuous red cloth, the Sacred Heart is readable, and there is no kilt. The cream is faceted, the side sleeve is torn open, both armpits show red holes, the lip under the heart is jagged, and the front opening shows a flat gray interior panel. This mesh is not accepted. Report: `internal/male-robe-sacred-heart.md`.

PR https://github.com/KeybroAU/aotearoa-WIP/pull/78 was merged at 9:13 PM Brisbane so the work can continue tomorrow. Commit `3a75eb1e56f8151273f79b3e3d2c2320db1a010e` stored the unfinished female mesh A25E37C8 as `MerkGodTunicTest/data/robe_onepiece_f.p3d`, the unfinished male mesh B8FFEF32 as `MerkGodTunicTest/data/robe_onepiece_m.p3d`, and the current robe textures. Ground mesh was left unchanged. Not packed, signed, or published. Spawn class `MerkGod_JesusOnePieceRobe`. Mesh work on this PC stops when the machine is turned off. The saved male mesh has only the visual LOD. Preview renders were not regenerated for the merge. Tomorrow: close female armpits, then male sleeve, armpits, lip, gray front panel, and the missing male LODs, then retie hem weights. Saved copies remain in `internal/female-robe-saved/` and `internal/male-robe-saved/`.

Earlier one-piece notes from 5:37 PM Brisbane follow. They are history, not the current mesh state.

24 Dec 12:36 PM Brisbane: front is cut open below the Sacred Heart so a worn kilt can show. No kilt mesh on the robe. Latest male export is `C:\Users\harri\AppData\Local\Temp\onepiece-robe-blender-male\robe_onepiece_m.p3d`, SHA-256 `6081E0C48178A3E64D5472F859A6755813F561592AAA9922F9397BC205FA14C8`, 27,710,004 bytes, exported 3:46:54 PM Brisbane. Front opening is clear and the heart is whole, but the male back and side still show a shredded faceted red cape, so that mesh is being fixed again. Latest female export is `C:\Users\harri\AppData\Local\Temp\onepiece-robe-blender-female\robe_onepiece_f.p3d`, SHA-256 `9E1C9C61D929A23EA4E3A6EE1A071523F96756934E81EA885997F7CB2446F0CE`, 24,090,696 bytes, exported 12:33:30 PM Brisbane. Female opening is clear from below the chest through the hem. Heart UVs were restamped onto the cream chest. Harri asked to fix the heart and rebuild the image if needed. A rebuilt transparent heart is at `media/jesus-tunic/one-piece-robe/sacred-heart.png` and stamped on both `robe_onepiece_co.png` and `robe_onepiece_blood_co.png`. The chest heart reads whole, with flames, thorns, and rays, and no cross, matching the standing reference. Harri said the heart looks good and asked to make the full robe look as realistic as possible. Photoreal cream, cape, and blood textures were copied to the store at 4:12 PM Brisbane. Heart pixels stayed unchanged. Blood stayed dark red and off the cape. Female front and back read as woven linen and red wool, but the chest still has pale mottling and the side hood weave is stretched. Male photoreal renders still show the broken cape and chest gap. Those fixes are in progress. Blood is dark red on the cream. The 4:07 PM male previews are in `media/jesus-tunic/one-piece-robe/male_export_*.png`. Female hood and sleeve UVs were changed at 4:24:38 PM Brisbane. Latest female export SHA-256 `615B5A6D249FA459C8CF9DE4028890E047FCC6A8D611D20E13DB359C7146D690`, 24,096,108 bytes. Side weave is less stretched, but `female_export_front.png` shows a washed, distorted Sacred Heart. At 4:50 PM Brisbane the female worker had re-rendered with the current store texture and said the heart matches the approved stamp, while the sleeve cuff and hood join still show gaps. That re-render is not copied to the store yet. At 4:56 PM Brisbane the chest mottling cleanup finished on female mesh 9E1C9C61. The pale chest blotches are gone on heart_f_front.png, and the heart and cape pixels stayed unchanged. The live female export at 4:55 PM, SHA-256 2948728A9DFEBE7F4BCA39041E278B0081DCD63917B55BF0DF7E74B58D6066DB, still shows a washed, distorted heart. At 5:37:30 PM Brisbane the male mesh was exported again, SHA-256 70C24542B4B5A588BFB268552244C81D3D7271E831677160BE21D202BF8FFD0D, 33,990,864 bytes. The store previews still show a flat torn cape, holes in the cream sleeves, and a jagged cream lip under the heart, so that mesh was sent back. An earlier 5 to 6 PM Brisbane finish is no longer realistic. Previous good female SHA was `9E1C9C61D929A23EA4E3A6EE1A071523F96756934E81EA885997F7CB2446F0CE`. Hem weights on the new meshes are not retied yet. Nothing packed, merged, signed, or published.

PR https://github.com/KeybroAU/aotearoa-WIP/pull/78 is open on `cursor/one-piece-robe-c58f`. Latest pushed commit is `59103e0`. Not merged, packed, signed, or published. Spawn class `MerkGod_JesusOnePieceRobe`.

`59103e0` keeps the cream front, a readable heart, cream sides and back, and a woven cloth. It still misses the reference: the red over the shoulders is flat rectangular slabs, the side has a detached red strip, and the back red is a straight rectangular panel. Sent back to smooth the cape. Previews: `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/one-piece-robe/`.

Earlier handover text below is from the coat-robe work and is out of date on PR 75, which later merged.

Robe preview renders are on main under `MerkGodTunicTest/previews/` (PR https://github.com/KeybroAU/aotearoa-WIP/pull/76, merge `1713e06da9aa61c163cb8bcc54d97ae41dda89ad`). MerkGodTunicTest is packed, Keybro-signed, published at https://steamcommunity.com/sharedfiles/filedetails/?id=3861587819, and added to the aotearoav2 test server mod list. The test server was not running. CE types are not registered in the mission. Details: robe-workshop-handover.md.

## Current state

Harri asked to add the blood stains to the tunics as separate p3ds. The three clean cream robes with the red stole and Sacred Heart stay. Blood-stained versions are separate p3d files and spawn classes for winter, kameez, and lab, covering male, female, and ground.

Blood stains come from the Jesus tunic art: `layers-flat/tunic-body.png` for the body and `layers-flat/tunic-sleeve-right.png` for the sleeves. The red stole and Sacred Heart stay on the blood skins.

Vanilla `P:\` files were not overwritten. Clean robe p3ds and clean skins were not rewritten.

Local branch `cursor/jesus-robe-coats-f2e9` in `C:\Users\harri\aotearoa-WIP` has commits `e39e476` (stole) and `e9ec52f` (blood). Push from this PC hung on the GitHub credential prompt, so the push did not finish. The updated addon is copied to the Project store at `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/MerkGodTunic/`.

PR https://github.com/KeybroAU/aotearoa-WIP/pull/75 is the robes PR. It is still open and unmerged. Its GitHub head is still `53daad9` because the push failed. Do not merge it unless Harri asks.

PR https://github.com/KeybroAU/aotearoa-WIP/pull/73 was left unchanged. Not merged.

## Clean spawn classes

Load `@MerkGodTunic`. Kameez needs `DZ_Characters_Nasdara_Tops`.

| Spawn class | Parent | Ground | Male | Female | Texture |
|---|---|---|---|---|---|
| `MerkGod_JesusRobeWinter` | `WinterMilitaryCoat_ColorBase` | `MerkGodTunic\data\robe_winter_g.p3d` | `MerkGodTunic\data\robe_winter_m.p3d` | `MerkGodTunic\data\robe_winter_f.p3d` | `MerkGodTunic\data\robe_winter_co.paa` |
| `MerkGod_JesusRobeKameez` | `KameezShirt_ColorBase` | `MerkGodTunic\data\robe_kameez_g.p3d` | `MerkGodTunic\data\robe_kameez_m.p3d` | `MerkGodTunic\data\robe_kameez_f.p3d` | `MerkGodTunic\data\robe_kameez_co.paa` |
| `MerkGod_JesusRobeLab` | `LabCoat` | `MerkGodTunic\data\robe_lab_g.p3d` | `MerkGodTunic\data\robe_lab_m.p3d` | `MerkGodTunic\data\robe_lab_f.p3d` | `MerkGodTunic\data\robe_lab_co.paa` |

## Blood spawn classes

| Spawn class | Parent | Ground | Male | Female | Texture |
|---|---|---|---|---|---|
| `MerkGod_JesusRobeWinterBlood` | `WinterMilitaryCoat_ColorBase` | `MerkGodTunic\data\robe_winter_blood_g.p3d` | `MerkGodTunic\data\robe_winter_blood_m.p3d` | `MerkGodTunic\data\robe_winter_blood_f.p3d` | `MerkGodTunic\data\robe_winter_blood_co.paa` |
| `MerkGod_JesusRobeKameezBlood` | `KameezShirt_ColorBase` | `MerkGodTunic\data\robe_kameez_blood_g.p3d` | `MerkGodTunic\data\robe_kameez_blood_m.p3d` | `MerkGodTunic\data\robe_kameez_blood_f.p3d` | `MerkGodTunic\data\robe_kameez_blood_co.paa` |
| `MerkGod_JesusRobeLabBlood` | `LabCoat` | `MerkGodTunic\data\robe_lab_blood_g.p3d` | `MerkGodTunic\data\robe_lab_blood_m.p3d` | `MerkGodTunic\data\robe_lab_blood_f.p3d` | `MerkGodTunic\data\robe_lab_blood_co.paa` |

Blood p3ds are copies of the clean robe meshes. Only the robe skin path was rewritten. Kameez underwear and personality textures stay on the blood kameez models. `model.cfg` has matching blood model classes.

## Previews

Clean stole renders stay in `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/`.

Blood renders and skins:

- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/winter_blood_front.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/winter_blood_front_f.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/winter_blood_back.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/kameez_blood_front.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/kameez_blood_front_f.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/kameez_blood_back.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/lab_blood_front.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/lab_blood_front_f.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/lab_blood_back.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/robe_winter_blood_co.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/robe_kameez_blood_co.png`
- `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/jesus-tunic/robes/robe_lab_blood_co.png`

## What was done

The stole pass painted the red stole onto all three clean skins and kept the Sacred Heart.

This pass baked separate blood skins from the tunic stains, copied each clean p3d to a blood p3d, and added the three blood spawn classes. Ground models use the same blood skin as the worn models.

On the kameez, a side edge of the front stole can still show from the back because a few side faces share the front UV.

## Wear test still needed

DayZ was not launched. Check in game:

- Male and female wear of all six classes
- Clean robes still cream, with the red stole and Sacred Heart
- Blood robes show the tunic stains, and still keep the red stole and Sacred Heart
- Ankle hem while standing, walking, and crouching
- Sleeve width and hand clipping
- Kameez side edge of the stole from the back
- Ground / inventory models and pickup
- Kameez personality skin at the neck and wrists

Do not merge PR #73 or PR #75 unless Harri asks.