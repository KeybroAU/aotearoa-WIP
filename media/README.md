# Media store

Everything under `media/` lives in one of two trees:

- `food-drink/` — packaging layers, wrappers, prints, refs for NZ/AU food & drink brands; plus in-game texture fail shots
- `clothing-layers/` — clothing reskin layers by brand/family (Keybro, Kiwide, Zenarchist, Hardcore DayZ, Fonterra, camo, solids, prints, patches, UV drafts) plus outfit packs such as `jesus-outfit/`

```
media/
├── README.md
├── clothing-layers/
│   ├── camo/
│   ├── fonterra/          (+ layers/, refs/, uv/)
│   ├── hardcoredayz/
│   ├── hunting-camo/
│   ├── jesus-outfit/      (+ layers/, layers-flat/, refs/)
│   ├── keybrogaming/
│   ├── kiwide/            (+ finished/, uv/)
│   ├── logos-transparent/
│   ├── patches/{brand}/
│   ├── previews/
│   ├── prints/
│   ├── solids/
│   ├── uv/
│   └── zenarchist/        (+ finished/)
└── food-drink/
    ├── drinks/{soda,beer,rtd,energy,refs-uploads}/
    ├── food/{chips,chocolate,spreads,cereal,tinned,ice-cream}/
    └── texture-fail-shots/
```

Brand folders under `food-drink` usually hold `*-print.png` / `*-flat.png`, plus `layers/` and `refs/` when present.
