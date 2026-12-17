# KeybrosKiwianaAmbience

NZ ambience and wildlife (kiwi, possum, tahr, bird calls) for DayZ. Models, textures, sounds and scripts are as uploaded by Harri; only `config.cpp` paths/naming and the Workshop files (`$PBOPREFIX$`, `mod.cpp`, `include.txt`) were set up for the Workshop.

Layout matches the other Keybros mods: `$PBOPREFIX$`, `config.cpp`, `mod.cpp`, `include.txt`.

## Contents

- `$PBOPREFIX$` - `KeybrosKiwianaAmbience`. Every path in `config.cpp` starts `\KeybrosKiwianaAmbience\`.
- `config.cpp` - CfgPatches/CfgMods `KeybrosKiwianaAmbience`, CfgSoundShaders/CfgSoundSets, CfgAIBehaviours, CfgVehicles (animals, dead animals, harvest items).
- `mod.cpp` - Workshop name, author, overview.
- `include.txt` - AddonBuilder copy list (`*.cpp`, `*.c`, `*.paa`, `*.ogg`, `*.rvmat`, `$PBOPREFIX$`, `Scripts\*\*`).
- `Scripts/4_World/` - `Animal_KiwiDE.c` (also declares `Animal_TahrDE`), `Animal_PossumDE.c`.
- `Scripts/5_Mission/` - `KiwiForestBirds.c` (modded MissionGameplay / MissionServer).
- `Bird_calls/` - 12 `.ogg` files (Bell_bird, Kea, Kiwi_Chirp, Kiwi_Frightened, Kiwi_rustling, Kiwi_scream, Kiwi_scream2, NZ_Bird_Ambience, Possum_frightened, Possum_grunt, Possum_grunt2, Tui_call).
- `Animals/Kiwi/Data/` - `kiwi.p3d`, `kiwi_co.paa`, `model.cfg`.
- `Animals/Possum/Data/` - `possum.p3d`, `possum.rvmat`, `possum_skin_co.paa`, `possum_fur_co.paa`, `possum_eye_co.paa`, `possum_wiskers_co.paa`, `model.cfg`.
- `Animals/Tahr/Data/` - `Tahr.p3d`, `tahr_co.paa`, `pelt_tahr.p3d`, `pelt_tahr_co.paa`, `model.cfg`.

Workshop description: `docs/steam-workshop-description-kiwianaambience.txt` in the repo root.

## Known issues before packing

- `possum.p3d`, `Tahr.p3d` and `pelt_tahr.p3d` have texture paths baked in at the old prefix `nzambienceandwildlife\...`. Re-point them to `KeybrosKiwianaAmbience\...` in Object Builder before binarizing, or those textures will not load.
- `kiwi.p3d` points at `kiwiloadingscreen\data\kiwi_co.paa`; config overrides it through `hiddenSelectionsTextures`, so this is harmless.
- `possum.rvmat` is not referenced by `config.cpp` or by the possum model.
- `config.cpp` references `Tahr\Data\tahr.p3d`; the file is `Tahr.p3d` (fine on Windows).
