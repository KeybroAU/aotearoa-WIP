# MerkGod kilt handover

Updated 2026-12-23 4:53 PM Brisbane. Update this file whenever a new kilt fact is confirmed.

## Current state

PR https://github.com/KeybroAU/aotearoa-WIP/pull/71 is merged. Merge commit on main: `7b2ab0af78cd05a7c70085ce9f125b6bbe6e8f73`. Merged 2:20 PM Brisbane.

On main now:
- `MerkGod/data/Skirt_Kilt_M.p3d` is the checked male upload (SHA-256 `7c89910ef2cd4a1d8480ef7fb0e27dd82beab1e2375188e50b76e8cd33374d75`).
- `MerkGod/data/Skirt_Kilt_F.p3d` is the checked female upload (SHA-256 `493b8bd497a78db1c62ccaf9f440fa4dfdbf3c642b0e5c7f24ea180381401646`).
- Worn `model.cfg` sections are `camoMale`/`personality` and `camoFemale`/`personality`.
- Workflow `.github/workflows/merkgod-worn-kilt.yml` runs on pull requests and pushes to main. Checker: `.github/scripts/check_merkgod_worn_kilt.py`.
- PR check passed: https://github.com/KeybroAU/aotearoa-WIP/actions/runs/51245745036
- Main push check passed: https://github.com/KeybroAU/aotearoa-WIP/actions/runs/51245955321

Cloth on every visual LOD and View Pilot uses `MerkGod\data\Kilt_Texture.paa` and `dz\characters\pants\data\skirt.rvmat`. Legs use the skin colour and `hhl_dummy_skin_material.rvmat`. Male cloth is `camomale`, female cloth is `camofemale`, legs are `personality`.

Still open, not in that merge:
- Bone selections are still PascalCase. `DayzTemporarySkeleton` lists lowercase. Last wear test still placed the kilt.
- `MerkGod/data/README.md` still says worn sections are `zbytek`.
- Ground `Skirt_Kilt.p3d` was still a worn body on the 21 Dec copy. The 23 Dec wear shots show a dropped kilt on the grass, too blurred to judge that model.
- Male merged mesh was wear-tested in standing inventory shots on 23 Dec. Cloth shows the red tartan, legs below the hem are player skin, and the kilt sits on the hips from the front and back. At 4:53 PM Brisbane Harri confirmed it is working. Walking, crouching, and the female mesh were not in those shots.

## What we learned

- Select by Material is not in the Structure menu. Alt+T, Ctrl+left-click a texture or material, Ctrl+I to invert.
- Saved cloth texture must match the repo file exactly: `MerkGod\data\Kilt_Texture.paa`.
- Worn `model.cfg` sections must list `personality` when the legs are in the mesh.
- The repo had no GitHub Actions until this check. The worn-kilt check fails if the texture path, skirt material, skin material, camo/personality split, `autocenter=0`, or worn `model.cfg` sections are wrong. The same check passed again on the main push after merge.
- 23 Dec male inventory wear shots: tartan cloth, skin legs, hip placement, front sporran visible. Back waist shows the white shirt between the backpack and the kilt. A dropped kilt is in vicinity; the ground model is still unjudged from those shots.

## Next step

Harri confirmed the male wear test works. Female wear, walking, and a close shot of the dropped kilt are still unchecked. Ground mesh, bone case, and the README `zbytek` note are still open.
