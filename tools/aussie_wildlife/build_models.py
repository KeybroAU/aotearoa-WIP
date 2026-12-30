"""Build the koala, drop bear and yowie: models, textures and dead bodies.

    pip install bpy numpy scipy scikit-image xatlas fast-simplification pillow opencv-python-headless
    python build_models.py [koala dropbear yowie]

Writes .p3d sources and .png textures into KeybrosAussieWildlife/data. The .png files become .paa,
and the .p3d files get their skeletons, when build.ps1 runs on a PC with DayZ Tools.
"""
import pathlib
import sys

import bpy
import numpy as np

import animals
import mesh
import p3d
import skins

REPO = pathlib.Path(__file__).resolve().parents[2]
MOD = "KeybrosAussieWildlife"
DATA = REPO / MOD / "data"
FUR_RVMAT = "dz\\animals\\sus_scrofa\\data\\wild_boar_fur_sh.rvmat"   # what Kiwi DE's kunekune uses

SPEC = dict(
    koala=dict(make=lambda: animals.koala(), base=skins.koala_base, skin=skins.koala_skin, faces=(9000, 4600, 2200, 1000),
               cards=(2600, 1300, 500, 0), length=.034, width=.034, lift=.42, segments=1, tau=.013,
               tones=[[108, 104, 101], [82, 78, 76], [176, 170, 160], [122, 110, 100]], strength=1.5, hair=(.024, 2.4), droop=.0, curl=.5),
    dropbear=dict(make=lambda: animals.koala(True), base=skins.koala_base, skin=skins.koala_skin, faces=(10500, 5200, 2500, 1100),
                  cards=(2900, 1400, 500, 0), length=.050, width=.042, lift=.45, segments=1, tau=.016,
                  tones=[[88, 76, 68], [56, 48, 45], [150, 134, 116], [112, 78, 54]], strength=1.7, hair=(.032, 2.6), droop=.1, curl=.6),
    yowie=dict(make=animals.yowie, base=skins.yowie_base, skin=skins.yowie_skin, faces=(11000, 5400, 2600, 1200),
               cards=(3400, 1700, 600, 0), length=.150, width=.085, lift=.30, segments=2, tau=.022,
               tones=[[84, 59, 43], [52, 38, 30], [118, 93, 70], [104, 75, 53]], strength=1.9, hair=(.080, 2.6), droop=.35, curl=1.0))


def decimate(v, f, uv, target):
    """Blender's collapse keeps the unwrap intact, so every level of detail shares one texture."""
    me = bpy.data.meshes.new("m")
    me.from_pydata(v.tolist(), [], f.tolist())
    layer = me.uv_layers.new(name="uv")
    layer.data.foreach_set("uv", uv[f.ravel()].astype(np.float32).ravel())
    ob = bpy.data.objects.new("m", me)
    bpy.context.scene.collection.objects.link(ob)
    import bmesh
    bm = bmesh.new()
    bm.from_mesh(me)
    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=1e-6)
    bm.to_mesh(me)
    bm.free()
    mod = ob.modifiers.new("d", "DECIMATE")
    mod.ratio = min(1.0, target / len(me.polygons))
    mod.use_collapse_triangulate = True
    done = ob.evaluated_get(bpy.context.evaluated_depsgraph_get()).to_mesh()
    done.calc_loop_triangles()
    n = len(done.loop_triangles)
    loops, verts = np.empty(n * 3, int), np.empty(n * 3, int)
    done.loop_triangles.foreach_get("loops", loops)
    done.loop_triangles.foreach_get("vertices", verts)
    co = np.empty(len(done.vertices) * 3, np.float32)
    done.vertices.foreach_get("co", co)
    luv = np.empty(len(done.loops) * 2, np.float32)
    done.uv_layers[0].data.foreach_get("uv", luv)
    bpy.data.objects.remove(ob)
    return co.reshape(-1, 3).astype(float), verts.reshape(-1, 3), luv.reshape(-1, 2)[loops].reshape(-1, 3, 2)


class Animal:
    def __init__(self, name):
        self.name, self.spec = name, SPEC[name]
        self.shape = self.spec["make"]()
        self.parts = self.shape["parts"]
        v, f = mesh.extract(self.parts, self.shape["voxel"], self.shape["k"], self.shape["carve"])
        f = mesh.orient(v, f)
        self.fine = v, f
        v, f = mesh.simplify(v, f, self.spec["faces"][0])
        f = mesh.orient(v, f)
        vmap, f, uv = mesh.unwrap(v, f, 2048)
        self.v, self.f, self.uv = v[vmap], f, uv
        self.n = self.smooth_normals(self.v, self.f)
        corner = self.v[self.f]
        area = np.linalg.norm(np.cross(corner[:, 1] - corner[:, 0], corner[:, 2] - corner[:, 0]), axis=1)
        self.rows = skins.palette(self.spec["base"](corner.mean(1), self.n[self.f].mean(1), self.shape), area)

    @staticmethod
    def smooth_normals(v, f):
        """Normals shared across unwrap seams."""
        _, first, inv = np.unique(np.round(v, 6), axis=0, return_index=True, return_inverse=True)
        inv = inv.ravel()
        return mesh.normals(v[first], inv[f])[inv]

    def textures(self, size=4096):
        kinds = sorted({p.skin for p in self.parts})

        def unpack(t):
            p = t[:, :3].astype(np.float32)
            n = t[:, 3:6] / np.maximum(np.linalg.norm(t[:, 3:6], axis=1, keepdims=True), 1e-6)
            s = {k: np.empty(len(p), np.float32) for k in kinds}
            for i in range(0, len(p), 200000):
                j = slice(i, i + 200000)
                for k, w in mesh.skin_weights(self.parts, p[j]).items():
                    s[k][j] = w
            return p, n, s, self.shape

        attrs = np.hstack([self.v, self.n, mesh.flow(self.parts, self.v, self.n)]).astype(np.float32)
        co, nohq, smdi, _ = skins.bake(self.v, self.uv, self.f, size, attrs, unpack, self.spec["skin"], self.spec["strength"],
                                         *self.spec["hair"])
        out = DATA / self.name
        out.mkdir(parents=True, exist_ok=True)
        co.save(out / f"{self.name}_co.png")
        nohq.resize((size // 2, size // 2), skins.Image.LANCZOS).save(out / f"{self.name}_nohq.png")
        smdi.resize((512, 512)).save(out / f"{self.name}_smdi.png")
        fur = skins.fur_atlas(self.rows, curl=self.spec["curl"])
        fur.save(out / f"{self.name}_fur_ca.png")
        return co, nohq, smdi, fur

    def fur(self, count, seed=1):
        """Fur cards as (points, normals, faces, uv, root points)."""
        v, f, n, s = self.v, self.f, self.n, self.spec
        kinds = mesh.skin_weights(self.parts, v, .012)
        cover = np.clip(kinds["fur"] * 1.6 - .6, 0, 1)
        length = np.ones(len(v))
        width = np.ones(len(v))
        lift = np.ones(len(v))
        if self.name == "yowie":
            q = v - self.shape["head"]
            length *= np.interp(v[:, 1], [.15, .5, .95, 1.1, 1.3, 1.5, 1.7, 1.85, 2.05], [.75, .95, .95, .72, .80, 1.1, .95, .55, .45])
            chin = (q[:, 1] < -.06) & (q[:, 1] > -.2) & (q[:, 2] < -.02)
            length[chin] *= 1.0
            lift *= np.interp(v[:, 1], [.9, 1.1, 1.35, 1.5], [1, .6, .7, 1])       # lies flat round the waist
            cover = cover * np.interp(v[:, 1], [.1, .3, .9, 1.15, 1.35, 1.7, 1.9], [.9, 1, 1.15, 1.6, 1.25, 1.6, 2.4])
            width *= np.interp(v[:, 1], [1.6, 1.85], [1, .55])
        else:
            q = (v - self.shape["head"]) / self.shape["hs"]
            ear = (np.abs(q[:, 0]) > .085) & (q[:, 1] > .02)
            face = (q[:, 2] > .03) & (q[:, 1] > -.09) & ~ear
            length = np.where(ear, 1.35, np.where(face, .38, 1.0))
            width = np.where(face, .45, np.where(ear, .8, 1.0))
            lift = np.where(ear, 1.7, np.where(face, .6, 1.0))
            cover = cover * np.where(ear, 3.2, np.where(face, .9, 1.0))
            # a ruff, so no gap opens at the neck when the head turns
            ruff = np.exp(-((np.linalg.norm(q, axis=1) - .135) / .03) ** 2) * (q[:, 2] < .02) * ~ear
            cover, length = cover * (1 + .9 * ruff), length * (1 + .35 * ruff)
            paw = v[:, 1] < .06
            length = np.where(paw, length * .4, length)
            cover = np.where(paw, cover * .4, cover)
        d = mesh.flow(self.parts, v, n)
        root, nn, rows, tri, bary, rng = mesh.cards(
            v, f, n, d, cover, length * s["length"], width * s["width"], count, lift * s["lift"], s["segments"], seed, s["droop"])
        colour = s["base"](root, nn, self.shape)
        palette = self.rows
        colour = colour + rng.normal(0, 5, (count, 1))          # neighbours differ a little
        row = np.linalg.norm(colour[:, None] - palette[None], axis=2).argmin(1)
        tile = rng.integers(0, skins.TILES, count)
        flip = rng.integers(0, 2, count)
        pts, uvs, nor = [], [], []
        for a, b, t in rows:
            for side, x in ((a, 0.0), (b, 1.0)):
                pts.append(side)
                xx = np.where(flip == 1, 1 - x, x)
                uvs.append(np.stack(skins.card_uv(row, tile, len(palette), xx, t), 1))
                nor.append(nn)
        k = len(pts)
        pts, uvs, nor = (np.stack(z, 1).reshape(count * k, -1) for z in (pts, uvs, nor))
        faces = []
        for i in range(count):
            for s0 in range(0, k - 2, 2):
                o = i * k + s0
                for t in ((o, o + 2, o + 1), (o + 1, o + 2, o + 3)):
                    faces += [t, t[::-1]]
        return pts, nor, np.array(faces), uvs, np.repeat(root, k, 0)

    def weights(self, v):
        names, w = mesh.bone_weights(self.parts, v, self.spec["tau"])
        return {n: w[:, i] for i, n in enumerate(names)}


def visual(a, level, pose=None, skinned=True):
    """One visual level of detail. pose: moves points and normals, used for the dead bodies."""
    lod = p3d.Lod(level + 1)
    tex = f"{MOD}\\data\\{a.name}\\{a.name}"
    if level == 0:
        v, f, uv = a.v, a.f, a.uv
        n = a.n
    else:
        base, tris, luv = decimate(a.v, a.f, a.uv, a.spec["faces"][level])
        nb = mesh.normals(base, tris)
        v, n = base[tris].reshape(-1, 3), nb[tris].reshape(-1, 3)
        uv, f = luv.reshape(-1, 2), np.arange(len(tris) * 3).reshape(-1, 3)
        key, inv = np.unique(np.round(np.hstack([v, uv]), 5), axis=0, return_index=True, return_inverse=True)[1:]
        inv = inv.ravel()
        v, n, uv, f = v[key], n[key], uv[key], inv[f]
        f = f[(f[:, 0] != f[:, 1]) & (f[:, 1] != f[:, 2]) & (f[:, 0] != f[:, 2])]
    w = a.weights(v)
    vp, np_ = pose(v, n, w) if pose else (v, n)
    lod.add(vp, f, np_, uv, tex + "_co.paa", tex + ".rvmat", w if skinned else None, select=("camo",))
    count = a.spec["cards"][level]
    if count:
        pts, nor, faces, uvs, root = a.fur(count)
        w = a.weights(root)
        pp, pn = pose(pts, nor, w) if pose else (pts, nor)
        lod.add(pp, faces, pn, uvs, tex + "_fur_ca.paa", FUR_RVMAT, w if skinned else None, select=("fur",))
    lod.props["lodnoshadow"] = "1" if level < 3 else "0"   # DayZ gives up on shadows from more than about 4000 faces
    lod.props["autocenter"] = "0"
    return lod


if __name__ == "__main__":
    sys.modules["build_models"] = sys.modules["__main__"]
    import assemble
    bpy.ops.wm.read_factory_settings(use_empty=True)
    for name in sys.argv[1:] or SPEC:
        assemble.build(name)
