# Handover: NZ fruit trees (Keybros Wild Kai)

1 January 2027. Built in the cloud, packed and tested in DayZ on 2 January 2027. Not placed on the map or published yet.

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

## Tested in DayZ, 2 January 2027

DayZ 1.30, own server on Chernarus, fruit and fish packed together, unsigned. No script errors from the mod. Pictures are in `docs/media/wild_kai`.

- Plants look right at 2, 5, 30, 100 and 300 m, from both sides and under the vine.
- The pick prompt shows from standing height on all five. For blackberries, look down and stand within about 2 m.
- One pick gives the amounts in the README. A feijoa picked clean shows the message, and the fruit grows back.
- Full bags: the fruit lands by your feet. This needed a fix in `ActionKBPickFruit.c`: the spread was being passed as the distance.
- All five can be eaten. In the game's own cooking code they bake, boil and dry, then burn if left too long.
- Trunks and posts stop you, and you can walk under the vine. The blackberry bush lets you push past its side.
- All ten fish from pull request 99 (with commit d79b012) can be caught, gutted and cooked.

Actions were started by a test script, because BattlEye ignores made-up key presses. Nobody has played it by hand yet. The Aotearoa map wasn't tested.

## Still to do

1. Place them: backyards (feijoa, lemon, tamarillo), Te Puke (rows of vines, 5 m apart along their length), roadsides and farm edges (blackberry).
2. Catch a fish on the Aotearoa map, where mackerel and carp are taken off the list.
3. Put the plants in a copy of Kiwide's pack with `tools/wild_kai/fruit/for_kiwide.py`.
