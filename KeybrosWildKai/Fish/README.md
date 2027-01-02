# Wild Kai: fish

Ten New Zealand fish you can catch, gut, cook and eat. Needs Keybros Core.

| Fish | Water | When |
| --- | --- | --- |
| Kahawai, snapper, red gurnard | Sea | Any time |
| Blue cod, tarakihi | Sea | Mostly daytime |
| Kingfish | Sea, rod only | Uncommon, mostly daytime, gives 4 fillets |
| Hoki | Sea | Rare by day, much better at night |
| Rainbow trout, brown trout | Lakes and ponds | Any time |
| Longfin eel | Lakes and ponds | Uncommon by day, much better at night |

Catch them with any fishing rod, a hook and a worm, or the big fish net trap. Gut them with a knife.
Every other fish gives 2 fillets. Fillets bake, boil, dry, burn and rot, and work in the Kiwi QOL
billy for fish and chips.

On Aotearoa these replace the carp and mackerel. Other maps keep their own fish and get these too.

Server owners: add `Server_Files/wild_kai_fish_types.xml` to the mission, like any other types file.
Without it the game may clear the fish away.

Admin spawn names: `KB_Snapper`, `KB_BlueCod`, `KB_Hoki`, `KB_Kahawai`, `KB_Kingfish`, `KB_Tarakihi`,
`KB_RedGurnard`, `KB_BrownTrout`, `KB_RainbowTrout`, `KB_LongfinEel`, and each with `Fillet` on the end.

## Changing them

The models, textures, `config.cpp`, `model.cfg` and the types file are made by `tools/wild_kai/fish/build.py`
from the table in `species.py`, so change them there. How common each fish is sits in
`scripts/4_World/KB_FishCatching.c`. Run `check.py` in the same folder afterwards.
