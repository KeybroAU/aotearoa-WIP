# MerkGodTunic

Three cream Jesus robes with a red stole hanging down the front on both sides, and the Sacred Heart on the chest between the stole panels. Each one starts from a vanilla coat MLOD copied off P:\ and edited. Vanilla files were not overwritten.

This pack is separate from MerkGod. It is not the t-shirt reskin on PR 73.

## Classes

| Spawn class | Parent | Ground | Male | Female | Texture |
|---|---|---|---|---|---|
| `MerkGod_JesusRobeWinter` | `WinterMilitaryCoat_ColorBase` | `MerkGodTunic\data\robe_winter_g.p3d` | `MerkGodTunic\data\robe_winter_m.p3d` | `MerkGodTunic\data\robe_winter_f.p3d` | `MerkGodTunic\data\robe_winter_co.paa` |
| `MerkGod_JesusRobeKameez` | `KameezShirt_ColorBase` | `MerkGodTunic\data\robe_kameez_g.p3d` | `MerkGodTunic\data\robe_kameez_m.p3d` | `MerkGodTunic\data\robe_kameez_f.p3d` | `MerkGodTunic\data\robe_kameez_co.paa` |
| `MerkGod_JesusRobeLab` | `LabCoat` | `MerkGodTunic\data\robe_lab_g.p3d` | `MerkGodTunic\data\robe_lab_m.p3d` | `MerkGodTunic\data\robe_lab_f.p3d` | `MerkGodTunic\data\robe_lab_co.paa` |

Kameez needs the Takistan / Nasdara tops addon (`DZ_Characters_Nasdara_Tops`).

## Mesh

Worn male and female hems were stretched from the vanilla coat hem to Y=0.08, near the ankle. Sleeves were widened. Bone selections were kept. Kameez and lab hems gained leftleg and rightleg weights below the knee so the long skirt can follow the legs.

The red stole is painted on the coat texture. The front torso already carries the hanging panels, and male and female share that UV, so no extra stole mesh was added.

Ground models stay the folded vanilla copies, reskinned. Debinarizing ODOL to MLOD leaves an empty Geometry LOD on the worn coats, same as the source export.

## Pack

Pack the `.paa` files. Do not pack the PNG sources.

Load `@MerkGodTunic`. Spawn the three classes above. Wear-test male and female: ankle hem, sleeve width, clipping, Sacred Heart placement, and the red stole on the front.

## Central Economy

`ce/types.xml` is mission-side only.
