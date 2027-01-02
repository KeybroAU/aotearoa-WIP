# Keybros Wild Kai: Fruit

Look at the leaves and hold the action key to pick a handful. The fruit goes in your bag, or on the
ground if you're full. Eat it, cook it or dry it before it goes off.

| Plant | Class | Fruit | On a full plant | Each pick |
| --- | --- | --- | --- | --- |
| Feijoa tree | `Land_KB_feijoa_tree` | `KB_Feijoa` | 12 | 2 |
| Tamarillo tree | `Land_KB_tamarillo_tree` | `KB_Tamarillo` | 12 | 2 |
| Lemon tree | `Land_KB_lemon_tree` | `KB_Lemon` | 12 | 2 |
| Kiwifruit vine on a pergola | `Land_KB_kiwifruit_vine` | `KB_Kiwifruit` | 18 | 3 |
| Blackberry bush | `Land_KB_blackberry_bush` | `KB_Blackberries` | 10 | 1 |

One piece grows back every 5 minutes, and a server restart fills every plant. The numbers are in
`config.cpp`. Fruit still shows on a plant that has been picked clean.

## Placing them

Each plant stands on y = 0 and its name matches its model, so it can go on the map in Terrain Builder
or be added with the object spawner on any map. The vine covers 4.9 by 5 m. Put them 5 m apart along
their length to make a row.

Every model has four levels of detail. The last is two or three flat pictures (8 to 12 triangles), so orchards
stay cheap from far away.

Add `Server_Files/wild_kai_fruit_types.xml` to the server's types.

## Changing them

Everything in `data` is made by `tools/wild_kai/fruit`. Change `plants.py`, then run `skins.py`,
`sprigs.py` and `build.py`. `look.py` takes a picture. Needs `pip install bpy numpy scipy pillow`.
