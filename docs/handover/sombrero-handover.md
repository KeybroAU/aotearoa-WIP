# MerkGod sombrero handover

Updated 2026-12-23 8:58 PM Brisbane.

Preview renders for the UV fix are on main under `MerkGodSombrero/previews/` (PR https://github.com/KeybroAU/aotearoa-WIP/pull/76, merge `1713e06da9aa61c163cb8bcc54d97ae41dda89ad`).

## Current state

PR https://github.com/KeybroAU/aotearoa-WIP/pull/72 is merged. Merge commit on main: `9b4156c5fcc9d6dedb61f4cd78eb29b2af2c8f14`.

Harri then sent wear shots of `MerkGod Wide Sombrero` and said the size is good but the skin layout is wrong. The wide brim was kept. Only UVs on `MerkGodSombrero/data/Sombrero.p3d` and `MerkGodSombrero/data/Sombrero_g.p3d` were remapped onto the existing `sombrero_merkgod_co` atlas.

Local branch: `cursor/sombrero-brim-uv-layout-d172`
Local commit: `288e9b95f552a2538654ca365e7161a416e60026` (`Fix wide sombrero brim texture layout`)

PR https://github.com/KeybroAU/aotearoa-WIP/pull/74 is merged. Merge commit on main: `afc1653e1f8ce26f347deb78331f56d741cb4cf9`. Merged 8:41 PM Brisbane. The fixed meshes are `MerkGodSombrero/data/Sombrero.p3d` SHA-256 `19280F64BC88E7CCAA7F6CC3A2368C21ABBC8391E599EDD4342E326FD83B5D02` and `Sombrero_g.p3d` SHA-256 `31632D1BE3940B16CC3E66EAF15542BEEF93C42B912961B3FF8A94BF36F153A5`. The wear test of the fixed layout is still open.

On main now, folder `MerkGodSombrero/`:

- Worn MLOD: `MerkGodSombrero/data/Sombrero.p3d`
- Ground MLOD: `MerkGodSombrero/data/Sombrero_g.p3d`
- `model.cfg` with `DayzTemporarySkeleton` on the worn mesh
- Texture: `MerkGodSombrero/data/sombrero_merkgod_co.paa` (PNG source beside it, not packed)
- Spawn class: `MerkGod_SombreroWide` on `CowboyHat_ColorBase`
- Ground `model=` is `Sombrero_g.p3d`. Male and female `ClothingTypes` both use `Sombrero.p3d`.

Original MerkGod sombrero files are unchanged. `MerkGod_Sombrero` still uses the vanilla cowboy-hat mesh.

## Cause

PR #72 widened and flattened the cowboy-hat brim and kept the cowboy UVs. Those UVs were painted for the rolled cowboy brim. On the wide flat sombrero:

- The physically upper brim sampled the black underside felt and the crown-side crescent.
- The physically lower brim sampled the decorative top fan island.

Harri's wear shots match that: brim top is black felt with a gold rope, and looking under the brim shows the fan art, red/green ring, and gold scallops. Crown sides already used the sombrero crescent (fans and gold band) and were left in place, except a few crown-to-brim faces that sampled atlas background grey.

## What changed

- Vertex positions are unchanged. Worn brim radius stays about 0.335 m. Ground brim radius stays about 0.338 m.
- Upper brim faces on every visual LOD are planar-mapped onto the top fan island of `sombrero_merkgod_co.png`.
- Lower brim faces are mapped onto a solid dark-felt patch of the same atlas, because the underside island is an incomplete disk and a full polar wrap left gaps.
- Crown side UVs that already sat on painted crescent art were kept.
- Original `MerkGod_Sombrero` was not edited.

Preview stills: `/cursor/stores/bc-c4db33bf-33f8-4084-b78f-d5357c9288eb/media/sombrero/`

- Before: `layout-before-worn-front.png`, `layout-before-worn-top.png`, `layout-before-worn-under.png`, `layout-before-worn-threeq.png`
- After: `layout-after-worn-front.png`, `layout-after-worn-top.png`, `layout-after-worn-under.png`, `layout-after-worn-threeq.png`, `layout-after-worn-side.png`
- Ground after: `layout-after-ground-front.png`, `layout-after-ground-top.png`, `layout-after-ground-under.png`, `layout-after-ground-threeq.png`
- Orthographic bakes: `layout-after-bake-top.png`, `layout-after-bake-under.png`
- Harri's wear shots: `media/sombrero/wear/`

## How to test

After the branch is pushed and packed as `@MerkGodSombrero`, spawn `MerkGod_SombreroWide`.

Harri should check:

1. Headgear slot on male and female survivors
2. Brim is still the wide size already approved
3. From above, the brim shows the fan art, red/green ring, and gold scalloped edge
4. From below, the brim is dark felt, not the fan art
5. Crown sides still show the fan embroidery and gold band
6. Dropped / inventory hat matches the worn layout
7. Hat sits on the head, and the wide brim does not clip the head, hair, backpack, or shoulders

DayZ was not launched for this UV pass. The stills are software renders of the MLOD UVs.

## Notes

- Worn Geometry LOD is still empty, same as the upload. Ground Geometry faces still have no penetration material, same as before this UV edit.
- Faces still point at vanilla `cowboyhat.rvmat`; config `hiddenSelectionsTextures[]` applies the sombrero `_co`.
- Existing `MerkGod_Sombrero` still uses the vanilla cowboy-hat mesh.
- `_packed/` is untracked local pack output and was not committed.
