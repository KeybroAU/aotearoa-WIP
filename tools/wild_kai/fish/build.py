"""Make the fish: models, textures, materials, config and loot entries for KeybrosWildKai/Fish.

    pip install numpy scipy pillow
    python build.py                 everything
    python build.py snapper eel     only these fish (their models and textures)
"""
import multiprocessing
import pathlib
import sys

import numpy as np
from scipy.interpolate import PchipInterpolator

HERE = pathlib.Path(__file__).resolve().parent
sys.path += [str(HERE), str(HERE.parents[1] / "aussie_wildlife")]
import p3d                                                       # noqa: E402  the model writer shared with the Aussie mod
import paint                                                     # noqa: E402
from species import SPECIES                                      # noqa: E402

MOD = "KeybrosWildKai\\Fish"
ROOT = HERE.parents[2] / "KeybrosWildKai" / "Fish"
DATA = ROOT / "data"
MEAT = "dz\\data\\data\\penetration\\meatbones.rvmat"
DETAIL = ((110, 30, 1), (52, 18, 2), (26, 12, 4), (12, 8, 8))     # rings, points round one side, fin step


def outline(f):
    """Back line, belly line and half thickness, with the snout rounded off to a point level with the mouth."""
    nose = (f["top"][0][1] + f["bottom"][0][1]) / 2

    def curve(points, start):
        line, (x, _) = PchipInterpolator(*zip(*points)), points[1]
        return lambda s: np.where(s < x, start + (line(x) - start) * np.sqrt(np.clip(s / x, 0, 1)), line(np.maximum(s, x)))
    top, bottom, width = curve(f["top"], nose), curve(f["bottom"], nose), curve(f["width"], 0)
    return lambda s: (top(s), bottom(s), width(s))


def tile(part, a, r):
    """Texture position in a fin tile, kept off its edges."""
    x0, w = paint.TILES[part]
    h = 96 if part == "eye" else paint.SIZE[1] - paint.BODY
    return np.stack([(x0 + paint.PAD + a * (w - 2 * paint.PAD)) / paint.SIZE[0], (paint.BODY + paint.PAD + r * (h - 2 * paint.PAD)) / paint.SIZE[1]], -1)


def grid(rows, cols):
    i, j = np.mgrid[0:rows - 1, 0:cols - 1]
    o = (i * cols + j).ravel()
    return np.concatenate([np.stack([o, o + cols, o + 1], 1), np.stack([o + 1, o + cols, o + cols + 1], 1)])


def normals(v, f):
    n = np.zeros_like(v)
    c = np.cross(v[f[:, 1]] - v[f[:, 0]], v[f[:, 2]] - v[f[:, 0]])
    for i in range(3):
        np.add.at(n, f[:, i], c)
    return n / np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-12)


class Model:
    """Parts in fish space: x back from the nose, h up, w out to the side. All in fractions of the length."""

    def __init__(self, f, rings, around, step):
        self.f, self.line, self.parts = f, outline(f), []
        self.body(rings, around)
        self.median("dorsal", f["dorsal"], 1, step)
        if f["second"]:
            self.median("second", f["second"], 1, step)
        if f["adipose"]:
            self.median("second", f["adipose"], 1, step)
        self.median("anal", f["anal"], -1, step)
        self.tail(step)
        for side in (1, -1):
            self.pair("pectoral", f["pectoral"], side, step)
            if f["pelvic"]:
                self.pair("pelvic", f["pelvic"], side, step)
            if step < 8:
                self.eye(side, step)

    def add(self, v, f, uv, double):
        """Single parts must face outwards already; double ones show from both sides."""
        n = normals(v, f)
        self.parts.append((v, f, n, uv))
        if double:
            self.parts.append((v, f[:, ::-1], -n, uv))

    def body(self, rings, around):
        end = self.f["body_end"]
        s = end * (np.linspace(0, 1, rings) ** 1.7)
        top, bottom, half = self.line(s)
        s0 = np.concatenate([[0], s])                                             # close the nose
        phi = np.linspace(0, np.pi, around)
        for side in (1, -1):
            c, hh = (top + bottom) / 2, (top - bottom) / 2
            ring = lambda c, hh, hw: np.stack([c[:, None] + hh[:, None] * np.cos(phi), side * hw[:, None] * np.sin(phi) ** .92], -1)
            r = ring(np.concatenate([c[:1], c]), np.concatenate([hh[:1] * .05, hh]), np.concatenate([half[:1] * .05, half]))
            v = np.concatenate([np.broadcast_to(s0[:, None, None], r.shape[:2] + (1,)), r], -1).reshape(-1, 3)
            uv = np.stack(np.broadcast_arrays(s0[:, None] / end, (phi / np.pi * (paint.BODY - 4) + 2)[None] / paint.SIZE[1]), -1).reshape(-1, 2)
            f = grid(len(s0), around)
            n = normals(v, f)
            if (n[:, 2] * side).sum() < 0:
                f, n = f[:, ::-1], -n
            seam = np.abs(v[:, 2]) < 1e-6                                         # both sides agree along the back and belly
            n[seam, 2] = 0
            n /= np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-9)
            self.parts.append((v, f, n, uv))

    def surface(self, x, h):
        top, bottom, half = (float(q) for q in self.line(x))
        k = np.clip((h - (top + bottom) / 2) / ((top - bottom) / 2), -1, 1)
        return half * np.sqrt(1 - k * k) ** .92

    def median(self, part, spec, up, step):
        s0, s1, shape, lean, rays, spiny = spec
        na, nr = max(5, int(min(rays * 2, 70) / step) + 1), max(2, 6 // step)
        a, r = np.linspace(0, 1, na), np.linspace(0, 1, nr)
        x = s0 + (s1 - s0) * a
        top, bottom, _ = self.line(x)
        edge = top if up > 0 else bottom
        tall = PchipInterpolator(*zip(*shape))(a)
        if step == 1:
            cut = np.abs(np.sin(a * rays * np.pi))
            tall = tall * (1 - (.16 if spiny else .035) * cut * (a < (.62 if part == "dorsal" else 1)))
        lean = np.radians(lean + 14 * a)
        d = np.stack([np.sin(lean), up * np.cos(lean)], -1)
        v = np.zeros((nr, na, 3))
        reach = r[:, None] * (tall + .008)
        v[..., 0] = x + d[:, 0] * reach
        v[..., 1] = edge - up * .008 + d[:, 1] * reach
        v[..., 2] = .0035 * np.sin(a * 9 + 1) * r[:, None] * tall / .05                 # a slight wave
        self.add(v.reshape(-1, 3), grid(nr, na), tile(part, *np.broadcast_arrays(a[None], r[:, None])).reshape(-1, 2), True)

    def tail(self, step):
        end = self.f["body_end"]
        length, half, fork = self.f["tail"]
        na, nr = max(5, 32 // step + 1), max(2, 8 // step)
        a, r = np.linspace(-1, 1, na), np.linspace(0, 1, nr)
        top, bottom, _ = self.line(end)
        tip_x = end + length * (1 - fork * (1 - np.abs(a) ** 1.35)) * (1 - .05 * np.abs(a) ** 8)
        tip_h = half * np.sin(a * np.pi / 2 * .96) ** 1 * (.9 + .1 * np.abs(a))
        base_h = (top + bottom) / 2 + (top - bottom) / 2 * a * .96
        v = np.zeros((nr, na, 3))
        q = r[:, None]
        v[..., 0] = (end - .012) * (1 - q) + tip_x * q
        v[..., 1] = base_h * (1 - q) + tip_h * q + (tip_h - base_h) * .18 * np.sin(q * np.pi)
        v[..., 2] = .006 * np.sin(a * 4) * q * half / .12
        self.add(v.reshape(-1, 3), grid(nr, na), tile("tail", *np.broadcast_arrays((a[None] + 1) / 2, q)).reshape(-1, 2), True)

    def pair(self, part, spec, side, step):
        x, h, base, length, down, spread, out, rays = spec
        na, nr = max(4, int(rays * 2 / step) + 1), max(2, 6 // step)
        a, r = np.linspace(0, 1, na), np.linspace(0, 1, nr)
        bx, bh = x + .25 * base * (a - .5), h + base * (.5 - a)
        ang = np.radians(down + spread * (a - .5) * 2)
        if part == "pelvic":
            shape = 1 - .45 * a ** 1.4
        elif spread > 50:
            shape = .72 + .28 * np.sin(np.pi * np.clip(a * .95 + .1, 0, 1))                    # the gurnard's fan
        else:
            shape = .45 + .55 * np.exp(-((a - .18) / .42) ** 2)
        if step == 1:
            shape = shape * (1 - .04 * np.abs(np.sin(a * rays * np.pi)))
        open_ = np.radians(out if side > 0 else min(out, 6))                               # the side it lies on is pressed flat
        d = np.stack([np.cos(ang) * np.cos(open_), -np.sin(ang) * np.cos(open_), np.full(na, side * np.sin(open_))], -1)
        w0 = np.array([self.surface(px, ph) for px, ph in zip(bx, bh)])
        v = np.zeros((nr, na, 3))
        q = r[:, None, None]
        v[:] = np.stack([bx, bh, side * (w0 - .003)], -1)[None] + d[None] * q * (length * shape)[None, :, None]
        v[..., 2] += side * .004 * np.sin(a * 7)[None] * r[:, None]
        for i in range(1, nr):                                                             # never through the body
            for j in range(na):
                p = v[i, j]
                if p[0] < self.f["body_end"]:
                    top, bottom, _ = self.line(p[0])
                    if bottom < p[1] < top:
                        v[i, j, 2] = side * max(side * p[2], self.surface(p[0], p[1]) + .0035)
        self.add(v.reshape(-1, 3), grid(nr, na), tile(part, *np.broadcast_arrays(a[None], r[:, None])).reshape(-1, 2), True)

    def eye(self, side, step):
        x, h, size = self.f["eye"]
        e = .004
        w = self.surface(x, h)
        n = np.array([-(self.surface(x + e, h) - self.surface(x - e, h)) / (2 * e), -(self.surface(x, h + e) - self.surface(x, h - e)) / (2 * e), 1.0])
        n[:2] = np.clip(n[:2], -.7, .7)
        n /= np.linalg.norm(n)
        t = np.cross([0, 1, 0], n)
        t /= np.linalg.norm(t)
        b = np.cross(n, t)
        m, k = (24, 6) if step == 1 else (10, 3)
        th = np.linspace(0, 2 * np.pi, m + 1)
        r = np.linspace(0, 1, k)
        rr, tt = np.meshgrid(r, th, indexing="ij")
        rise = .34 * size * np.sqrt(np.maximum(1 - (rr * .98) ** 2, 0)) - .10 * size
        v = np.array([x, h, w]) + (rr * np.cos(tt) * size)[..., None] * t + (rr * np.sin(tt) * size)[..., None] * b + rise[..., None] * n
        v[..., 2] *= side
        uv = tile("eye", (rr * np.cos(tt) + 1) / 2, (1 - rr * np.sin(tt)) / 2).reshape(-1, 2)
        v, f = v.reshape(-1, 3), grid(k, m + 1)
        nn = normals(v, f)
        if nn[:, 2].sum() * side < 0:
            f, nn = f[:, ::-1], -nn
        self.parts.append((v, f, nn, uv))

    def world(self):
        """Lying on its side on the ground with a little bend, head to +X."""
        L = self.f["length"]
        out = []
        low = min(p[0][:, 2].min() for p in self.parts[:2]) * L
        for v, f, n, uv in self.parts:
            mid = v[:, 0] - .45
            bend = .16 * mid ** 2
            y = v[:, 2] * L - low
            lie = np.clip(y / (-low), 0, 1)
            y = np.maximum(y, .0015 + .002 * lie)
            tip = np.clip((v[:, 0] - .55) / .45, 0, 1) ** 1.5                                # the tail sinks to the ground
            y -= tip * np.maximum(y.min(), 0) * 0 + tip * (-low) * .80 * np.clip(y / max(-low, 1e-6), 0, 1)
            p = np.stack([-(v[:, 0] - .5) * L, np.maximum(y, .001), (v[:, 1] + bend) * L], 1)
            q = np.stack([-n[:, 0], n[:, 2], n[:, 1]], 1)
            # (x, h, w) to (-x, w, h) keeps handedness, so faces stay the right way out
            out.append((p, f, q, uv))
        return out


def hull_lod(resolution, v, material, mass=None):
    i = np.arange(40) + .5
    phi, th = np.arccos(1 - i / 20), np.pi * (1 + 5 ** .5) * i
    d = np.stack([np.cos(th) * np.sin(phi), np.cos(phi), np.sin(th) * np.sin(phi)], 1)
    c = (v.max(0) + v.min(0)) / 2
    size = np.maximum(v.max(0) - v.min(0), 1e-3)
    hv, hf = p3d.hull(v[np.unique((d @ ((v - c) / size).T).argmax(1))])
    lod = p3d.Lod(resolution)
    lod.add(hv, hf, normals(hv, np.array(hf)), None, "", material, select=("component01",))
    if mass:
        lod.mass = mass
        lod.props["autocenter"] = "0"
    return lod


def finish(path, visuals, body, mass):
    """Add the collision, memory and ground parts that every item needs."""
    lo, hi = body.min(0), body.max(0)
    c, r = (lo + hi) / 2, np.linalg.norm(hi - lo) / 2
    for i, lod in enumerate(visuals):
        lod.props["lodnoshadow"] = "0" if i == 2 else "1"
    mem = p3d.Lod(p3d.MEMORY)
    eye = np.array((0, 1, .12))
    for name, p in dict(invview=c + eye / np.linalg.norm(eye) * r * 2.2, boundingbox_min=lo, boundingbox_max=hi, ce_center=(c[0], lo[1], c[2]), ce_radius=(c[0] + r, lo[1], c[2])).items():
        mem.point(name, p)
    mem.props["autocenter"] = "0"
    ground = p3d.Lod(p3d.LANDCONTACT)
    ground.add([(0, 0, 0)], [])
    p3d.write(path, visuals + [hull_lod(p3d.GEOMETRY, body, "", mass), mem, ground, hull_lod(p3d.VIEW, body, ""), hull_lod(p3d.FIRE, body, MEAT)])
    print(path.name, " ".join(f"{l.resolution:g}:{len(l.points)}p/{len(l.faces)}f" for l in visuals), "size", np.round(hi - lo, 3))


def fish_model(name, f):
    visuals, body = [], None
    for i, detail in enumerate(DETAIL):
        lod = p3d.Lod(i + 1)
        parts = Model(f, *detail).world()
        for v, t, n, uv in parts:
            lod.add(v, t, n, uv, f"{MOD}\\data\\{name}_co.paa", f"{MOD}\\data\\{name}.rvmat", select=("camo",))
        if i == 1:
            body = np.vstack([parts[0][0], parts[1][0]])
        visuals.append(lod)
    finish(DATA / f"{name}.p3d", visuals, body, f["kg"])


def fillet_model(name="fillet", length=.215, width=.082, thick=.021):
    visuals = []
    for i, (na, nb) in enumerate(((21, 44), (13, 24), (9, 12), (5, 6))):
        a, b = np.linspace(-1, 1, na), np.linspace(0, 1, nb)
        shape = PchipInterpolator([0, .05, .2, .5, .8, .95, 1], [.45, .72, .98, 1, .66, .40, .22])(b)
        depth = PchipInterpolator([0, .06, .25, .6, .9, 1], [.35, .8, 1, .8, .45, .2])(b)
        aa, bb = np.meshgrid(a, b)
        x = (.5 - bb) * length
        z = aa * shape[:, None] * width / 2 + .006 * np.sin(bb * 3)
        top = .0015 + thick * depth[:, None] * (1 - np.abs(aa) ** 2.6) ** .6 * (1 - .10 * np.exp(-(aa / .12) ** 2))
        lod = p3d.Lod(i + 1)
        f = grid(nb, na)
        for y, flip, side in ((top, False, 0), (np.full_like(top, .001), True, .5)):
            v = np.stack([x, y, z], -1).reshape(-1, 3)
            n = normals(v, f)
            g, n = (f, n) if (n[:, 1].sum() > 0) != flip else (f[:, ::-1], -n)
            uv = np.stack([side + .25 + aa * .235, .02 + bb * .96], -1).reshape(-1, 2)
            lod.add(v, g, n, uv, f"{MOD}\\data\\fillet_white_raw_co.paa", f"{MOD}\\data\\fillet_raw.rvmat", select=("camo",))
        visuals.append(lod)
        if i == 1:
            body = np.array(lod.points)
    finish(DATA / f"{name}.p3d", visuals, body, .3)


def rvmat(path, normal, shine, specular, power, tint=(1, 1, 1)):
    stage = 'class Stage{}\n{{\n\ttexture="{}";\n\tuvSource="tex";\n\tclass uvTransform\n\t{{\n\t\taside[]={{1,0,0}};\n\t\tup[]={{0,1,0}};\n\t\tdir[]={{0,0,1}};\n\t\tpos[]={{0,0,0}};\n\t}};\n}};\n'
    t = ",".join(f"{x:g}" for x in tint)
    text = (f"ambient[]={{{t},1}};\ndiffuse[]={{{t},1}};\nforcedDiffuse[]={{0,0,0,0}};\nemmisive[]={{0,0,0,1}};\n"
            f"specular[]={{{specular},{specular},{specular},1}};\nspecularPower={power};\nPixelShaderID=\"Super\";\nVertexShaderID=\"Super\";\n")
    text += stage.format(1, normal) + stage.format(2, "#(argb,8,8,3)color(0.5,0.5,0.5,1,DT)") + stage.format(3, "#(argb,8,8,3)color(0,0,0,0,MC)")
    text += stage.format(4, "#(argb,8,8,3)color(1,1,1,1,AS)") + stage.format(5, shine)
    text += 'class Stage6\n{\n\ttexture="#(ai,64,64,1)fresnel(1.3,0.6)";\n\tuvSource="none";\n};\n'
    text += stage.format(7, "dz\\data\\data\\env_land_co.paa").replace('\tuvSource="tex";', '\tuseWorldEnvMap="true";\n\tuvSource="tex";')
    path.write_text(text, newline="\n")


def one(name):
    f = SPECIES[name]
    fish_model(name, f)
    paint.texture(name, f, outline(f), DATA)
    normal, shine = f"{MOD}\\data\\{name}_nohq.paa", f"{MOD}\\data\\{name}_smdi.paa"
    rvmat(DATA / f"{name}.rvmat", normal, shine, .8, 60)
    rvmat(DATA / f"{name}_rotten.rvmat", normal, "#(argb,8,8,3)color(1,0.10,0.25,1,SMDI)", .15, 15, (.62, .64, .46))


def main(only):
    DATA.mkdir(parents=True, exist_ok=True)
    wanted = [n for n in SPECIES if not only or n in only]
    with multiprocessing.Pool(min(4, len(wanted))) as pool:
        pool.map(one, wanted)
    if only:
        return
    fillet_model()
    for stage in paint.STAGES:
        for kind in paint.FLESH:
            gloss = paint.fillet(kind, stage, DATA)
        rvmat(DATA / f"fillet_{stage}.rvmat", f"{MOD}\\data\\fillet_nohq.paa", f"#(argb,8,8,3)color(1,{gloss * .7:.2f},{.2 + gloss * .6:.2f},1,SMDI)", round(gloss, 2), 40)
    import config
    config.write(ROOT)


if __name__ == "__main__":
    main(sys.argv[1:])
