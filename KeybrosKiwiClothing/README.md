# KeybrosKiwiClothing

DayZ clothing reskins by Keybro, [Keybrogaming.com](https://keybrogaming.com).

Layout matches [KeybrosKiwiKai](https://github.com/KeybroAU/aotearoa-food/tree/main/KeybrosKiwiKai): `$PBOPREFIX$`, `config.cpp`, `mod.cpp`, textures in `data\`.

## Classes

| Class | Vanilla parent | Texture |
|---|---|---|
| `Tshirt_keybrogaming` | `Tshirt_ColorBase` | `data\tshirt_keybro_co.paa` |

Source print layers (GIMP): `../data/kiwiana-clothing/keybrogaming-tee-*.png`. See `data/README.md` for producing the packed `_co.paa`.

## Pack

In a Command Prompt, with `<DayZ Tools>` replaced by the Steam folder `steamapps\common\DayZ Tools` and `<folder>` by this `KeybrosKiwiClothing` folder:

```bat
"<DayZ Tools>\Bin\AddonBuilder\AddonBuilder.exe" <folder> <folder>\..\@KeybrosKiwiClothing\addons -prefix=KeybrosKiwiClothing -include=<folder>\include.txt -project=P:\
```

Copy `mod.cpp` to `@KeybrosKiwiClothing\mod.cpp` (beside `addons`, not inside the PBO).

The include list packs `config.cpp`, `$PBOPREFIX$`, and `.paa` files under `data\`. Source PNGs and READMEs stay out.
