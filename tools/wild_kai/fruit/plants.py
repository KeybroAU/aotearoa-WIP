"""What each plant looks like. Lengths are metres, colours are 0-255 RGB."""

# Leaf textures: length and width of one leaf, top and underside colour, outline power (higher = rounder tip), veins.
# Sprig: the twig drawn on a leaf card. card = how many metres the card covers.
PLANTS = {
    "feijoa": dict(
        name="Feijoa Tree", fruit="KB_Feijoa", stock=12, regrow=4,
        leaf=dict(length=.058, width=.031, top=(88, 116, 64), under=(168, 176, 158), tip=.55, base=.55, veins=7, gloss=.35),
        sprig=dict(card=.46, twigs=7, twig=.17, gap=.021, pairs=True, angle=52, flip=.16, bark=(132, 112, 92)),
        bark=dict(colour=(146, 124, 104), dark=(92, 76, 62), flake=.8, tile=.5),
        crown=dict(kind="bush", centre=(0, 1.72, 0), size=(1.45, 1.3, 1.4), stems=5, stem=.036, cards=430, card=.54, lumps=.20, low=.45),
        hang=dict(count=46, size=(.027, .034), drop=.03, shape="feijoa")),
    "tamarillo": dict(
        name="Tamarillo Tree", fruit="KB_Tamarillo", stock=12, regrow=4,
        leaf=dict(length=.235, width=.165, top=(96, 130, 62), under=(128, 148, 98), tip=.85, base=.33, veins=6, gloss=.18),
        sprig=dict(card=.72, twigs=0, twig=0, gap=.085, pairs=False, angle=62, flip=.06, bark=(112, 122, 78)),
        bark=dict(colour=(150, 140, 122), dark=(108, 98, 84), flake=.25, tile=.6),
        crown=dict(kind="umbrella", centre=(0, 2.15, 0), size=(1.5, .72, 1.5), stems=1, stem=.055, cards=200, card=.80, lumps=.22, low=.0),
        hang=dict(count=48, size=(.028, .040), drop=.16, shape="tamarillo", bunch=3)),
    "lemon": dict(
        name="Lemon Tree", fruit="KB_Lemon", stock=12, regrow=4,
        leaf=dict(length=.095, width=.047, top=(76, 120, 46), under=(118, 142, 76), tip=.8, base=.62, veins=9, gloss=.55),
        sprig=dict(card=.50, twigs=5, twig=.20, gap=.030, pairs=False, angle=50, flip=.08, bark=(92, 110, 58)),
        bark=dict(colour=(134, 128, 112), dark=(88, 84, 72), flake=.2, tile=.5),
        crown=dict(kind="round", centre=(0, 1.72, 0), size=(1.3, 1.18, 1.3), stems=1, stem=.07, cards=400, card=.56, lumps=.20, low=.5),
        hang=dict(count=52, size=(.032, .043), drop=.04, shape="lemon")),
    "kiwifruit": dict(
        name="Kiwifruit Vine", fruit="KB_Kiwifruit", stock=18, regrow=4,
        leaf=dict(length=.155, width=.160, top=(92, 126, 58), under=(146, 160, 118), tip=.42, base=.36, veins=6, gloss=.2),
        sprig=dict(card=.66, twigs=2, twig=.30, gap=.085, pairs=False, angle=66, flip=.08, bark=(118, 88, 60)),
        bark=dict(colour=(112, 90, 72), dark=(66, 52, 42), flake=.55, tile=.5),
        crown=dict(kind="pergola", centre=(0, 1.95, 0), size=(2.45, .16, 2.5), stems=1, stem=.06, cards=420, card=.78, lumps=.1, low=.0),
        hang=dict(count=90, size=(.025, .033), drop=.10, shape="kiwifruit", bunch=3)),
    "blackberry": dict(
        name="Blackberry Bush", fruit="KB_Blackberries", stock=10, regrow=3,
        leaf=dict(length=.072, width=.048, top=(88, 118, 58), under=(150, 162, 128), tip=.75, base=.5, veins=8, gloss=.25, saw=.10),
        sprig=dict(card=.50, twigs=6, twig=.13, gap=.045, pairs=False, angle=48, flip=.10, bark=(124, 66, 62), threes=True),
        bark=dict(colour=(122, 74, 66), dark=(78, 48, 42), flake=.1, tile=.3),
        crown=dict(kind="bramble", centre=(0, .55, 0), size=(1.55, .95, 1.25), stems=22, stem=.009, cards=480, card=.55, lumps=.22, low=.0),
        hang=dict(count=170, size=(.0125, .014), drop=.015, shape="blackberry", bunch=5, show=1.45)),
}
