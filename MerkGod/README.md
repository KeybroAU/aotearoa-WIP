# MerkGod

DayZ clothing pack for Harri’s **MerkGod** Jesus outfit. Separate from [KeybrosKiwiClothing](../KeybrosKiwiClothing).

Layout matches sibling Keybros mods: `$PBOPREFIX$`, `config.cpp`, `mod.cpp`, textures in `data\`, CE stubs in `ce\` (not packed).

## Classes

| Class | Vanilla parent | Texture (`MerkGod\data\…`) |
|---|---|---|
| `MerkGod_Tunic` | `Tshirt_ColorBase` | `tunic_merkgod_co.paa` (Sacred Heart on chest UV) |
| `MerkGod_Robe` | `Hoodie_ColorBase` | `robe_merkgod_co.paa` |
| `MerkGod_Kilt` | `CargoPants_ColorBase` | `kilt_merkgod_co.paa` |
| `MerkGod_Sombrero` | `CowboyHat_ColorBase` | `sombrero_merkgod_co.paa` ← UV cutout ready as PNG |
| `MerkGod_Sporran` | `PlateCarrierPouches` | `sporran_merkgod_co.paa` |
| `MerkGod_Belt` | `CivilianBelt` | `belt_merkgod_co.paa` |
| `MerkGod_Glasses` | `SportGlasses_ColorBase` | `glasses_merkgod_co.paa` |

Models are vanilla placeholders until custom p3ds exist. See Project store `docs/jesus-outfit-p3d-rundown.md`.

## Sombrero UV

`data/uv/sombrero_cowboyhat_co.png` (and `data/sombrero_merkgod_co.png`) is painted onto the vanilla cowboy-hat `_co` island layout (top/brim, underside ring, crown band). Convert to `sombrero_merkgod_co.paa` before packing.

Library copy: Project store `media/kiwiana-clothing/jesus-outfit/uv/sombrero_cowboyhat_co.png`.

## Source layers

Print / flat layers under `data/png/` (`flat_*` preferred for UV; `photo_*` as draped refs). Not packed.

## Central Economy

`ce/types.xml` is mission-side only. Copy to e.g. `mpmissions\…\merkgod_ce\` and register in `cfgeconomycore.xml` (see comment in the XML).

## Pack

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@MerkGod\addons -prefix=MerkGod -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@MerkGod\mod.cpp` (beside `addons`, not inside the PBO).

`include.txt` must keep `*.cpp` and `$PBOPREFIX$` or the PBO packs textures only.
