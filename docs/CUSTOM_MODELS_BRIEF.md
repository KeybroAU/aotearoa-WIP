# Custom models, step by step

Do these in order. [CUSTOM_MODELS.md](CUSTOM_MODELS.md) is the same plan with the extra notes. Sizes are metres. Buildings stay at real size. Only the ferry and the Sky Tower are scaled down.

You need Object Builder, with the P: drive mounted. **File → Import → Wavefront OBJ**. Units are metres and y is up. If a model comes in 100 times too big or too small, scale it to the size given here.

Leave Māori carvings, wharenui and pou whenua out unless you work with the local iwi first.

Build these in this repo. The map uses vanilla buildings until a finished `.p3d` is copied back.

## 1. Lake water plane

Lakes have no water surface until this exists. The stand-in name `aotearoa_water_50` is missing.

1. In a new model, choose **Create → Box**. Set Size X to `50`, Size Y to `0`, Size Z to `50`. Leave every Segments box at `1`. Choose **Align top**, then OK. That is a 50 x 50 m square whose origin is the centre of the top face, which is where the map puts the water level. If it will not accept `0` for Size Y, use `0.001`.
2. Point the face at a water material. The square is white until you do this. A material (`.rvmat`) is the file that makes a face render as water: the ripples and the reflection. You do not write one. Livonia's own 50 m pond already has the pair to use.
   1. On the right, click the row named `1.000`. The number beside it is the point count. Create Box reports `8`, because a box has eight corners. That is the right LOD. If the shape is a tall slab rather than a flat square, Size Y was still `1`: delete it and make the box again with Size Y at `0`.
   2. Click the square so its face is selected.
   3. Press `E`. That opens Face properties.
   4. Texture: `dz\surfaces\data\roadway\water_ext.paa`
   5. Material: `dz\water_bliss\ponds\data\enoch_pond.rvmat`
   6. OK.

   Both files live on `P:\`. If the material is not there, Livonia is not extracted: open `P:\DZ\water_bliss\ponds\enoch_50x50.p3d`, press `E` on its face, and copy the two paths it already shows.
3. Do not add Geometry or Roadway. Players walk through the plane to the lake bed.
4. Let the edges fade a little. Tiles overlap the shore by half a tile.
5. Save it, then set `"water"` in `OBJECTS` in `tools/details.py` to the new model name and regenerate `source/objects/lakes_tb.txt`.

Inland lakes stay wading depth. DayZ only lets players swim at sea level.

## 2. The two road signs

Textures, classes and positions are already done. Two models carry all 797 signs. The picture and the acceptance checks are in [models/SIGNS_BRIEF.md](models/SIGNS_BRIEF.md).

| Model | What it is | Save as |
|---|---|---|
| `sign_town` | 2.4 x 1.2 m board on two posts | `P:\maps\aotearoa\structures\sign_town\sign_town.p3d` |
| `sign_post` | 1 m square cut-out sign on one post | `P:\maps\aotearoa\structures\sign_post\sign_post.p3d` |

For each model:

1. Import `docs/models/<name>.obj` into resolution LOD 0.
2. Name the `camo` faces as the selection **`camo`**.
3. For the board, use texture `maps\aotearoa\data\signs\sign_Wellington_co.paa` and material `sign_town.rvmat`. For the post sign, use `post_SH1_ca.paa` and `sign_post.rvmat`. The config swaps the texture per sign.
4. Import `docs/models/<name>_geometry.obj` into a new Geometry LOD. Name each group `Component01`, `Component02`, and so on. Set the mass to about 40 kg for the board and 15 kg for the post sign.
5. Copy that Geometry LOD to Fire Geometry, View Geometry and Shadow Volume 0.
6. Save to the path in the table. The face looks north (+z) at yaw 0.

Then run `pack.bat`. It should stop printing that `sign_town.p3d` or `sign_post.p3d` is missing, and it loads the sign spawners. In game, read the Wellington sign from the road. If you see the back, rotate the model 180°. If the text is mirrored, flip the face UVs.

## 3. Four buildings that are already drawn

`docs/models/` already has a furnished blockout for each of these. You can import it as it is, or model over it. Open doorways, no doors, so you do not need `model.cfg` or memory points. `config/structures.hpp` already has the class. Loot points are already written and need `autocenter` = `0`.

| Building | File | Class | What you should see |
|---|---|---|---|
| Bach | `bach` | `Land_Aotearoa_Bach` | Weatherboard holiday house, front deck, long-drop out the back. 9 x 7 x 4.5 m |
| Woolshed | `woolshed` | `Land_Aotearoa_Woolshed` | Raised iron shed, sheep yard, shearing stands. 30 x 14 x 7 m |
| Dairy | `dairy` | `Land_Aotearoa_Dairy` | Corner shop, big window, awning, stocked shelves. 12 x 9 x 4.5 m |
| DOC hut | `doc_hut` | `Land_Aotearoa_DocHut` | Orange or green iron hut, veranda, six bunks, water tank. 8 x 6 x 4 m |

Repeat this for `bach`, then `woolshed`, then `dairy`, then `doc_hut`:

1. Import `docs/models/<name>.obj` into resolution LOD 0. If the textures drop off, set them to `maps\aotearoa\data\models\<texture>_co.paa` using the group names.
2. Import `<name>_geometry.obj` into a new Geometry LOD. Name the parts `Component01` and up. Mass 10,000. Named properties: `class` = `house`, `autocenter` = `0`.
3. Copy Geometry to Fire Geometry and to View Geometry.
4. Import `<name>_roadway.obj` into a Roadway LOD. That is the floors, deck, veranda, steps, bunks and ramp.
5. Add a Land Contact LOD: one point at each corner of the footprint, at y = 0.
6. Save as `P:\maps\aotearoa\structures\<name>\<name>.p3d`.
7. Open it in Buldozer. Walk the floors. You should not see through the walls.

After the `.p3d` is saved, `pack.bat` packs it and adds its loot points. Then swap the stand-in:

- Bach: in `tools/pois.py`, `place_baches` uses `Land_Aotearoa_Bach`, including the holiday parks.
- Woolshed: in `place_farms`, add it as a third choice, more often in the South Island.
- Dairy: add it to town and village specials in `tools/towns.py`.
- DOC hut: in `place_huts`, use the hut instead of `HOUSES[0]`.

Regenerate the map after each swap.

## 4. Five landmarks you design

These have no OBJ yet. Build the shape, then use the same LOD list as step 3 (resolution, Geometry, Fire, View, Roadway, Land Contact). Class `Land_Aotearoa_<Name>`. Save under `P:\maps\aotearoa\structures\<name>\`.

1. **Hobbit hole.** A grass mound, 8 x 8 x 4 m, with a round door, a round window each side, a fence and a chimney. Two or three door colours. In the Hobbiton block in `tools/pois.py`, replace the cottages in the ring. Keep the pub.
2. **Interislander.** A building, not a vehicle, about 100 x 18 x 22 m. Car deck with an open stern ramp, one passenger deck, a bridge. White hull with a blue and red stripe. In `tools/pois.py`, place it in the water off the ferry pad, on the long side away from land.
3. **Sky Tower.** A shaft with three pods and a mast, about 8 x 8 x 120 m. The base and the deck can be walked, joined by ladders. Add it near the centre of Auckland in `tools/towns.py`, and give it a footprint in `FOOTPRINTS` in `tools/pois.py`.
4. **Beehive.** A round tiered building on a plinth, about 30 x 30 x 25 m. Ground floor and first floor can be walked. Add it to Wellington in `tools/towns.py`.
5. **Chateau Tongariro.** A long three-storey hotel, about 50 x 18 x 14 m, with a central portico and a red roof. In `tools/pois.py`, replace `Land_Tenement_Big` in the hotel layout.

## 5. Four food and drink models

These shapes are parked. Food in game is Keybros Kiwi Kai, which uses vanilla item models, so do not hook these back into the map. The OBJs stay here so the shapes are not lost.

Sources are ready. Each model is shared by every item in its row. The config swaps the texture. Opened Wattie's tins stay on the vanilla opened tin.

| Model | Size | Mass | Items |
|---|---|---|---|
| `v_can` | 66 mm across, 168 mm tall | 0.5 kg | V Energy |
| `watties_tin` | 75 mm across, 112 mm tall | 0.45 kg | three Wattie's tins |
| `lp_bottle` | 92 mm across, 331 mm tall | 1.6 kg | L&P 1.5 L |
| `whittakers_block` | 165 x 80 x 18 mm | 0.25 kg | three Whittaker's blocks |

Round models stand on their base, label facing +z. The block lies flat, front facing up, length along x. Do `v_can`, then `watties_tin`, then `lp_bottle`, then `whittakers_block`:

1. Import `docs/models/<model>.obj` into resolution LOD 0.
2. Select all faces and name the selection **`camo`**.
3. Set the texture to the first item, for example `aotearoa_food\data\food\models\watties_beans_co.paa`, and the material to `aotearoa_food\data\food\models\<model>.rvmat`. These paths are the food mod, not the terrain.
4. Add resolution LODs 1 and 2. Import `<model>_lod1.obj` and `<model>_lod2.obj`. Name `camo` again and use the same texture and material.
5. Import `<model>_geometry.obj` into a Geometry LOD. Name it `Component01`. Set the mass from the table. Named property `autocenter` = `0`. Copy it to Fire Geometry and View Geometry.
6. Save as `AotearoaFood\structures\food\<model>\<model>.p3d`.
7. Run `python tools/nz_food.py`. The items in that row then use the new model.
8. Drop one in game. If the label reads backwards, mirror the model back along x. If it floats or sinks, the Geometry centre is off: check `autocenter` = `0`.

## Done when

- [ ] The `.p3d` is in the folder named in its step
- [ ] Object Builder shows no missing textures
- [ ] In Buldozer you can walk the floors and cannot see through the walls
- [ ] `pack.bat` packs it without saying the model is missing
- [ ] The stand-in named in that step has been replaced, and the map regenerated
