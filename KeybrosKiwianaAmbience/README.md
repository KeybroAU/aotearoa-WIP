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
- `ce/` - Central Economy files, not packed into the PBO: `types.xml`, `events.xml`, `cfgeventspawns.xml`.
- `Bird_calls/` - 12 `.ogg` files (Bell_bird, Kea, Kiwi_Chirp, Kiwi_Frightened, Kiwi_rustling, Kiwi_scream, Kiwi_scream2, NZ_Bird_Ambience, Possum_frightened, Possum_grunt, Possum_grunt2, Tui_call).
- `Animals/Kiwi/Data/` - `kiwi.p3d`, `kiwi_co.paa`, `model.cfg`.
- `Animals/Possum/Data/` - `possum.p3d`, `possum.rvmat`, `possum_skin_co.paa`, `possum_fur_co.paa`, `possum_eye_co.paa`, `possum_wiskers_co.paa`, `model.cfg`.
- `Animals/Tahr/Data/` - `Tahr.p3d`, `tahr_co.paa`, `pelt_tahr.p3d`, `pelt_tahr_co.paa`, `model.cfg`.

Workshop description: `docs/steam-workshop-description-kiwianaambience.txt` in the repo root.

## Central Economy (required for the animals to spawn)

Animals spawn from events at fixed positions (the vanilla animal pattern), not from `types.xml`. Copy `ce/` onto the server mission, e.g. `mpmissions\dayzOffline.aotearoa\keybroskiwiana_ce\`, and inside `<economycore>` in `cfgeconomycore.xml`:

```xml
<ce folder="keybroskiwiana_ce">
    <file name="types.xml" type="types" />
    <file name="events.xml" type="events" />
</ce>
```

Then merge the three `<event>` blocks of `ce/cfgeventspawns.xml` into the mission's own `cfgeventspawns.xml` (that file is read from the mission root).

The spawn coordinates are **placeholders**: the Aotearoa terrain is not in this repo, so they assume a 25600 m map, north-up NZ, South Island south-west, North Island north-east. Check them on the real map and move any that land in water or pasture (tahr in the Southern Alps, kiwi and possum in native forest). Event nominals are Kiwi 14, Possum 16, Tahr 8.

## Known issues before packing

- `possum.p3d`, `Tahr.p3d` and `pelt_tahr.p3d` have texture paths baked in at the old prefix `nzambienceandwildlife\...`. Re-point them to `KeybrosKiwianaAmbience\...` in Object Builder before binarizing, or those textures will not load.
- `kiwi.p3d` points at `kiwiloadingscreen\data\kiwi_co.paa`; config overrides it through `hiddenSelectionsTextures`, so this is harmless.
- Event names, nominals and radii follow the vanilla animal events from memory and have not been run on a server.
- `possum.rvmat` is not referenced by `config.cpp` or by the possum model.
- `config.cpp` references `Tahr\Data\tahr.p3d`; the file is `Tahr.p3d` (fine on Windows).
