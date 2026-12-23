# MerkGodSombrero

Wide-brim sombrero built from Harri's editable cowboy-hat MLOD copies. This folder is separate from [MerkGod](../MerkGod). The original MerkGod sombrero class still uses the vanilla cowboy-hat model and `MerkGod\data\sombrero_merkgod_co.paa`.

## Class

| Class | Parent | Ground model | Worn model | Texture |
|---|---|---|---|---|
| `MerkGod_SombreroWide` | `CowboyHat_ColorBase` | `MerkGodSombrero\data\Sombrero_g.p3d` | `MerkGodSombrero\data\Sombrero.p3d` | `MerkGodSombrero\data\sombrero_merkgod_co.paa` |

Male and female both wear `Sombrero.p3d`, same as vanilla `CowboyHat`. `data/model.cfg` binds the worn mesh to `DayzTemporarySkeleton`.

## Brim

The cowboy-hat crown is unchanged. Brim radius from the crown centre went from about 0.20 m to about 0.335 m. The brim is flatter, with a small lift at the outer edge.

Source MLODs (not in this repo):

- Worn: `Sombrero.p3d` (selections `Head`, `camomale`, `camofemale`, `zbytek`)
- Ground: `Sombrero_g.p3d` (selections `camoground`, `zbytek`)

`sombrero_merkgod_co.png` is the 1024 `_co` source. Pack the `.paa`. Do not pack the PNG.

## Pack

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@MerkGodSombrero\addons -prefix=MerkGodSombrero -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@MerkGodSombrero\mod.cpp`.

Load `@MerkGodSombrero` with DayZ. `@MerkGod` is not required.

## Central Economy

`ce/types.xml` is mission-side only. Spawn class: `MerkGod_SombreroWide`.
