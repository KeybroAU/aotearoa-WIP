"""Pictures of the finished plants: python look.py out.png plant [level]   or   python look.py out.png fruit"""
import sys

import numpy as np
from PIL import Image

import build
import shapes
import studio
from plants import PLANTS


def ground(size=60):
    rng = np.random.default_rng(1)
    from skins import noise
    n = 512
    img = np.array((96, 112, 52.)) * (1 + .12 * noise(rng, n, n, 30, 30) + .16 * noise(rng, n, n, 1.5, 1))[..., None]
    img += (np.array((140, 126, 78)) - img) * np.clip(noise(rng, n, n, 12, 12) - .6, 0, 1)[..., None] * .5
    v = np.array([(-size, 0, -size), (-size, 0, size), (size, 0, size), (size, 0, -size)], float)
    studio.mesh(v, [(0, 1, 2, 3)], v[:, [0, 2]] / 4, image=studio.image("ground", np.uint8(np.clip(img, 0, 255))), gloss=.05)


def man(x, z):
    """A 1.8 m post, for scale."""
    v, f, uv = studio.tube([(x, 0, z), (x, 1.8, z)], [.16, .16], 16)
    studio.mesh(v, f, uv, colour=(190, 90, 50))


def plant(out, name, level=0, size=(640, 560), samples=20):
    studio.clear()
    build.show(name, shapes.Plant(name, PLANTS[name]).parts(level))
    ground()
    man(2.6, -1.0)
    a = studio.photo((2.8, 1.75, 5.6), (.15, 1.35, 0), size, samples, 42, exposure=.6)
    Image.fromarray(np.uint8(np.clip(a[..., :3], 0, 1) * 255)).save(out)


def fruit(out, stage="raw", size=(1000, 420), samples=32):
    studio.clear()
    for i, (name, spec) in enumerate(PLANTS.items()):
        parts = shapes.item(name, spec, 0)
        for p in parts:
            p.v = [v + ((i - 2) * .11, 0, 0) for v in p.v]
        build.SKINS["fruit"] = ("{0}_" + stage + "_co", "{0}")
        build.show(name, parts)
    studio.mesh([(-2, 0, -2), (-2, 0, 2), (2, 0, 2), (2, 0, -2)], [(0, 1, 2, 3)], colour=(150, 140, 125))
    a = studio.photo((.02, .28, .50), (0, .015, 0), size, samples, 48, exposure=.4)
    Image.fromarray(np.uint8(np.clip(a[..., :3], 0, 1) * 255)).save(out)


if __name__ == "__main__":
    if sys.argv[2] == "fruit":
        fruit(sys.argv[1], *sys.argv[3:])
    else:
        plant(sys.argv[1], sys.argv[2], int((sys.argv[3:] or ["0"])[0]))
