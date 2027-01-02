# Handover: NZ fruit trees (Keybros Wild Kai)

1 January 2027. Built in the cloud, packed and tested in DayZ on 2 January 2027. On the Workshop with the fish as Keybros Wild Kai
(3868688810, needs Keybros Core). Not placed on the map yet.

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

Actions were started by a test script, because BattlEye ignores made-up key presses. Nobody has played it by hand yet.

Later the same night, on Aotearoa: all ten fish bite in the right water, with no mackerel or carp in 160 casts.
The release packs loaded with no script errors, and a feijoa tree placed with the object spawner could be picked.
The test server had signature checking turned off.

## Still to do

1. Place the plants on Aotearoa. A draft list of 180 spots is on the PC: `E:\keybros_test\wild_kai_grok\placement\fruit_spots.csv`.
   Some backyards need a look in game first.
2. Join a server with signature checking on.
3. Give Kiwide the copy of their pack with the plants added: `E:\keybros_test\kiwide_fruit2`, made with
   `tools/wild_kai/fruit/for_kiwide.py` and tested on its own. They need to sign it with their own key.
