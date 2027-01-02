"""Leaf cards: model real twigs and leaves, then photograph them flat. python sprigs.py [plant ...]

Writes <plant>_leaf_ca.png (colour and cut-out, 2x2 twigs, the last one in shade) and <plant>_leaf_nohq.png.
"""
import pathlib
import sys

import numpy as np
from PIL import Image
from scipy import ndimage

import studio
from plants import PLANTS

DATA = pathlib.Path(__file__).resolve().parents[3] / "KeybrosWildKai/Fruit/data"
SIZE = 1024


def leaf_image(p, under, rng):
    """One leaf laid flat, 256 wide and 512 long, stalk at the bottom."""
    h, w = 512, 256
    v, u = np.mgrid[0:h, 0:w]
    v, u = 1 - v / h, (u / w - .5) * 2
    base = np.array(p["under"] if under else p["top"], float)
    a = np.abs(u)
    saw = (v * p["veins"] - a * 1.35) % 1
    vein = np.exp(-(np.minimum(saw, 1 - saw) / .055) ** 2) * (1 - a * .6)
    rib = np.exp(-(a / (.05 * (1.25 - v))) ** 2)
    blotch = ndimage.gaussian_filter(rng.normal(size=(h, w)), 22)
    blotch /= blotch.std()
    fine = ndimage.gaussian_filter(rng.normal(size=(h, w)), 2)
    fine /= fine.std()
    tone = 1 + .07 * blotch + .035 * fine + (.10 if under else .16) * vein - .10 * a ** 2
    img = base * tone[..., None]
    light = np.array((176, 190, 110)) if not under else base * .82
    img += (light - img) * (rib * .62)[..., None]
    edge = np.clip((a - .82) / .18, 0, 1) * np.clip(blotch * .5 + .1, 0, 1)
    img += (np.array((150, 122, 62)) - img) * (edge * .45)[..., None]   # a few tired edges
    return np.clip(img, 0, 255).astype(np.uint8)


def leaf_mesh(p, rng, length):
    """Bent, folded leaf from the origin along +y, facing +z."""
    n, m = 14, 7
    t = np.linspace(0, 1, n)
    wide = np.clip(t, 1e-4, 1) ** p["base"] * np.clip(1 - t, 0, 1) ** p["tip"]
    wide = wide / wide.max() * p["width"] / p["length"] / 2
    if p.get("saw"):
        wide = wide * (1 + p["saw"] * np.where(np.arange(n) % 2, 1, -1))
    s = np.linspace(-1, 1, m)
    fold, curl, wave = rng.uniform(.10, .38), rng.uniform(-.1, .45), rng.uniform(0, 6)
    x = wide[:, None] * s
    y = np.broadcast_to(t[:, None], x.shape)
    z = np.abs(x) * fold - curl * t[:, None] ** 2 * .5 + .03 * np.sin(t[:, None] * 9 + wave) * np.abs(s)
    x = x + rng.uniform(-.10, .10) * t[:, None] ** 2
    v = np.stack([x, y, z], -1).reshape(-1, 3) * length
    uv = np.stack([np.broadcast_to(s / 2 + .5, x.shape), y], -1).reshape(-1, 2)
    i = np.arange(n * m).reshape(n, m)
    f = np.stack([i[:-1, :-1], i[:-1, 1:], i[1:, 1:], i[1:, :-1]], -1).reshape(-1, 4)
    return v, f, uv


def turn(ax, ay, az):
    cx, sx, cy, sy, cz, sz = (g(np.radians(a)) for a in (ax, ay, az) for g in (np.cos, np.sin))
    return (np.array([[cz, -sz, 0], [sz, cz, 0], [0, 0, 1]]) @ np.array([[cy, 0, sy], [0, 1, 0], [-sy, 0, cy]])
            @ np.array([[1, 0, 0], [0, cx, -sx], [0, sx, cx]]))


def twig(p, rng):
    """Everything on one card, in metres, stalk at the bottom middle. Returns leaves and stalks."""
    s, leaf = p["sprig"], p["leaf"]
    size = s["card"]
    leaves, stalks = [], []

    def line(start, direction, length, thick, first):
        """A bending stalk with leaves along it. direction is degrees from straight up."""
        k = 12
        ang = np.radians(direction) + np.cumsum(rng.normal(0, .035, k))
        step = length / k
        pts = np.vstack([start, start + np.cumsum(np.stack([np.sin(ang) * step, np.cos(ang) * step, rng.normal(0, .002, k)], 1), 0)])
        stalks.append((pts, np.linspace(thick, thick * .35, k + 1)))
        d, side = first, 1
        while d < length:
            q = d / step
            i = min(int(q), k - 1)
            at = pts[i] + (pts[i + 1] - pts[i]) * (q - i)
            out = np.degrees(ang[i])
            grow = (.72 + .28 * np.sin(np.pi * min(1, d / length + .15))) * rng.uniform(.82, 1.12)
            for sd in ((1, -1) if s["pairs"] else (side,)):
                add(at, out + sd * (s["angle"] + rng.normal(0, 9)), leaf["length"] * grow)
            side = -side
            d += s["gap"] * rng.uniform(.85, 1.15)
        add(pts[-1], np.degrees(ang[-1]) + rng.normal(0, 8), leaf["length"] * .85)
        return pts, np.degrees(ang)

    def add(at, out, length):
        parts = ((0, 1), (62, .82), (-62, .82)) if s.get("threes") else ((0, 1),)
        stem = length * (.55 if s.get("threes") else .22)
        a = np.radians(out)
        end = at + np.array([np.sin(a), np.cos(a), rng.uniform(-.05, .25)]) * stem
        stalks.append((np.array([at, end]), np.array([.0011, .0008]) * (1 + leaf["length"] * 8)))
        for more, scale in parts:
            v, f, uv = leaf_mesh(leaf, rng, length * scale)
            flip = rng.random() < s["flip"]
            r = turn(rng.normal(8, 14), rng.normal(0, 22) + (180 if flip else 0), 0)
            z = turn(0, 0, -(out + more))
            leaves.append((v @ (z @ r).T + end + (0, 0, rng.uniform(-.008, .012)), f, uv, flip, rng.uniform(.80, 1.16)))

    main = size * (.97 - leaf["length"] / size * .9)
    pts, ang = line(np.zeros(3), rng.normal(0, 3), main, .0035 + leaf["length"] * .012, leaf["length"] * .3 if not s["twigs"] else main * .3)
    for j in range(s["twigs"]):
        q = .08 + .74 * (j + .5) / s["twigs"]
        i = int(q * (len(pts) - 1))
        sd = 1 if j % 2 else -1
        line(pts[i], ang[min(i, len(ang) - 1)] + sd * rng.uniform(34, 56), s["twig"] * (1.15 - q * .6), .0022, leaf["length"] * .35)
    return leaves, stalks


def build(name):
    p = PLANTS[name]
    rng = np.random.default_rng(sum(map(ord, name)))
    top, under = (studio.image(f"{name}{u}", leaf_image(p["leaf"], u, rng)) for u in (False, True))
    half = SIZE // 2
    colour, normal = np.zeros((SIZE, SIZE, 4), np.float32), np.zeros((SIZE, SIZE, 4), np.float32)
    for tile in range(4):
        leaves, stalks = twig(p, rng)
        studio.clear()
        for flip, img in ((False, top), (True, under)):
            chosen = [l for l in leaves if l[3] == flip]
            if chosen:
                studio.mesh(*studio.join([(v, f, uv, np.full(len(v), tone)) for v, f, uv, _, tone in chosen]), image=img, name="leaves")
        tubes = [studio.tube(q, r, 6) for q, r in stalks]
        studio.mesh(*studio.join([(v, f, uv, np.ones(len(v))) for v, f, uv in tubes]), colour=p["sprig"]["bark"], name="stalks")
        size = p["sprig"]["card"]
        for out, mode in ((colour, "colour"), (normal, "normal")):
            shot = studio.flat((0, size / 2, 0), (0, 0, 1), size, half, mode)
            if tile == 3 and mode == "colour":
                shot[..., :3] *= .62        # twigs deep inside the plant
            y, x = (tile // 2) * half, (tile % 2) * half
            out[y:y + half, x:x + half] = shot
    studio.save_cutout(colour, DATA / f"{name}_leaf_ca.png")
    studio.save_normal(normal, colour[..., 3], DATA / f"{name}_leaf_nohq.png")


if __name__ == "__main__":
    for n in sys.argv[1:] or PLANTS:
        build(n)
        print(n)
