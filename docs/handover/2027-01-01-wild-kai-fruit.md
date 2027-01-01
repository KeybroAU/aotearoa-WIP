# Handover: NZ fruit trees (Keybros Wild Kai)

1 January 2027. Built in the cloud. Not packed, tried in game, placed on the map or published yet.

## What's there

- New mod `KeybrosWildKai`, needs Keybros Core. Two packs in one mod: `Fruit` (this job) and `Fish` (pull request 99). Kiwi Kai is unchanged.
- Feijoa, tamarillo and lemon trees, a kiwifruit vine on a pergola, and a blackberry bush. Look at the leaves and hold the action key to pick.
- Five fruits that can be eaten, cooked, dried, burned or go rotten, each with its own look.
- `tools/wild_kai/build.ps1` packs both halves. `tools/wild_kai/fruit` makes the models and textures. Class names and numbers are in `KeybrosWildKai/Fruit/README.md`.

## How it works

- The plants are `Land_` classes based on `HouseNoDestruct`, like the map's own buildings. They can go in the map file or the object spawner. They don't sway in the wind and can't be chopped down.
- The server counts the fruit on each plant. One grows back every 5 minutes, and a restart fills them all. Fruit still shows on an empty plant, and the player gets a message instead.
- Four levels of detail. The last is 8 to 12 triangles, because trees without a far version use up DayZ's object detail limit.

## Checked

- `tools/wild_kai/fruit/check.py`: every model read back, every file that is pointed at exists, collision shapes are closed and face the right way, and script names and overrides match DayZ's own scripts.
- The packing script was run on Linux with stand-ins for the DayZ tools, on both packs. The .pbo files read back correctly.

## To do on the PC

1. Run `build.ps1`, load `@KeybrosCore` and `@KeybrosWildKai` on a test server, and check the log for script errors.
2. Spawn each `Land_KB_` plant. Look at the leaves (cut-outs, both sides), then walk from 5 m to 300 m and watch it change level.
3. Check the pick prompt shows from standing height on all five, then pick until the plant is empty.
4. Pick with a full inventory: the fruit should land by your feet.
5. Eat, bake, boil and dry one of each.
6. Walk into the trunks and the pergola posts, and under the vine.
7. Place them: backyards (feijoa, lemon, tamarillo), Te Puke (rows of vines, 5 m apart along their length), roadsides and farm edges (blackberry).
