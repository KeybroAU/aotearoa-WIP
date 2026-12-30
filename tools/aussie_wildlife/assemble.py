"""Put the finished animals, dead bodies and pelts into .p3d files."""
import numpy as np

import animals
import build_models as B
import mesh
import p3d
import skins

FLESH = "dz\\data\\data\\penetration\\meatbones.rvmat"
FOX_HIT = [("Head", ("head", "jaw", "lear", "rear"), "zone_head"), ("neck2", ("neck1", "neck2"), "zone_neck"),
           ("chest", ("chest", "lflegcollarbone", "rflegcollarbone"), "zone_chest"),
           ("Spine1", ("spine1", "spine2"), "zone_belly"), ("Pelvis", ("pelvis",), "zone_pelvis")]
for _s in "lr":
    FOX_HIT += [(_s + "fleg1", (_s + "fleg1",), "zone_legs"), (_s + "fleg2", (_s + "fleg2", _s + "fleg3", _s + "flegankle"), "zone_legs"),
                (_s + "bleg1", (_s + "bleg1",), "zone_legs"), (_s + "bleg2", (_s + "bleg2", _s + "bleg3", _s + "blegankle"), "zone_legs")]
MAN_HIT = [("Head", ("Head",), "dmgzone_head"), ("Neck", ("Neck", "Neck1"), "dmgzone_head"),
           ("Spine3", ("Spine3", "LeftShoulder", "RightShoulder"), "dmgzone_torso"), ("Spine1", ("Spine1", "Spine2"), "dmgzone_torso"),
           ("Pelvis", ("Pelvis", "Spine"), "dmgzone_torso")]
for _s, _z in (("Left", "left"), ("Right", "right")):
    MAN_HIT += [(_s + "Arm", (_s + "Arm", _s + "ArmRoll"), f"dmgzone_{_z}arm"), (_s + "ForeArm", (_s + "ForeArm", _s + "ForeArmRoll"), f"dmgzone_{_z}arm"),
                (_s + "Hand", tuple([_s + "Hand"] + [n for n in animals.MAN if n.startswith(_s + "Hand")]), f"dmgzone_{_z}arm"),
                (_s + "UpLeg", (_s + "UpLeg", _s + "UpLegRoll"), f"dmgzone_{_z}leg"), (_s + "Leg", (_s + "Leg", _s + "LegRoll"), f"dmgzone_{_z}leg"),
                (_s + "Foot", (_s + "Foot", _s + "ToeBase"), f"dmgzone_{_z}leg")]


def hulls(a, table, posed=None):
    """One convex shape for each hit zone, from the points its bones control."""
    w = a.weights(a.v)
    v = posed if posed is not None else a.v
    out = []
    for bone, group, zone in table:
        total = sum(w[g] for g in group if g in w)
        pts = v[total > .5]
        hv, hf = p3d.hull(pts)
        if len(hf) > 56:   # keep only the points that matter
            d = fib(32)
            hv, hf = p3d.hull(hv[np.unique((d @ hv.T).argmax(1))])
        out.append((bone, zone, hv, hf))
    return out


def fib(n):
    i = np.arange(n) + .5
    phi, th = np.arccos(1 - 2 * i / n), np.pi * (1 + 5 ** .5) * i
    return np.stack([np.cos(th) * np.sin(phi), np.cos(phi), np.sin(th) * np.sin(phi)], 1)


def hit_lod(resolution, shapes, material, skinned=True):
    lod = p3d.Lod(resolution)
    for i, (bone, zone, v, f) in enumerate(shapes, 1):
        names = [f"component{i:02d}"] + ([bone, zone] if skinned else [])
        lod.add(v, f, mesh.normals(v, np.array(f)), None, "", material, select=names)
    return lod


def solid(points, mass, props):
    lod = p3d.Lod(p3d.GEOMETRY)
    v, f = p3d.hull(points[np.unique((fib(40) @ (points - points.mean(0)).T).argmax(1))])
    lod.add(v, f, mesh.normals(v, np.array(f)), select=("component01",))
    lod.mass = mass
    lod.props.update(props)
    return lod


def memory(points):
    lod = p3d.Lod(p3d.MEMORY)
    for name, p in points.items():
        lod.point(name, p)
    lod.props["autocenter"] = "0"
    return lod


def ground():
    lod = p3d.Lod(p3d.LANDCONTACT)
    lod.add([(0, 0, 0)], [])
    return lod


def item_memory(v, eye):
    lo, hi = v.min(0), v.max(0)
    c = (lo + hi) / 2
    r = np.linalg.norm((hi - lo) / 2)
    return memory(dict(invview=c + np.array(eye) * r * 2.2, boundingbox_min=lo, boundingbox_max=hi,
                       ce_center=(c[0], lo[1], c[2]), ce_radius=(c[0] + r, lo[1], c[2])))


def skin_pose(joints, parent, turns, final=None):
    """Bend a skeleton: turns is {bone: 3x3 rotation}. Returns a function for points, normals, weights."""
    done = {}

    def world(b):
        if b == "":
            return np.eye(3), np.zeros(3)
        if b not in done:
            R, t = world(parent[b])
            j = np.array(joints[b], float)
            L = turns.get(b, np.eye(3))
            done[b] = R @ L, R @ (j - L @ j) + t
        return done[b]

    def pose(v, n, w):
        vo, no = np.zeros_like(v), np.zeros_like(n)
        for b, x in w.items():
            R, t = world(b)
            vo += x[:, None] * (v @ R.T + t)
            no += x[:, None] * (n @ R.T)
        if final:
            vo, no = final(vo, no)
        return vo, no / np.maximum(np.linalg.norm(no, axis=1, keepdims=True), 1e-9)

    return pose


def lying(a):
    """Limp on its right side."""
    R = animals.rot
    turns = dict(head=R(12, 0, 14), neck1=R(10, 0, 8), jaw=R(14), lfleg1=R(-20), lfleg2=R(-28), rfleg1=R(-34), rfleg2=R(-12),
                 lbleg1=R(-30), lbleg2=R(26), rbleg1=R(-12), rbleg2=R(14), spine2=R(6))
    side = R(0, 0, 82)
    base = skin_pose(animals.FOX, animals.FOX_PARENT, turns)
    bv, _ = base(a.v, a.n, a.weights(a.v))
    bv = bv @ side.T
    low, mid = np.percentile(bv[:, 1], .5), (bv.max(0) + bv.min(0)) / 2
    shift = np.array((-mid[0], -low, -mid[2]))

    def final(v, n):
        v = v @ side.T + shift
        v[:, 1] = np.maximum(v[:, 1], .004)   # the underside settles on the ground
        return v, n @ side.T

    return skin_pose(animals.FOX, animals.FOX_PARENT, turns, final)


def build(name):
    a = B.Animal(name)
    a.textures()
    lods = [B.visual(a, i) for i in range(4)]
    man = name == "yowie"
    shapes = hulls(a, MAN_HIT if man else FOX_HIT)
    lods.append(solid(a.v, dict(koala=9, dropbear=60, yowie=180)[name], {"class": "man", "prefershadowvolume": "1", "autocenter": "0"}))
    if man:
        J = animals.MAN
        pts = {k: v for k, v in J.items() if "Roll" not in k and "Hand" not in k[-8:]}
        pts.update(LeftHand=J["LeftHand"], RightHand=J["RightHand"], aimpoint=(0, 1.35, -.2), aiming_axis=(0, 1.35, 0),
                   head_axis=(0, 1.63, 0), pilot=(0, 1.86, -.2), camera=(0, 1.0, 0), footstepl=(.165, 0, .02), footstepr=(-.165, 0, .02),
                   leaning_axis=(0, 1.0, 0))
        lods.append(memory(pts))
    else:
        h = a.shape["head"]
        lods.append(memory(dict(aimpoint=(0, .3, 0), Camera=h, Head=h, pilot=h + (0, 0, .12), Spine2=(0, .32, 0), Pelvis=(0, .32, -.17),
                                EntityPosition=(0, 0, 0))))
    lods += [ground(), hit_lod(p3d.VIEW, shapes, ""), hit_lod(p3d.FIRE, shapes, FLESH)]
    p3d.write(B.DATA / f"{name}.p3d", lods)
    report(name, lods)
    if not man:
        pose = lying(a)
        dead = [B.visual(a, i, pose, skinned=False) for i in range(4)]
        pv, _ = pose(a.v, a.n, a.weights(a.v))
        flat = hulls(a, FOX_HIT, pv)
        dead += [solid(pv, dict(koala=9, dropbear=60)[name], {"autocenter": "0"}), item_memory(pv, (.35, .9, .35)), ground(),
                 hit_lod(p3d.VIEW, flat, "", False), hit_lod(p3d.FIRE, flat, FLESH, False)]
        p3d.write(B.DATA / f"{name}_dead.p3d", dead)
        report(name + "_dead", dead)
    pelt(a)


def report(name, lods):
    print(name, " ".join(f"{l.resolution:g}:{len(l.points)}p/{len(l.faces)}f" for l in lods))


# --- pelts ---------------------------------------------------------------------------------------

def pelt(a):
    """A skinned hide lying flat: fur side up, leather underneath."""
    size = dict(koala=(.36, .46), dropbear=(.52, .68), yowie=(.72, .92))[a.name]
    rng = np.random.default_rng(len(a.name))
    n = 96
    th = np.linspace(0, 2 * np.pi, n, endpoint=False)
    legs = [(.62, .34), (np.pi - .62, .34), (np.pi + .66, .30), (2 * np.pi - .66, .30), (np.pi / 2, .16)]
    r = .72 + sum(k * np.exp(-(np.angle(np.exp(1j * (th - t))) / .17) ** 2) for t, k in legs)
    r += .025 * np.sin(th * 9 + 1) + .02 * np.sin(th * 17) + rng.normal(0, .010, n)
    rings = np.array([0, .18, .36, .54, .70, .84, .94, 1.0])
    levels = []
    for step in (1, 2, 4):
        t = th[::step]
        rr = r[::step]
        use = rings if step == 1 else rings[[0, 2, 4, 6, 7]] if step == 2 else rings[[0, 4, 7]]
        flat = np.array([(0, 0)] + [(np.cos(x) * q * k, np.sin(x) * q * k) for k in use[1:] for x, q in zip(t, rr)])
        m = len(t)
        tri = [(0, 1 + (i + 1) % m, 1 + i) for i in range(m)]
        for k in range(len(use) - 2):
            o, p = 1 + k * m, 1 + (k + 1) * m
            for i in range(m):
                j = (i + 1) % m
                tri += [(o + i, p + j, p + i), (o + i, o + j, p + j)]
        pos = np.stack([flat[:, 0] * size[0], np.zeros(len(flat)), flat[:, 1] * size[1]], 1)
        d = np.linalg.norm(flat, axis=1) / 1.15
        wave = skins.cloud(np.hstack([pos[:, :1], pos[:, 2:], pos[:, 2:] * 0]), .22)
        top = pos.copy()
        top[:, 1] = .026 + .012 * wave * (1 - .4 * d) + .014 * (1 - d) ** 2
        top[:, 1] = np.maximum(top[:, 1], .012)
        edge = np.zeros(len(flat), bool)
        edge[-m:] = True
        top[edge, 1] = .008
        bottom = top.copy()
        bottom[:, 1] = np.maximum(top[:, 1] - .010, .001)
        tri = np.array(tri)
        if np.cross(top[tri[0][1]] - top[tri[0][0]], top[tri[0][2]] - top[tri[0][0]])[1] < 0:
            tri = tri[:, ::-1]
        uv = np.stack([flat[:, 0] / 2.3 + .5, .25 + flat[:, 1] / 2.3 * .5], 1)
        levels.append((top, bottom, tri, uv, flat))
    tex = f"{B.MOD}\\data\\{a.name}\\{a.name}_pelt"
    lods = []
    for i, (top, bottom, tri, uv, flat) in enumerate(levels):
        lod = p3d.Lod(i + 1)
        lod.add(top, tri, mesh.normals(top, tri), uv, tex + "_co.paa", tex + ".rvmat", select=("camo",))
        under = tri[:, ::-1]
        lod.add(bottom, under, mesh.normals(bottom, under), uv + (0, .5), tex + "_co.paa", tex + ".rvmat", select=("camo",))
        if i < 2:
            rim(a, lod, top, flat, tri, 900 if i == 0 else 300)
        lod.props["lodnoshadow"] = "0" if i == 2 else "1"       # the plain level casts the shadow
        lods.append(lod)
    top = levels[0][0]
    box = np.vstack([top, levels[0][1]])
    lo, hi = box.min(0), box.max(0)
    corners = np.array([[x, y, z] for x in (lo[0] * .8, hi[0] * .8) for y in (lo[1], hi[1]) for z in (lo[2] * .8, hi[2] * .8)])
    v, f = p3d.hull(corners)
    for resolution, material in ((p3d.GEOMETRY, ""), (p3d.VIEW, ""), (p3d.FIRE, FLESH)):
        lod = p3d.Lod(resolution)
        lod.add(v, f, mesh.normals(v, np.array(f)), None, "", material, select=("component01",))
        if resolution == p3d.GEOMETRY:
            lod.mass = 3
            lod.props["autocenter"] = "0"
        lods.append(lod)
    lods.insert(4, item_memory(box, (0, 1, .25)))
    lods.insert(5, ground())
    p3d.write(B.DATA / f"{a.name}_pelt.p3d", lods)
    report(a.name + "_pelt", lods)
    pelt_texture(a)


PELT = dict(koala=.42, dropbear=.60, yowie=.85)          # half the hide's width in metres, for the size of the hair


def pelt_colour(a, x, z):
    """Fur colour at a point of the hide, x and z about -1 to 1: darker spine, paler belly edges."""
    s = PELT[a.name]
    p = np.stack([x * s, np.zeros_like(x), z * s], 1).astype(np.float32)
    tones = np.float32(a.spec["tones"])
    c = np.tile(tones[0], (len(p), 1))
    c = skins.mix(c, tones[1], skins.smooth(.34 - np.abs(x) + skins.cloud(p, .12) * .07, 0, .34) * .75)
    c = skins.mix(c, tones[3], skins.smooth(skins.cloud(p, .15), .2, 1.6) * .55)
    c = skins.mix(c, tones[2], skins.smooth(np.hypot(x, z) + skins.cloud(p, .08) * .06, .60, 1.0) * .75)
    return c * (1 + .06 * skins.cloud(p + 6, .05))[:, None]


def rim(a, lod, top, flat, tri, count):
    """Loose fur over the back and hanging past the edge, in the hide's own colours."""
    rng = np.random.default_rng(5)
    s = a.spec
    # anywhere on the hide, by area, with a second helping around the edge
    corner = top[tri]
    area = np.linalg.norm(np.cross(corner[:, 1] - corner[:, 0], corner[:, 2] - corner[:, 0]), axis=1)
    far = np.linalg.norm(flat[tri].mean(1), axis=1) > np.percentile(np.linalg.norm(flat[tri].mean(1), axis=1), 72)
    area = area / area.sum() + far * .7 * area / (area * far).sum()
    pick = rng.choice(len(tri), count, p=area / area.sum())
    r = np.sort(rng.random((count, 2)), 1)
    bary = np.stack([r[:, 0], r[:, 1] - r[:, 0], 1 - r[:, 1]], 1)
    root, at = np.einsum("ij,ijk->ik", bary, corner[pick]), np.einsum("ij,ijk->ik", bary, flat[tri[pick]])
    out = np.stack([at[:, 0] * .8, np.zeros(count), at[:, 1] * .6 - .55], 1)
    out += rng.normal(0, .16, out.shape) * (1, 0, 1)
    out /= np.linalg.norm(out, axis=1, keepdims=True)
    side = np.stack([out[:, 2], np.zeros(count), -out[:, 0]], 1)
    ln = (min(s["length"] * 1.25, .085) * rng.uniform(.75, 1.25, count))[:, None]
    wd = (min(s["width"] * 1.25, .075) * rng.uniform(.8, 1.2, count))[:, None]
    colour = pelt_colour(a, at[:, 0], at[:, 1])
    row = np.linalg.norm(colour[:, None] - a.rows[None], axis=2).argmin(1)
    tile = rng.integers(0, skins.TILES, count)
    pts, uvs = [], []
    for t in (0, 1):
        for x in (0, 1):
            pts.append(root + out * ln * t + side * wd * (x - .5) + np.array((0, .002 + .011 * t, 0)))
            uvs.append(np.stack(skins.card_uv(row, tile, len(a.rows), np.full(count, float(x)), t), 1))
    pts, uvs = np.stack(pts, 1).reshape(-1, 3), np.stack(uvs, 1).reshape(-1, 2)
    pts[:, 1] = np.maximum(pts[:, 1], .006)
    faces = [t for i in range(count) for o in (i * 4,) for u in ((o, o + 2, o + 1), (o + 1, o + 2, o + 3)) for t in (u, u[::-1])]
    up = np.tile((0.0, 1.0, 0.0), (len(pts), 1))
    lod.add(pts, faces, up, uvs, f"{B.MOD}\\data\\{a.name}\\{a.name}_fur_ca.paa", B.FUR_RVMAT, select=("zbytek",))


def pelt_texture(a, size=2048):
    half = size // 2
    y, x = np.mgrid[0:half, 0:size]
    fx, fz = ((x / size - .5) * 2.3).ravel(), ((y / half - .5) * 2.3).ravel()
    s = PELT[a.name]
    p = np.stack([fx * s, np.zeros_like(fx), fz * s], 1).astype(np.float32)
    d = np.stack([fx * .8, fz * .6 - .55], 1)
    d /= np.linalg.norm(d, axis=1, keepdims=True)
    texel = size / 2.3 / s                                  # texels in a metre
    step, where = np.zeros((size, size, 2), np.float32), np.zeros((size, size, 3), np.float32)
    area = np.zeros((size, size), bool)
    step[:half], where[:half], area[:half] = (d * texel * (1, .5)).reshape(half, size, 2), p.reshape(half, size, 3), True
    length, width = a.spec["hair"][0], 2.0
    img = skins.comb(step, area, where, length, width, int(6 * half * size / (length * texel * .8 * width)))[:half]
    fur, _, rise = skins.furred(pelt_colour(a, fx, fz), img.reshape(-1, 3).astype(np.float32))
    # leather: creamy, blotched where fat and flesh were scraped, thin veins, darker dried edge
    r = np.hypot(fx, fz)
    grain = skins.noise(p, .0035) * .5 + skins.noise(p + 1, .008) * .5
    fold = np.exp(-(skins.cloud(p * [1, 1, .5] + 3, .09) / .06) ** 2)
    hide = np.float32([184, 150, 122]) * (1 + .08 * skins.cloud(p, .06) + .06 * grain - .10 * fold)[:, None]
    hide = skins.mix(hide, [206, 184, 156], skins.smooth(skins.cloud(p + 12, .10), .2, 1.4) * .55)
    hide = skins.mix(hide, [146, 84, 68], skins.smooth(skins.cloud(p + 2, .13), .4, 1.7) * .55)
    vein = np.exp(-(skins.cloud(p + 7, .16) / .022) ** 2) * skins.smooth(skins.cloud(p + 9, .2), -.3, .8)
    hide = skins.mix(hide, [128, 70, 62], vein * .40)
    hide = skins.mix(hide, [122, 84, 58], skins.smooth(r + skins.cloud(p, .05) * .05, .62, 1.0) * .6)
    img = np.vstack([fur.reshape(half, size, 3), hide.reshape(half, size, 3)])
    hh = np.vstack([rise.reshape(half, size), (grain * .5 - fold * 1.2 - vein * .3).reshape(half, size)])
    out = B.DATA / a.name
    skins.Image.fromarray(np.uint8(np.clip(img, 0, 255))).save(out / f"{a.name}_pelt_co.png")
    skins.normal_map(hh, np.ones((size, size), bool), 1.6).resize((half, half), skins.Image.LANCZOS).save(out / f"{a.name}_pelt_nohq.png")
