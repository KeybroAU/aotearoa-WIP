# MerkGod

DayZ clothing pack for Harri’s **MerkGod** Jesus outfit. Separate from [KeybrosKiwiClothing](../KeybrosKiwiClothing).

Layout matches sibling Keybros mods: `$PBOPREFIX$`, `config.cpp`, `mod.cpp`, textures in `data\`, CE stubs in `ce\` (not packed).

Texture basenames match Harri’s MerkGod `Desktop\data` GIMP PAA drop. Drop / convert those `.paa` files into `MerkGod\data\` before packing.

## Classes

| Class | Vanilla parent | Texture (`MerkGod\data\…`) | Notes |
|---|---|---|---|
| `Tshirt_TunicBlood` | `Tshirt_ColorBase` | `tshirt_TunicBlood.paa` | Blood tunic; `itemSize {4,2}` (+1 vs tee `{3,2}`) |
| `Tshirt_TunicBloodheart` | `Tshirt_ColorBase` | `tshirt_TunicBloodheart.paa` | Blood + Sacred Heart; `itemSize {4,2}` |
| `Tshirt_black_ZEN` | `Tshirt_ColorBase` | `tshirt_black_ZEN.paa` | Zen black; `itemSize {4,2}` |
| `Tshirt_ZenBlack` | `Tshirt_ColorBase` | `tshirt_ZenBlack.paa` | Zenarchist black; `itemSize {4,2}` |
| `Skirt_Kilt` | `Skirt_ColorBase` | `Kilt_Texture.paa` | Ground `Skirt_Kilt.p3d`; worn `Skirt_Kilt_M.p3d` / `Skirt_Kilt_F.p3d` via `ClothingTypes`; `itemSize {4,2}` |
| `MerkGod_Sombrero` | `CowboyHat_ColorBase` | `sombrero_merkgod_co.paa` | Vanilla cowboy-hat UV / class |

Kilt ground model: `MerkGod\data\Skirt_Kilt.p3d`. On-body meshes must be set in `ClothingTypes` (male/female) — inheriting vanilla `Skirt_m` / `Skirt_f` shows the short skirt while inventory still shows the long kilt. Worn basenames match Harri’s Desktop drop exactly: `Skirt_Kilt_M.p3d` / `Skirt_Kilt_F.p3d` (case-sensitive on Linux servers). Worn meshes bind through `MerkGod\data\model.cfg`: `CfgModels` classes `Skirt_Kilt_M` / `Skirt_Kilt_F` use `skeletonName = DayzTemporarySkeleton`; inventory class `Skirt_Kilt` stays unskinned. See `MerkGod/data/README.md`. Other classes still use vanilla parent models until custom p3ds exist. See `docs/jesus-outfit-p3d-rundown.md`.

**Load-order note:** `Tshirt_black_ZEN` / `Tshirt_ZenBlack` are also defined in KeybrosKiwiClothing (pointing at that pack’s `data\`). If both mods load, last wins — keep only one owner of those classnames, or unload the duplicate pack.

## Sombrero UV

`data/uv/sombrero_cowboyhat_co.png` (and `data/sombrero_merkgod_co.png`) is painted onto the vanilla cowboy-hat `_co` island layout. Convert to `sombrero_merkgod_co.paa` before packing (or use Harri’s Desktop GIMP PAA).

## Source layers

Print / flat layers under `data/png/` (`flat_*` preferred for UV; `photo_*` as draped refs). Not packed.

## Central Economy

`ce/types.xml` covers all six spawnable classes (tees / kilt / sombrero). Mission-side only — not packed into the PBO.

Copy to e.g. `mpmissions\…\merkgod_ce\` and register in `cfgeconomycore.xml`:

```xml
<ce folder="merkgod_ce">
    <file name="types.xml" type="types" />
</ce>
```

Rates follow Keybros clothing-pack CE (low branded nominals, `clothes` category, civilian Town/Village/School; sombrero also Farm). Tune in the XML if needed.

## Pack

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@MerkGod\addons -prefix=MerkGod -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@MerkGod\mod.cpp` (beside `addons`, not inside the PBO).

`include.txt` must keep `*.cpp`, `$PBOPREFIX$`, `*.p3d`, and `*.cfg` / `data\*.cfg` or the PBO ships without config, meshes, or `data\model.cfg`.
