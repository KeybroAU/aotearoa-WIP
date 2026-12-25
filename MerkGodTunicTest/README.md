# MerkGodTunicTest

Three cream Jesus robes with a red stole hanging down the front on both sides, and the Sacred Heart on the chest between the stole panels. Each one starts from a vanilla coat MLOD copied off P:\ and edited. Vanilla files were not overwritten.

`MerkGod_JesusOnePieceRobe` is a separate one-piece top. It starts from the ankle-length winter robe mesh. The cream shirt keeps the Sacred Heart. A red cape sits on the shoulders and falls long at the back and sides. The front is open from the belt down so the kilt and legs can show. The three coat robes are unchanged.

Blood-stained versions are separate p3ds and spawn classes. The clean robes stay.

This pack is separate from MerkGod. It is not the t-shirt reskin on PR 73.

## Classes

| Spawn class | Parent | Ground | Male | Female | Texture |
|---|---|---|---|---|---|
| `MerkGod_JesusRobeWinter` | `WinterMilitaryCoat_ColorBase` | `MerkGodTunicTest\data\robe_winter_g.p3d` | `MerkGodTunicTest\data\robe_winter_m.p3d` | `MerkGodTunicTest\data\robe_winter_f.p3d` | `MerkGodTunicTest\data\robe_winter_co.paa` |
| `MerkGod_JesusRobeKameez` | `KameezShirt_ColorBase` | `MerkGodTunicTest\data\robe_kameez_g.p3d` | `MerkGodTunicTest\data\robe_kameez_m.p3d` | `MerkGodTunicTest\data\robe_kameez_f.p3d` | `MerkGodTunicTest\data\robe_kameez_co.paa` |
| `MerkGod_JesusRobeLab` | `LabCoat` | `MerkGodTunicTest\data\robe_lab_g.p3d` | `MerkGodTunicTest\data\robe_lab_m.p3d` | `MerkGodTunicTest\data\robe_lab_f.p3d` | `MerkGodTunicTest\data\robe_lab_co.paa` |
| `MerkGod_JesusRobeWinterBlood` | `WinterMilitaryCoat_ColorBase` | `MerkGodTunicTest\data\robe_winter_blood_g.p3d` | `MerkGodTunicTest\data\robe_winter_blood_m.p3d` | `MerkGodTunicTest\data\robe_winter_blood_f.p3d` | `MerkGodTunicTest\data\robe_winter_blood_co.paa` |
| `MerkGod_JesusRobeKameezBlood` | `KameezShirt_ColorBase` | `MerkGodTunicTest\data\robe_kameez_blood_g.p3d` | `MerkGodTunicTest\data\robe_kameez_blood_m.p3d` | `MerkGodTunicTest\data\robe_kameez_blood_f.p3d` | `MerkGodTunicTest\data\robe_kameez_blood_co.paa` |
| `MerkGod_JesusRobeLabBlood` | `LabCoat` | `MerkGodTunicTest\data\robe_lab_blood_g.p3d` | `MerkGodTunicTest\data\robe_lab_blood_m.p3d` | `MerkGodTunicTest\data\robe_lab_blood_f.p3d` | `MerkGodTunicTest\data\robe_lab_blood_co.paa` |
| `MerkGod_JesusOnePieceRobe` | `WinterMilitaryCoat_ColorBase` | `MerkGodTunicTest\data\robe_onepiece_g.p3d` | `MerkGodTunicTest\data\robe_onepiece_m.p3d` | `MerkGodTunicTest\data\robe_onepiece_f.p3d` | `MerkGodTunicTest\data\robe_onepiece_co.paa` |

Kameez needs the Takistan / Nasdara tops addon (`DZ_Characters_Nasdara_Tops`).

## Mesh

Worn male and female hems were stretched from the vanilla coat hem to Y=0.08, near the ankle. Sleeves were widened. Vertices that moved down are weighted to the bones at their new height: thighs stay on the up-leg bones, and the shin and ankle hem use the leg and foot bones. Ground models are unchanged.

The red stole is painted on the coat texture. The front torso already carries the hanging panels, and male and female share that UV, so no extra stole mesh was added.

Blood stains come from the Jesus tunic art and are painted on separate skins. Blood p3ds are copies of the clean robe meshes with the robe texture path rewritten. Kameez underwear and personality textures stay.

Ground models stay the folded vanilla copies, reskinned. Debinarizing ODOL to MLOD leaves an empty Geometry LOD on the worn coats, same as the source export.

## Pack

Pack the `.paa` files. Do not pack the PNG sources.

Load `@MerkGodTunicTest`. Spawn the classes above. Wear-test male and female: ankle hem, sleeve width, clipping, Sacred Heart placement, the red stole on the front, and the blood stains on the blood classes. For the one-piece robe, check the open front over the kilt, the long cape at the back and sides, and male and female wear.

## Central Economy

`ce/types.xml` is mission-side only.