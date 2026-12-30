# Keybros Aussie Wildlife

Australian animals for DayZ. Needs [Keybros Core](https://steamcommunity.com/sharedfiles/filedetails/?id=3866229033).
Tested on a private server with one player, so try it on a test server before a live one.

## In the mod now

| Animal | What it does | What you get |
| --- | --- | --- |
| Koala | Mostly sits around, even if you walk right up to it. Bellows now and then. Runs off, slowly, when you hit it | 2 to 3 koala legs, a pelt, bones |
| Drop Bear | Looks like a koala. Drops on you from a tree if you walk past without looking, then rushes in, claws you and springs away | 3 to 5 steaks, a pelt, bones |
| Yowie | Comes out at night. Over 2 m tall, whoops in the distance, runs you down and hits like a bear | 8 steaks, a huge pelt, guts, bones |

Skin them with a knife. The meat cooks and the pelts tan like any other.

Koalas call out and drop bears don't, so a quiet koala is a bad sign.

## Coming next

Kookaburra, magpie, galah and cockatoo. The plan is to build them on the chicken like the kiwi and
weka, with real calls, meat and feathers. The magpie should swoop you in spring.

## Building it

Models, textures and sounds are made by the scripts in `tools/aussie_wildlife`, and the results are
kept in this folder. To pack the mod, run `tools/aussie_wildlife/build.ps1` on a PC with DayZ Tools.
The models have to go through DayZ Tools or the animals won't move.

Server setup is in `Server_Files/INSTALL.txt`.

Keybros Core (Workshop 3866229033) is required. A server without it stops at a pop-up on start.
