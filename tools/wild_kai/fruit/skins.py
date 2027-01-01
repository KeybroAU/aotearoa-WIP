"""Bark and fruit textures, painted with noise. python skins.py"""
import pathlib

import numpy as np
from PIL import Image
from scipy import ndimage

from plants import PLANTS

DATA = pathlib.Path(__file__).resolve().parents[3] / "KeybrosWildKai/Fruit/data"
STAGES = ("raw", "baked", "boiled", "dried", "burned", "rotten")


def noise(rng, h, w, sy, sx):
    a = ndimage.gaussian_filter(rng.normal(size=(h, w)), (sy, sx), mode="wrap")
    return a / a.std()


def normal(height, strength, path):
    gy, gx = (ndimage.sobel(height, k, mode="wrap") / 8 * strength for k in (0, 1))
    n = np.stack([-gx, -gy, np.ones_like(height)], -1)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    Image.fromarray(np.uint8((n * .5 + .5) * 255)).save(path, optimize=True)


def save(img, path):
    Image.fromarray(np.uint8(np.clip(img, 0, 255))).save(path, optimize=True)


def bark(name, p):
    rng = np.random.default_rng(len(name))
    b, s = p["bark"], 512
    light, dark = np.array(b["colour"], float), np.array(b["dark"], float)
    crack = np.abs(noise(rng, s, s, 26, 3.2))
    line = np.exp(-(crack / .16) ** 2)
    patch = noise(rng, s, s, 30, 12)
    fine = noise(rng, s, s, 3, .9)
    flake = 1 / (1 + np.exp(-(patch - .5) * 9)) * b["flake"]
    img = light * (1 + .07 * patch + .07 * fine)[..., None]
    img += (light * (1.10, .92, .74) - img) * flake[..., None]
    img += (dark * .8 - img) * (line * .72)[..., None]
    lichen = np.clip(noise(rng, s, s, 9, 9) - 1.5, 0, 1)
    img += (np.array((158, 164, 138)) - img) * (lichen * .6)[..., None]
    save(img, DATA / f"{name}_bark_co.png")
    normal(-line * 1.4 - flake * .8 + fine * .16, 2.2, DATA / f"{name}_bark_nohq.png")


# Fruit skins are wrapped like a globe: the stalk is the top row, the other end the bottom row.
def fruit(name):
    rng = np.random.default_rng(len(name) + 7)
    h, w = 256, 256
    v = np.linspace(0, 1, h)[:, None] * np.ones((1, w))
    big, mid, fine = noise(rng, h, w, 34, 34), noise(rng, h, w, 9, 9), noise(rng, h, w, 1.1, 1.1)
    bump = fine * .1
    if name == "feijoa":
        img = np.array((98, 122, 58.)) * (1 + .09 * big + .06 * mid + .05 * fine)[..., None]
        img += (np.array((150, 158, 96)) - img) * (np.clip(mid - .7, 0, 1) * .55)[..., None]
        img += (np.array((118, 96, 62)) - img) * (np.clip((v - .93) / .05, 0, 1) * .8)[..., None]
        bump = mid * .22 + fine * .12
    elif name == "tamarillo":
        img = np.array((152, 28, 24.)) * (1 + .12 * big + .03 * fine)[..., None]
        streak = np.clip(noise(rng, h, w, 60, 3) - .6, 0, 1)
        img += (np.array((92, 26, 30)) - img) * (streak * .5)[..., None]
        img += (np.array((196, 98, 42)) - img) * (np.clip((.20 - v) / .2, 0, 1) * .6)[..., None]
    elif name == "lemon":
        img = np.array((232, 196, 46.)) * (1 + .03 * big + .025 * mid)[..., None]
        pore = np.clip(-noise(rng, h, w, 1.1, 1.1) - .9, 0, 1.5)
        img *= (1 - .045 * pore)[..., None]
        green = np.clip((v - .9) / .1, 0, 1) * .4 + np.clip(big - 1, 0, 1) * .25
        img += (np.array((168, 176, 54)) - img) * green[..., None]
        bump = -pore * .9
    elif name == "kiwifruit":
        hair = noise(rng, h, w, 4, .8)
        img = np.array((126, 96, 58.)) * (1 + .08 * big + .15 * hair + .08 * fine)[..., None]
        img += (np.array((78, 60, 40)) - img) * (np.clip((v - .95) / .03, 0, 1) * .9 + np.clip((.05 - v) / .03, 0, 1) * .7).clip(0, 1)[..., None]
        bump = hair * .6
    else:
        img = np.array((38, 14, 30.)) * (1 + .25 * big + .12 * fine)[..., None]
        red = np.clip((.3 - v) / .3, 0, 1)
        img += (np.array((96, 20, 36)) - img) * (red * .5)[..., None]
        img[:20] = np.array((168, 30, 38)) * (1 + .1 * big + .05 * fine)[:20, :, None]      # the top strip colours berries that aren't ripe yet
    normal(bump, 1.6, DATA / f"{name}_nohq.png")
    grey = img.mean(-1, keepdims=True)
    brown = np.clip(mid * .5 + .5, 0, 1)[..., None]
    spots = np.clip(noise(rng, h, w, 7, 7) - .5, 0, 1)[..., None]
    looks = dict(raw=img,
                 baked=(img * (.86, .74, .58)) * (1 - .35 * brown * (.5 + .5 * spots)) + (16, 8, 0),
                 boiled=img * .72 + grey * .22 + (10, 10, 4),
                 dried=(img * .45 + grey * .25) * (1.05, .88, .66) * (1 - .22 * brown),
                 burned=np.array((30, 26, 24.)) * (1 + .5 * brown) + img * .05,
                 rotten=img * (.45, .42, .36) + np.array((20, 18, 10)) + (np.array((150, 156, 142)) - img * .4) * np.clip(spots * 1.3, 0, .85))
    for stage in STAGES:
        save(looks[stage], DATA / f"{name}_{stage}_co.png")


if __name__ == "__main__":
    for n, p in PLANTS.items():
        bark(n, p)
        fruit(n)
    # stalks, calyx, posts and wires share one small texture: left half green stalk, right half weathered timber
    rng = np.random.default_rng(3)
    wood = np.array((138, 130, 116.)) * (1 + .09 * noise(rng, 256, 256, 40, 1.6) + .05 * noise(rng, 256, 256, 1, 1))[..., None]
    crack = np.exp(-(np.abs(noise(rng, 256, 256, 50, 2.2)) / .05) ** 2)
    save(wood * (1 - .5 * crack)[..., None], DATA / "post_co.png")
    normal(-crack, 1.5, DATA / "post_nohq.png")
    stem = np.array((96, 104, 58.)) * (1 + .12 * noise(rng, 64, 64, 12, 2))[..., None]
    save(stem, DATA / "stalk_co.png")
