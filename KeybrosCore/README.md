# Keybros Core

A small mod the other Keybros mods depend on. It adds no items. When a server starts, it writes the loaded Keybros mods and their versions to the script log. It sends nothing over the internet.

It is on the Workshop as [3866229033](https://steamcommunity.com/sharedfiles/filedetails/?id=3866229033).

## Make a mod require it

1. Add `"KeybrosCore"` to `requiredAddons[]` in the mod's `CfgPatches`.
2. Repack and sign the mod with the existing Keybro key.
3. On the mod's Workshop page, add Keybros Core as a required item.

Servers then need Keybros Core in `-mod=`, before the mods that use it, and players need it too. A server that updates the mod without adding Keybros Core doesn't start: it stops at an "Addon 'KeybrosKiwiKai_Food' requires addon 'KeybrosCore'" pop-up that isn't written to the log. So tell server owners before changing a live mod.

The live Kiwi QOL and Kiwi Kai have required it since 30 December 2026. Keybros NZ Wildlife requires it from the build script (`tools/build_wildlife_mod.py`). Every new Keybros mod should require it from its first release.

## Count servers

`python tools/count_servers.py` reads the public DZSA Launcher server list and counts servers and players for each ID in `tools/keybros_workshop_ids.json`. Servers running Keybros Core will be the total once every mod requires it.

- `--list` also prints the server names.
- `--csv counts.csv` adds a dated row per mod, so you can see it change over time.

Servers that are not on that list are not counted.
