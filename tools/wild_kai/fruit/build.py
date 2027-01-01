"""Build the trees and the fruit: python build.py [plant ...]

Run skins.py and sprigs.py first if their textures are missing. Writes KeybrosWildKai/Fruit/data.
"""
import pathlib
import sys

import numpy as np

sys.path.append(str(pathlib.Path(__file__).resolve().parents[2] / "aussie_wildlife"))
import p3d
import shapes
import studio
from PIL import Image
from plants import PLANTS

DATA = pathlib.Path(__file__).resolve().parents[3] / "KeybrosWildKai/Fruit/data"
ROOT = "KeybrosWildKai\\Fruit\\data\\"
WOOD = "dz\\data\\data\\penetration\\wood.rvmat"
SOFT = "dz\\data\\data\\penetration\\meatbones.rvmat"
PIXELS = 512
SKINS = {"leaf": ("{0}_leaf_ca", "{0}_leaf"), "bark": ("{0}_bark_co", "{0}_bark"), "fruit": ("{0}_raw_co", "{0}"),
         "stalk": ("stalk_co", "stalk"), "post": ("post_co", "post"), "far": ("{0}_far_ca", "{0}_far")}


def texture(name, skin):
    tex, mat = (s.format(name) for s in SKINS[skin])
    return ROOT + tex + ".paa", ROOT + mat + ".rvmat"


def rvmat(path, normal=None, shine=.2, power=20, cutout=False):
    stage = '''class Stage{}
{{
	texture="{}";
	uvSource="tex";
	class uvTransform
	{{
		aside[]={{1,0,0}};
		up[]={{0,1,0}};
		dir[]={{0,0,1}};
		pos[]={{0,0,0}};
	}};
}};
'''
    flat = "#(argb,8,8,3)color(0.5,0.5,1,1,NOHQ)"
    text = f'''ambient[]={{1,1,1,1}};
diffuse[]={{1,1,1,1}};
forcedDiffuse[]={{{"0.15,0.15,0.1,0" if cutout else "0,0,0,0"}}};
emmisive[]={{0,0,0,1}};
specular[]={{{shine},{shine},{shine},1}};
specularPower={power};
PixelShaderID="Super";
VertexShaderID="Super";
''' + ('renderFlags[]={"AlphaTest64"};\n' if cutout else "")
    text += stage.format(1, ROOT + normal + ".paa" if normal else flat)
    text += stage.format(2, "#(argb,8,8,3)color(0.5,0.5,0.5,1,DT)")
    text += stage.format(3, "#(argb,8,8,3)color(0,0,0,0,MC)")
    text += stage.format(4, "#(argb,8,8,3)color(1,1,1,1,AS)")
    text += stage.format(5, f"#(argb,8,8,3)color(1,{shine},{min(1, .2 + shine)},1,SMDI)")
    text += '''class Stage6
{
	texture="#(ai,64,64,1)fresnel(1.2,0.5)";
	uvSource="none";
};
class Stage7
{
	texture="dz\\data\\data\\env_land_co.paa";
	useWorldEnvMap="true";
	uvSource="tex";
	class uvTransform
	{
		aside[]={1,0,0};
		up[]={0,1,0};
		dir[]={0,0,1};
		pos[]={0,0,0};
	};
};
'''
    path.write_text(text, newline="\n")


def visual(name, parts, resolution, shadow):
    lod = p3d.Lod(resolution)
    for p in parts:
        v, f, n, uv = p.done()
        tex, mat = texture(name, p.skin)
        lod.add(v, f, n, uv, tex, mat, select=("cs_raw",) if p.skin == "fruit" else ())
    lod.props["lodnoshadow"] = "0" if shadow else "1"
    return lod


def show(name, parts):
    """Put meshes in the studio with their real textures."""
    for p in parts:
        v, f, n, uv = p.done()
        if p.skin == "far":
            f = f[::2]             # the back sides would shade the front ones black here; DayZ hides them
        tex = SKINS[p.skin][0].format(name)
        nrm = SKINS[p.skin][1].format(name) + "_nohq"
        img = studio.image(tex, np.asarray(Image.open(DATA / f"{tex}.png")))
        bump = DATA / f"{nrm}.png"
        normal = None
        if bump.exists():
            b = np.asarray(Image.open(bump)).copy()
            b[..., 1] = 255 - b[..., 1]          # Blender wants green up
            normal = studio.image(nrm, b)
        studio.mesh(v, f, uv * (1, -1) + (0, 1), normals=None if p.skin in ("leaf", "far") else n, image=img, normal=normal, cutout=p.skin in ("leaf", "far"),
                    gloss=.45 if p.skin == "fruit" else .3, name=p.skin)


def far(name, plant, parts):
    """The last level: the finished plant photographed from the front, the side and above, on two or three flat cards."""
    pts = np.vstack([p.done()[0] for p in parts])
    lo, hi = pts.min(0), pts.max(0)
    size = float(max(hi[1], *(hi - lo)[[0, 2]])) * 1.02
    mid = np.array(((lo[0] + hi[0]) / 2, size / 2 - .02, (lo[2] + hi[2]) / 2))
    studio.clear()
    show(name, parts)
    views = [((0, 0, 1), (0, 1, 0)), ((1, 0, 0), (0, 1, 0)), ((0, 1, 0), (0, 0, -1))]
    part = shapes.Part("far")
    pergola = plant.c["kind"] == "pergola"
    low = pergola or plant.c["kind"] == "bramble"           # the view from above only helps plants you look down on
    sheet = np.zeros((PIXELS * (2 if low else 1), PIXELS * 2, 4), np.float32)
    for i, (towards, up) in enumerate(views[:3 if low else 2]):
        shot = studio.flat(mid, towards, size, PIXELS, "far", up)
        shot[..., :3] *= .78                                # the near levels shade themselves
        y, x = (i // 2) * PIXELS, (i % 2) * PIXELS
        sheet[y:y + PIXELS, x:x + PIXELS] = shot
        up, towards = np.array(up, float), np.array(towards, float)
        right = np.cross(up, towards) * size / 2
        top = up * size / 2
        c = mid.copy()
        if i == 2:
            c[1] = plant.centre[1] + (.02 if pergola else plant.size[1] * .1)
        v = np.array([c - right - top, c + right - top, c + right + top, c - right + top])
        u0, v0, h, g = (i % 2) * .5, (i // 2) * .5, .5 if low else 1, .002
        uv = np.array([(u0 + g, v0 + h - g), (u0 + .5 - g, v0 + h - g), (u0 + .5 - g, v0 + g), (u0 + g, v0 + g)])
        out = shapes.unit(np.array([(0, .6, 0), (0, .6, 0), (0, 1, 0), (0, 1, 0)]) + .4 * (v - c) / size)
        for face, side in (((0, 1, 2, 3), 1), ((3, 2, 1, 0), -1)):
            part.add(v, [face], shapes.unit(out + towards * side * .6), uv)
    studio.save_cutout(sheet, DATA / f"{name}_far_ca.png")
    return part


def box(lod, points, index, material="", extra=()):
    v, f = p3d.hull(points)
    lod.add(v, f, shapes.smooth(v, f), None, "", material, select=(f"Component{index:02d}", *extra))


def around(a, b, r0, r1, sides=6):
    v, _, _ = studio.tube([a, b], [r0, r1], sides)
    return v


def solids(plant):
    """Trunks and posts you bump into, and the crown you point at."""
    hard = [around(a, b, r, r) for a, b, r in plant.posts if r > .03]
    limbs = [(p, r) for p, r in plant.branches if r[0] > .03]
    for p, r in limbs:
        cut = [i for i in range(len(p)) if p[i][1] < 2.0]
        for i in range(0, max(1, len(cut) - 1), 2):
            j = min(i + 2, len(p) - 1)
            hard.append(around(p[i], p[j], r[i], r[j]))
    if plant.c["kind"] == "bramble":
        d = np.random.default_rng(1).normal(size=(40, 3))
        hard.append(np.maximum(plant.centre + shapes.unit(d) * plant.size * (.5, .55, .5), (-9, 0, -9)))
    if plant.c["kind"] == "pergola":
        w, _, l = plant.size
        t = plant.centre[1]
        crown = [np.array([(x, y, z) for x in (-w, w) for y in (t - .32, t + .12) for z in (-l, l)])]
    else:
        g = np.random.default_rng(2).normal(size=(60, 3))
        pts = np.array([plant.point(d, .93) for d in g])
        floor = plant.centre[1] - plant.size[1] * (1 - plant.c["low"] * .25)
        pts[:, 1] = np.maximum(pts[:, 1], floor)
        crown = [pts]
    return hard, crown


def house(name, plant):
    hard, crown = solids(plant)
    geo, view, fire = p3d.Lod(p3d.GEOMETRY), p3d.Lod(p3d.VIEW), p3d.Lod(p3d.FIRE)
    for i, pts in enumerate(hard, 1):
        box(geo, pts, i)
        box(view, pts, i)
        box(fire, pts, i, SOFT if plant.c["kind"] == "bramble" else WOOD)
    for i, pts in enumerate(crown, len(hard) + 1):
        box(view, pts, i)
    geo.mass = 1000
    for k, v in {"class": "house", "map": "bush" if plant.c["kind"] in ("bramble", "pergola") else "tree", "dammage": "no",
                 "autocenter": "0", "prefershadowvolume": "0"}.items():
        geo.props[k] = v
    memory = p3d.Lod(p3d.MEMORY)
    memory.point("fruit", plant.centre)
    return [geo, memory, view, fire]


def plant(name):
    spec = PLANTS[name]
    shape = shapes.Plant(name, spec)
    levels = [shape.parts(i) for i in range(3)]
    lods = [visual(name, parts, i + 1, i == 2) for i, parts in enumerate(levels)]
    lods.append(visual(name, [far(name, shape, levels[0])], 4, False))
    lods += house(name, shape)
    p3d.write(DATA / f"kb_{MODEL[name]}.p3d", lods)
    report(name, lods)


MODEL = dict(feijoa="feijoa_tree", tamarillo="tamarillo_tree", lemon="lemon_tree", kiwifruit="kiwifruit_vine", blackberry="blackberry_bush")
WEIGHT = dict(feijoa=.06, tamarillo=.08, lemon=.11, kiwifruit=.09, blackberry=.06)


def item(name):
    spec = PLANTS[name]
    levels = [shapes.item(name, spec, i) for i in range(3)]
    lods = [visual(name, parts, i + 1, i == 2) for i, parts in enumerate(levels)]
    pts = np.vstack([p.done()[0] for p in levels[1] if p.skin == "fruit"])
    lo, hi = pts.min(0), pts.max(0)
    c, r = (lo + hi) / 2, float(np.linalg.norm(hi - lo) / 2)
    corner = np.array([[x, y, z] for x in (lo[0], hi[0]) for y in (lo[1], hi[1]) for z in (lo[2], hi[2])])
    geo, memory, land = p3d.Lod(p3d.GEOMETRY), p3d.Lod(p3d.MEMORY), p3d.Lod(p3d.LANDCONTACT)
    box(geo, corner, 1)
    geo.mass = WEIGHT[name]
    geo.props["autocenter"] = "0"
    for k, p in dict(invview=c + np.array((.35, .75, .55)) * r * 2.6, boundingbox_min=lo, boundingbox_max=hi,
                     ce_center=(c[0], lo[1], c[2]), ce_radius=(c[0] + r, lo[1], c[2])).items():
        memory.point(k, p)
    for x in (lo[0], hi[0]):
        for z in (lo[2], hi[2]):
            land.add([(x * .6, 0, z * .6)], [])
    view, fire = p3d.Lod(p3d.VIEW), p3d.Lod(p3d.FIRE)
    grow = (corner - c) * 1.25 + c            # a little bigger, so small fruit is easy to point at
    box(view, grow, 1)
    box(fire, corner, 1, SOFT)
    lods += [geo, memory, land, view, fire]
    p3d.write(DATA / f"kb_{name}.p3d", lods)
    report("  fruit", lods)


def report(name, lods):
    print(name, " ".join(f"{l.resolution:g}:{sum(len(f[0]) - 2 for f in l.faces)}" for l in lods), flush=True)


def shared():
    for name, p in PLANTS.items():
        rvmat(DATA / f"{name}_leaf.rvmat", f"{name}_leaf_nohq", round(p["leaf"]["gloss"] * .35, 3), 25, True)
        rvmat(DATA / f"{name}_far.rvmat", None, .03, 10, True)
        rvmat(DATA / f"{name}_bark.rvmat", f"{name}_bark_nohq", .05, 10)
        rvmat(DATA / f"{name}.rvmat", f"{name}_nohq", dict(feijoa=.18, tamarillo=.5, lemon=.35, kiwifruit=.05, blackberry=.55)[name], 60)
    rvmat(DATA / "stalk.rvmat", None, .08, 15)
    rvmat(DATA / "post.rvmat", "post_nohq", .05, 10)
    models = "".join(f'\tclass kb_{m}: Default\n\t{{\n\t\tsections[]={{"cs_raw"}};\n\t}};\n' for m in PLANTS)
    models += "".join(f"\tclass kb_{m}: Default {{}};\n" for m in MODEL.values())
    (DATA / "model.cfg").write_text('''// Read by DayZ Tools when it binarizes the models. cs_raw is the skin that changes as fruit is cooked.
class CfgSkeletons
{
	class Default
	{
		isDiscrete=1;
		skeletonInherit="";
		skeletonBones[]={};
	};
};
class CfgModels
{
	class Default
	{
		sectionsInherit="";
		sections[]={};
		skeletonName="";
	};
''' + models + "};\n", newline="\n")


if __name__ == "__main__":
    shared()
    for n in sys.argv[1:] or PLANTS:
        plant(n)
        item(n)
