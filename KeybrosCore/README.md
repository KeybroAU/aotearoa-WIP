# Keybros Core

A small mod the other Keybros mods depend on. It adds no items. When a server starts, it writes the loaded Keybros mods and their versions to the script log. It sends nothing over the internet.

Not on the Workshop yet. It starts on a local DayZ 1.30 server with no script errors.

## Make a mod require it

1. Add `"KeybrosCore"` to `requiredAddons[]` in the mod's `CfgPatches`.
2. Repack and sign the mod with the existing Keybro key.
3. On the mod's Workshop page, add Keybros Core as a required item.

Servers then need Keybros Core in `-mod=`, before the mods that use it, and players need it too. A server that updates the mod without adding Keybros Core doesn't start: it stops at an "Addon 'KeybrosKiwiKai_Food' requires addon 'KeybrosCore'" pop-up that isn't written to the log. So tell server owners before changing a live mod.

Kiwi QOL and Kiwi Kai require it in this repository. The live Workshop versions don't yet.

## Release order

1. Publish Keybros Core using `workshop-description.txt`. Add its Workshop ID to `tools/keybros_workshop_ids.json`.
2. Tell server owners to add it, and give them time. Servers known to run Kiwi Kai or Kiwi QOL are SandShack and CZ/SK FXVape (30 December 2026). Run the counter with `--list` for the current ones.
3. Add Keybros Core as a required item on the Kiwi Kai and Kiwi QOL pages, then publish their updates together.

**Don't publish a Kiwi Kai or Kiwi QOL update from this code before step 1.** Servers would need a mod they can't download.

## Count servers

`python tools/count_servers.py` reads the public DZSA Launcher server list and counts servers and players for each ID in `tools/keybros_workshop_ids.json`. Add Keybros Core's ID there once it is on the Workshop. After every mod requires it, that one line is the total.

- `--list` also prints the server names.
- `--csv counts.csv` adds a dated row per mod, so you can see it change over time.

Servers that are not on that list are not counted.
