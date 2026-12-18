# Jesus outfit → DayZ clothing p3d (rundown)

Practical path for Harri’s stack: **Object Builder 2.3 (DayZ)**, **ImageToPAA / TexView2**, **AddonBuilder** (or PboProject), pack layout like **KeybrosKiwiClothing**.

Layer PNGs: `media/clothing-layers/jesus-outfit/layers/`  
Refs / LAYER-NOTES: `media/clothing-layers/jesus-outfit/refs/`

---

## 0. Two ways to ship (pick per piece)

| Approach | When | Effort |
|----------|------|--------|
| **A — Reskin vanilla** | Shape already exists (tee ≈ tunic, hoodie ≈ robe volume, pants ≈ kilt silhouette, beanie/hat ≈ rough headgear) | Config + `_co.paa` only — what KeybrosKiwiClothing does today |
| **B — Custom / edited p3d** | Unique silhouettes: **sombrero**, **sporran**, full **robe/cape**, true **kilt** pleats | Clone closest vanilla MLOD → edit in Object Builder → new model path in config |

**Suggested mapping for this outfit**

| Piece | Closest vanilla start | Notes |
|-------|----------------------|--------|
| Tunic + Sacred Heart | `TShirt` / `Tshirt_ColorBase` | Bake emblem onto chest UV; or separate decal selection |
| Red robe / cape | `Hoodie` or long coat / raincoat MLOD | Cape often needs extra flaps + bone weights |
| Kilt | `Pants` / cargo pants MLOD | Retopo/shorten legs; plaid on thigh islands |
| Belt | Part of pants/tee waist, or small attachment | Buckle can be a separate selection |
| Sporran | New small p3d **or** vest/attachment proxy | Hang from belt memory point |
| Sombrero | `CowboyHat` / wide brim headgear MLOD | Own headgear slot |
| Sunglasses | `SportGlasses` / eyewear MLOD | Optional; thin geo |

---

## 1. Prepare textures (PNG → PAA)

1. Open vanilla clothing `_co.paa` in **TexView2** → export PNG (power-of-two, usually **1024** or **2048**).
2. In **GIMP**: vanilla UV as bottom layer; place Jesus outfit layer PNGs on chest / sleeves / thighs / brim islands (Cubic/NoHalo). Soft-erase outside UV.
3. Keep fabric photoreal (weave, folds, wear). Sacred Heart = chest decal on tunic UV (or its own `hiddenSelections` if you split materials).
4. Export merged diffuse PNG → convert with **ImageToPAA**:
   - Diffuse: `*_co.paa`
   - Optional later: `_nohq` (normals), `_smdi` (spec/metal/gloss), matching `.rvmat`
5. Drop PAAs into the mod data folder, e.g.  
   `P:\KeybrosKiwiClothing\data\`  
   Example names: `tunic_jesus_co.paa`, `robe_jesus_co.paa`, `kilt_jesus_co.paa`, `sombrero_jesus_co.paa`, `sporran_jesus_co.paa`, `belt_jesus_co.paa`

**KeybrosKiwiClothing convention:** texture paths in config are  
`KeybrosKiwiClothing\data\<file>.paa` — prefix must match `$PBOPREFIX$`.

---

## 2. UV / layout approach

- **Reskins:** Stay on vanilla UV islands (see store UV refs under `media/kiwiana-clothing/uv/` when present; tee ref preference: `tshirt_vanilla_co_ref`).
- **Custom geo:** Unwrap in Object Builder / Blender → keep islands packed, consistent texel density, seams in armpits/side seams/hat brim underside.
- Paint **front** (Sacred Heart, sporran) on front islands only; don’t stretch side UVs across the emblem.
- Plaid: use a repeating tartan tile on kilt islands so pleats don’t warp the pattern badly.

---

## 3. Object Builder workflow (custom / edited clothing)

1. Mount **P:** (DayZ Tools work drive). Unpack / use vanilla characters clothing MLODs from `P:\DZ\characters\...` (tops, pants, headgear, glasses).
2. **File → Open** closest MLOD → **Save As** under your mod, e.g.  
   `P:\KeybrosKiwiClothing\data\jesus_tunic.p3d` (keep source MLOD editable).
3. Edit geo only as needed: silhouette, thickness, hat brim, kilt length, sporran pouch. Preserve named selections the config expects (`camo`, `camo1`, … — check the parent class).
4. LODs to keep healthy:
   - **Resolution LODs** (visual)
   - **View Geometry** (look-at / actions)
   - **Fire Geometry** (bullets) — closed convex components
   - **Memory** — attachment / proxy points if sporran hangs off belt
5. Assign texture: Faces → texture path to your `_co.paa` (and rvmat if used).
6. **Sharp edges / smoothing** as needed; check winding.
7. Save MLOD; binarize on pack (AddonBuilder) or use Buldozer/Workbench preview if you use it.

---

## 4. Materials / hidden selections

In `config.cpp` (pattern from KeybrosKiwiClothing tees):

```cpp
class Tunic_Jesus: Tshirt_ColorBase
{
    scope = 2;
    displayName = "Jesus Tunic";
    model = "KeybrosKiwiClothing\data\jesus_tunic.p3d"; // omit if pure reskin of parent model
    hiddenSelectionsTextures[] =
    {
        "KeybrosKiwiClothing\data\tunic_jesus_co.paa",
        "KeybrosKiwiClothing\data\tunic_jesus_co.paa",
        "KeybrosKiwiClothing\data\tunic_jesus_co.paa"
    };
};
```

- Reskin-only: inherit parent, **only** override `hiddenSelectionsTextures[]` (and display strings).
- Custom model: set `model = "..."`, keep `hiddenSelections[]` / texture arrays aligned with selections on the p3d.
- Headgear / glasses / pants: same idea off `BeanieHat_ColorBase`, `SportGlasses_ColorBase`, `Pants_ColorBase`, etc.
- `requiredAddons[]`: include `DZ_Characters`, `DZ_Characters_Tops`, `DZ_Characters_Pants`, `DZ_Characters_Headgear` as needed.

---

## 5. model.cfg / skeleton (wearables)

- Clothing that **moves with the character** must use the DayZ character clothing skeleton / bone setup from the vanilla parent (don’t invent a one-bone prop skeleton for a worn tee).
- Prefer **inheriting** the vanilla item’s `model.cfg` AnimClass / skeleton when you only tweak mesh/UVs.
- New attachments (sporran as separate item): can be a simple item skeleton, but if worn on the body use inventory slot + proxy / attachment memory points like other gear.
- If you add bones for a flowing cape, weight-paint carefully and test walk/crouch — broken weights = mesh explode.

---

## 6. Pack & test

1. `$PBOPREFIX$` = `KeybrosKiwiClothing` (or your new addon prefix — stay consistent).
2. `include.txt` whitelist must include `*.cpp`, `$PBOPREFIX$`, and `*.paa` (and `*.p3d` / `*.rvmat` if packing custom models). Missing cpp → textures-only PBO and classes never load.
3. AddonBuilder example (from KeybrosKiwiClothing README):

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@KeybrosKiwiClothing\addons -prefix=KeybrosKiwiClothing -include=<folder>\include.txt -project=P:\
```

4. Copy `mod.cpp` beside `addons` (not inside the PBO).
5. Launch local Diag / server with `@KeybrosKiwiClothing` (or your `@` name). Spawn classes; check:
   - textures load (no pink / missing)
   - slots (head / body / legs / eyewear)
   - animation (no exploding mesh)
   - inventory icon (optional `*_ca` / icon later)

---

## 7. Practical build order for this outfit

1. **Tunic reskin** on vanilla tee + Sacred Heart on chest UV (fast win).  
2. **Kilt** as pants reskin or short pants edit + plaid UV.  
3. **Belt** painted into waist UV or tiny add-on mesh.  
4. **Sombrero** from cowboy/wide hat MLOD + embroidery `_co`.  
5. **Robe** as hoodie/coat edit or layered second top (slot conflicts — plan inventory slots).  
6. **Sporran** as attachment or baked into kilt front.  
7. **Sunglasses** last (optional eyewear class).

Ship pieces as separate classes so players can mix items; don’t force one mega-outfit p3d unless you want a single costume item.
