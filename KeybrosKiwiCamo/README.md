# KeybrosKiwiCamo

Standalone DayZ retexture pack (DevilZ DayZ Retexture Tool export): **19** kiwi-camo items. Pack and edit separately from `KeybrosKiwiClothing` / slot addons.

## Cargo bumps (tune in `config.cpp`)

Only classes that already have vanilla cargo got larger `itemsCargoSize[]` (~2×). Gloves / boots / helmet / masks / plate carrier body stay attachment-only (no invented cargo).

| Class | Vanilla (approx) | This pack |
|---|---|---|
| `KiwiCamo_T_Shirt` | 3×3 (9) | 5×4 (20) |
| `KiwiCamo_Hoodie` | 5×3 (15) | 7×5 (35) |
| `Kiwicamo_Cargo_Pants` | 5×4 (20) | 7×6 (42) |
| `KiwiCamo_Hunting_Jacket` | 6×4 (24) | 8×6 (48) |
| `KiwiCamo_Tactical_Shirt` | 6×4 (24) | 8×6 (48) |
| `KiwiCamo_NBC_Jacket` | 4×3 (12) | 6×5 (30) |
| `KiwiCamo_NBC_Pants` | 4×3 (12) | 6×5 (30) |
| `KiwiCamo_Tortilla` | 7×8 (56) | 9×10 (90) |
| `KiwiCamo_Pouches` | 5×3 (15) | 7×5 (35) each set |

## Double pouches (in this PBO)

One plate carrier takes **two** pouch sets at once:

| Host | Slot | Attachable |
|---|---|---|
| `KiwiCamo_Plate_Carrier` | `VestPouch` | `KiwiCamo_Pouches` / `PlateCarrierPouches` (+ colours) |
| `KiwiCamo_Plate_Carrier` | `VestHolster` | second pouch set (same classes) |

`PlateCarrierPouches` and `KiwiCamo_Pouches` list `VestPouch` + `VestHolster` (Holster via `+=` on the base; camo class lists both explicitly). Trade-off: Holster is pouches *or* pistol holster. No need to load `KeybrosPlateCarrierSlots` for this camo carrier. Pouches are **not** vest cargo — they attach into those slots only.

## Tortilla bag: First Aid Kit only (no pouches)

Vanilla Tortilla already has Chemlight / WalkieTalkie / `Backpack_1` (Tool) / `NBCBag` — no new `CfgSlots`.

| Host | Slot | Attachables |
|---|---|---|
| `KiwiCamo_Tortilla` | `Backpack_1` (already on parent) | `FirstAidKit` **or** a normal tool |

**Why pouches are not on the bag:** plate-pouch meshes are built for `VestPouch` / `VestHolster`. Putting them on `Backpack_1` (Tool) makes them stick out ~90°. `NBCBag` / strap proxies are also wrong without a custom P3D proxy. Dropped pouch-on-bag; keep FAK on Tool.

## Central Economy (`ce/types.xml`)

Mission-side only — not packed into the PBO. All **19** classnames are listed with Military-leaning rates based on vanilla parents (NBC set + ghillie wrap enabled at low rates where vanilla was `nominal` 0).

```
mpmissions\dayzOffline.chernarusplus\keybroskiwicamo_ce\types.xml
```

In `cfgeconomycore.xml` inside `<economycore>`:

```xml
<ce folder="keybroskiwicamo_ce">
    <file name="types.xml" type="types" />
</ce>
```

## Pack as `@KeybrosKiwiCamo`

Textures are expected under `KeybrosKiwiCamo/data/*.paa` (same basenames as in `config.cpp`).

`include.txt` is an AddonBuilder **whitelist**. It must list `*.cpp` and `$PBOPREFIX$` as well as `*.paa` — otherwise the PBO packs textures only and classes never load.

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@KeybrosKiwiCamo\addons -prefix=KeybrosKiwiCamo -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@KeybrosKiwiCamo\mod.cpp` (beside `addons`, not inside the PBO).

PBO **prefix** must stay `KeybrosKiwiCamo` (matches `hiddenSelectionsTextures` and `$PBOPREFIX$`).

## Classnames (19)

| Class | Parent | Texture (`data\…`) |
|---|---|---|
| `KiwiCamo_Mich2001` | `Mich2001Helmet` | `KiwiCamo_Mich2001_co.paa` |
| `KiwiCamo_Tortilla` | `TortillaBag_Desert` | `KiwiCamo_Tortilla_co.paa` |
| `KiwiCamo_Balaclava` | `BalaclavaMask_BDU` | `KiwiCamo_Balaclava_co.paa` |
| `Kiwicamo_Cargo_Pants` | `CargoPants_Black` | `Kiwicamo_Cargo_Pants_co.paa` |
| `KiwiCamo_Hunting_Jacket` | `HuntingJacket_Brown` | `KiwiCamo_Hunting_Jacket_co.paa` |
| `KiwiCamo_Plate_Carrier` | `PlateCarrierVest_Green` | `KiwiCamo_Plate_Carrier_co.paa` |
| `KiwiCamo_Pouches` | `PlateCarrierPouches_Winter` | `KiwiCamo_Pouches_co.paa` |
| `KiwiCamo_Tactical_Shirt` | `TacticalShirt_Olive` | `KiwiCamo_Tactical_Shirt_co.paa` |
| `KiwiCamo_T_Shirt` | `TShirt_Black` | `KiwiCamo_T_Shirt_co.paa` |
| `KiwiCamo_Hoodie` | `Hoodie_Brown` | `KiwiCamo_Hoodie_co.paa` |
| `KiwiCamo_NBC_Jacket` | `NBCJacketWhite` | `KiwiCamo_NBC_Jacket_co.paa` |
| `KiwiCamo_NBC_Pants` | `NBCPantsWhite` | `KiwiCamo_NBC_Pants_co.paa` |
| `KiwiCamo_NBC_Gloves` | `NBCGlovesGray` | `KiwiCamo_NBC_Gloves_co.paa` |
| `KiwiCamo_NBC_Boots` | `NBCBootsWhite` | `KiwiCamo_NBC_Boots_co.paa` |
| `KiwiCamo_NBC_Hood` | `NBCHoodWhite` | `KiwiCamo_NBC_Hood_co.paa` |
| `KiwiCamo_Gas_Mask` | `GP5GasMask` | `KiwiCamo_Gas_Mask_co.paa` |
| `KiwiCamo_Ghillie_Wrap` | `GhillieAtt_Tan` | `KiwiCamo_Ghillie_Wrap_co.paa` |
| `KiwiCamo_Tactical_Gloves` | `TacticalGloves_Black` | `KiwiCamo_Tactical_Gloves_co.paa` |
| `KiwiCamo_M4A1` | `M4A1` | `KiwiCamo_M4A1_co.paa` |

Drop ImageToPAA outputs into `data\` using those exact names before packing. See `data/README.md`.
