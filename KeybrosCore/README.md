# Keybros Core

A small mod the other Keybros mods depend on. It adds no items. When a server starts, it writes the loaded Keybros mods and their versions to the script log. It sends nothing over the internet.

Not packed, signed, published or tested in game yet.

## Make a mod require it

1. Add `"KeybrosCore"` to `requiredAddons[]` in the mod's `CfgPatches`.
2. Repack and sign the mod with the existing Keybro key.
3. On the mod's Workshop page, add Keybros Core as a required item.

Servers then need Keybros Core in `-mod=`, before the mods that use it, and players need it too. A server that updates the mod without adding Keybros Core can fail to start, so tell server owners before changing a live mod.

No mod requires it yet.

## Count servers

`python tools/count_servers.py` reads the public DZSA Launcher server list and counts servers and players for each ID in `tools/keybros_workshop_ids.json`. Add Keybros Core's ID there once it is on the Workshop. After every mod requires it, that one line is the total.

- `--list` also prints the server names.
- `--csv counts.csv` adds a dated row per mod, so you can see it change over time.

Servers that are not on that list are not counted.
