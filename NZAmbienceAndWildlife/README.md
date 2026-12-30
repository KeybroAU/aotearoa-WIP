# NZAmbienceAndWildlife

NZ animals and bird calls for DayZ, made by Kiwi DE. This is the only wildlife mod for the Aotearoa project.

- Animals: kiwi, possum, tahr, kakapo, weka, korora, kunekune and moa.
- Bird calls: tui, bellbird, kea, kiwi and a forest loop.
- This folder is the source. Kiwi DE's packed and signed copy is in `@NZAmbienceAndWildlife/`.
- `tools/build_wildlife_mod.py` builds the Keybros version from it. Its server setup is in `Server_Files/INSTALL.txt` here.
- The scripts detect the map, spawn all the animals and write the settings to `Keybro` in the server profile folder.
- Kiwi DE's own version is set up with `@NZAmbienceAndWildlife/Server_Files/INSTALL_SERVER_FILES.txt`.

## Before repacking

- `model.cfg` is here for kiwi, possum and tahr. The bones match Kiwi DE's packed models.
- There is no `model.cfg` here for kakapo, weka, korora, kunekune or moa. Get those from Kiwi DE first, or the animals won't animate.
- Only Kiwi DE can sign with the KiwiDE key.

## KeybrosKiwianaAmbience

That was an early copy of this mod with only kiwi, possum and tahr. It used the same class names, so the two can't run together. It has been removed, and it is still in git history.
