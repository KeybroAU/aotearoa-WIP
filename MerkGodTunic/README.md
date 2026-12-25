# MerkGodTunic

Jesus-style tunic reskin for DayZ. This folder is separate from [MerkGod](../MerkGod), the same way [MerkGodSombrero](../MerkGodSombrero) is separate from the original MerkGod sombrero.

The repo has no tunic or shirt `.p3d`. This class stays on vanilla `Tshirt_ColorBase` and only swaps the diffuse.

Existing MerkGod classes `Tshirt_TunicBlood` and `Tshirt_TunicBloodheart` are unchanged. Their Desktop PAA files are still not in the MerkGod folder.

## Class

| Class | Parent | Texture |
|---|---|---|
| `MerkGod_JesusTunic` | `Tshirt_ColorBase` | `MerkGodTunic\data\tunic_jesus_co.paa` |

`itemSize[] = {4, 2}`, matching the MerkGod blood tunics.

## Texture

`data/tunic_jesus_co.paa` is the 2048×1024 `_co` on the vanilla tee UV. `data/tunic_jesus_co.png` is the source. Pack the `.paa`. Do not pack the PNG or `data/uv/`.

Colours come from the locked Jesus outfit layers:

- Off-white / cream linen, about RGB 219, 202, 187 on the source cloth
- Dark red-brown blood stains from the tunic body and sleeve layers
- Sacred Heart on the chest: crimson heart, gold rays, brown thorns

`data/uv/tshirt_vanilla_co_ref.png` is the vanilla tee UV used for island placement and wrinkle shading.

## Pack

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@MerkGodTunic\addons -prefix=MerkGodTunic -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@MerkGodTunic\mod.cpp`.

Load `@MerkGodTunic` with DayZ. `@MerkGod` is not required. Spawn `MerkGod_JesusTunic`.

## Central Economy

`ce/types.xml` is mission-side only. Spawn class: `MerkGod_JesusTunic`.
