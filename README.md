# Aotearoa custom models

Unfinished New Zealand buildings and models for the Aotearoa DayZ map. They are kept here so the main map at [aotearoa-dayz-map](https://github.com/KeybroAU/aotearoa-dayz-map) can be packed and played with vanilla stand-ins. Come back to these once the terrain is working.

The brief is [docs/CUSTOM_MODELS.md](docs/CUSTOM_MODELS.md). The build order is [docs/CUSTOM_MODELS_BRIEF.md](docs/CUSTOM_MODELS_BRIEF.md).

## In this repo

| What | Where |
|---|---|
| Modeller brief | `docs/CUSTOM_MODELS.md`, steps in `docs/CUSTOM_MODELS_BRIEF.md` |
| Bach, DOC hut, woolshed, corner dairy blockouts | `docs/models/*.obj`, textures in `data/models/`, classes in `config/structures.hpp`, loot points in `mission/dayzOffline.aotearoa/mapgroupproto.aotearoa.xml` |
| Place-name board and road-sign post | `docs/models/sign_town.obj`, `docs/models/sign_post.obj`, `docs/models/SIGNS_BRIEF.md`, materials in `data/signs/` |
| Generator for the four buildings | `tools/make_models.py` |
| Sign material and reference sheet | `tools/sign_handoff.py`, `preview/signs_reference.png` |
| Parked food pack shapes (V can, Wattie's tin, L&P bottle, Whittaker's block) | `docs/models/v_can*.obj` and the other food OBJs, `tools/drink_models.py` |
| KeybrosKiwiClothing (KeybroGaming T-shirt reskin) | `KeybrosKiwiClothing/` (`config.cpp`, pack notes); print-layer PNGs in `data/kiwiana-clothing/` |

The map still has the sign textures, sign classes and sign positions. `pack.bat` leaves the signs out until `structures/sign_town/sign_town.p3d` and `structures/sign_post/sign_post.p3d` exist. Baches, huts, farms and shops on the map are vanilla buildings until these models replace them.

The food pack models were for the old drawn food reskins. Food in game is Keybros Kiwi Kai, which uses vanilla item models. Those OBJs stay here so the shapes are not lost.

## Putting a finished model back on the map

1. Build the `.p3d` in Object Builder from the OBJ files, using the steps in `docs/CUSTOM_MODELS.md`.
2. Copy it into the map repo at `structures/<name>/<name>.p3d`.
3. Put `config/structures.hpp` back into the map's `config/` and add `#include "config\structures.hpp"` inside `CfgVehicles` in `config.cpp`.
4. Copy `mission/dayzOffline.aotearoa/mapgroupproto.aotearoa.xml` back. `pack.bat` adds a building's loot group once its `.p3d` is there.
5. Swap the vanilla stand-in for `Land_Aotearoa_<Name>` using the note under that building in the brief, then regenerate the object placement.
