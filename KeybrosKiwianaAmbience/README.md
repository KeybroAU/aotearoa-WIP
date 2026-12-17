# KeybrosKiwianaAmbience

NZ ambience and wildlife (kiwi, possum, tahr, bird calls) for DayZ. Files are added as uploaded by Harri; nothing has been edited or regenerated.

## Contents

- `config.cpp` - CfgPatches/CfgMods class `NZAmbienceAndWildlife`, `dir = "NZAmbienceAndWildlife"`; all paths in it start `\NZAmbienceAndWildlife\`.
- `Scripts/` - `Animal_KiwiDE.c`, `Animal_PossumDE.c`, `KiwiForestBirds.c`.
- `Bird_calls/` - Bell_bird, Kea, Kiwi_Chirp, Kiwi_Frightened, Kiwi_rustling, Kiwi_scream, Kiwi_scream2, NZ_Bird_Ambience, Possum_frightened, Possum_grunt, Possum_grunt2, Tui_call (`.ogg`).
- `Animals/Kiwi/Data/` - `kiwi.p3d`, `kiwi_co.paa`, `model.cfg` (`GallusGallusFeminamAISkeleton`, model `kiwi`).
- `Animals/Possum/Data/` - `possum.p3d`, `possum.rvmat`, `possum_skin_co.paa`, `possum_fur_co.paa`, `possum_eye_co.paa`, `possum_wiskers_co.paa`, `model.cfg` (`VulpesVulpesAISkeleton`, model `possum`).
- `Animals/Tahr/Data/` - `Tahr.p3d`, `tahr_co.paa`, `pelt_tahr.p3d`, `pelt_tahr_co.paa`, `model.cfg` (`CapraHircusAISkeleton`, models `tahr` and `pelt_tahr`).

The `Animals/<Animal>/Data/` and `Bird_calls/` layout matches the paths in `config.cpp` when the mod is packed with prefix `NZAmbienceAndWildlife`.
