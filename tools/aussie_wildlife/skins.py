"""Fur, skin and pelt textures. Everything is worked out in 3D, so seams in the unwrap don't show."""
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
from scipy import ndimage

RNG = np.random.default_rng(7)
_V = ndimage.gaussian_filter(RNG.random((96, 96, 96)), .7, mode="wrap")
_V = (_V - _V.mean()) / _V.std()


def noise(p, scale):
    """Smooth 3D noise, about -2 to 2. scale: size of a blob in metres."""
    q = (np.asarray(p) / scale * 2.2 + 11.3).T
    return ndimage.map_coordinates(_V, q, order=1, mode="grid-wrap").astype(np.float32)


def cloud(p, scale):
    return (noise(p, scale) + .5 * noise(p + 3.1, scale / 2) + .25 * noise(p - 1.7, scale / 4)) / 1.3


def strands(p, d, width, length, steps=10):
    """Noise smeared along the fur direction, which reads as hair."""
    out = np.zeros(len(p), np.float32)
    bend = np.stack([cloud(p + 9 * i, length * 2) for i in range(3)], 1) * .22
    d = d + bend
    for t in np.linspace(-.5, .5, steps):
        out += noise(p + d * t * length, width)
    return out / steps * np.sqrt(steps) * .62


def smooth(x, a, b):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def mix(a, b, t):
    return a + (np.asarray(b, np.float32) - a) * np.asarray(t)[:, None]


def rasterise(uv, faces, size, attrs):
    """Interpolate per-vertex attributes into texels. Returns (mask, attributes per covered texel)."""
    mask = np.zeros((size, size), bool)
    out = np.zeros((size, size, attrs.shape[1]), np.float32)
    px = uv * size - .5
    for t in faces:
        a, b, c = px[t]
        lo = np.maximum(np.floor(np.min([a, b, c], 0)).astype(int) - 1, 0)
        hi = np.minimum(np.ceil(np.max([a, b, c], 0)).astype(int) + 2, size)
        det = (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1])
        if abs(det) < 1e-9:
            continue
        x, y = np.meshgrid(np.arange(lo[0], hi[0]), np.arange(lo[1], hi[1]))
        w1 = ((x - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (y - a[1])) / det
        w2 = ((b[0] - a[0]) * (y - a[1]) - (x - a[0]) * (b[1] - a[1])) / det
        w0 = 1 - w1 - w2
        e = -.75 / np.sqrt(abs(det)) - .02
        inside = (w0 >= e) & (w1 >= e) & (w2 >= e)
        yy, xx = y[inside], x[inside]
        out[yy, xx] = np.stack([w0[inside], w1[inside], w2[inside]], 1) @ attrs[t]
        mask[yy, xx] = True
    return mask, out


def bleed(img, mask):
    idx = ndimage.distance_transform_edt(~mask, return_distances=False, return_indices=True)
    return img[idx[0], idx[1]]


def normal_map(height, mask, strength):
    h = bleed(height, mask)
    h = ndimage.gaussian_filter(h, .6)
    gx, gy = ndimage.sobel(h, 1) / 8, ndimage.sobel(h, 0) / 8
    n = np.stack([-gx * strength, -gy * strength, np.ones_like(h)], -1)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    return Image.fromarray(np.uint8(np.clip(n * .5 + .5, 0, 1) * 255))


# --- colours -----------------------------------------------------------------------------------
# Each takes point data and returns (rgb 0-255, gloss 0-1, height).

def koala_base(p, n, info):
    """Fur colour before strands, also used to colour the fur cards."""
    bear, head, s = info["bear"], info["head"], info["hs"]
    q = (p - head) / s
    if bear:
        fur = np.tile(np.float32([84, 73, 66]), (len(p), 1))
        fur = mix(fur, [104, 72, 50], smooth(cloud(p, .22), -.1, 1.3) * .6)
        fur = mix(fur, [44, 38, 36], smooth(n[:, 1], .35, .95) * .6)
        pale, dark = [150, 134, 116], [46, 40, 38]
    else:
        fur = np.tile(np.float32([132, 127, 124]), (len(p), 1))
        fur = mix(fur, [118, 106, 97], smooth(cloud(p, .20), 0, 1.5) * .55)
        fur = mix(fur, [104, 100, 99], smooth(n[:, 1], .5, 1) * .35)
        pale, dark = [226, 221, 212], [92, 88, 87]
    x = np.abs(p[:, 0])
    wob = cloud(p, .05) * .02
    chest = smooth(-n[:, 1] + n[:, 2] * .8, -.05, .55) * smooth(.125 - x + wob, 0, .05) * smooth(p[:, 2], -.02, .10) * smooth(head[1] - .03 * s - p[:, 1], 0, .05)
    belly = smooth(-n[:, 1], .45, .9) * .75
    rump = smooth(-p[:, 2] + wob, .20, .30) * smooth(-n[:, 2] - n[:, 1] * .6, .2, .9) * (.5 + .5 * smooth(cloud(p, .06), -.2, .5)) * .8
    chin = smooth(-q[:, 1] - .045 + wob * .5, 0, .02) * smooth(q[:, 2], -.01, .05)
    ear = smooth(np.abs(q[:, 0]), .088, .108) * smooth(n[:, 2], .05, .5) * smooth(q[:, 1], .02, .05)
    inner = smooth(-n[:, 0] * np.sign(p[:, 0]), .3, .9) * smooth(.22 - p[:, 1], 0, .06) * .5
    brow = smooth(.03 - np.hypot(np.abs(q[:, 0]) - .043, q[:, 1] - .017), 0, .022) * smooth(q[:, 2], .05, .08)
    fur = mix(fur, dark, brow * (.55 if bear else .22))
    for w in (chest, belly, rump * (.5 if bear else 1), chin, ear, inner):
        fur = mix(fur, pale, np.clip(w, 0, 1))
    return fur


def koala_skin(p, n, d, skin, info):
    bear, head, s = info["bear"], info["head"], info["hs"]
    q = (p - head) / s
    fur = koala_base(p, n, info)
    h = strands(p, d, .0022, .022) * .62 + strands(p + 5, d, .0055, .05) * .55
    clump = cloud(p, .03)
    rgb = fur * (1 + .20 * np.clip(h, -1.8, 1.8) + .07 * clump)[:, None]
    gloss = np.full(len(p), .10, np.float32)
    height = h * 1.0
    if bear:   # old blood on the muzzle and front paws
        near = smooth(-q[:, 1] - .035 + cloud(p, .03) * .02, 0, .03) * smooth(q[:, 2], .055, .09)
        paws = smooth(.075 - p[:, 1] + cloud(p, .04) * .02, 0, .04) * smooth(p[:, 2], .10, .16) * .8
        stain = np.clip(near + paws, 0, 1) * (.55 + .45 * smooth(cloud(p, .015), -.6, .6))
        rgb = mix(rgb, rgb * np.float32([.62, .22, .18]), stain)
        gloss += stain * .15
    fine = noise(p, .0016) * .5 + noise(p, .004) * .5
    for kind, colour, vary, shine in (("nose", [34, 29, 30], .22, .42), ("pad", [58, 50, 48], .20, .16),
                                      ("claw", [58, 50, 42] if not bear else [70, 58, 44], .10, .45)):
        w = skin.get(kind)
        if w is None:
            continue
        w = smooth(w, .35, .65)
        c = np.float32(colour) * (1 + vary * fine)[:, None]
        if kind == "claw" and bear:
            c = mix(c, [24, 18, 16], smooth(noise(p, .02), -.4, .8) * .6)
        rgb = mix(rgb, c, w)
        gloss = gloss * (1 - w) + shine * w
        height = height * (1 - w) + fine * w * (.8 if kind != "claw" else .15)
    fang = skin.get("claw") * (np.abs(q[:, 0]) < .05) * (q[:, 2] > .07) * (p[:, 1] > .2)
    rgb = mix(rgb, np.float32([214, 200, 164]) * (1 - .25 * smooth(q[:, 1], -.075, -.062))[:, None], smooth(fang, .3, .6))
    rgb, gloss, height = eyes(rgb, gloss, height, q, skin["eye"], [(.043, .017, .0935)], .0108,
                              [168, 92, 22] if bear else [92, 58, 30], slit=True, forward=1)
    return rgb, gloss, height


def eyes(rgb, gloss, height, q, w, centres, radius, iris, slit, forward):
    w = smooth(w, .35, .6)
    for cx, cy, cz in centres:
        for sx in (-1, 1):
            r = (q - np.float32([sx * cx, cy, cz])) / radius
            near = w * (np.linalg.norm(r, axis=1) < 1.9)
            a = r[:, 0] - sx * .30
            b = r[:, 1] - .02
            rad = np.hypot(a, b)
            c = np.tile(np.float32([26, 18, 14]), (len(q), 1))
            c = mix(c, iris, smooth(.86 - rad, 0, .12) * (.75 + .25 * np.clip(noise(q, .002), -1, 1)))
            pupil = np.hypot(a * (2.6 if slit else 1), b * (.9 if slit else 1))
            c = mix(c, [6, 5, 5], smooth(.44 - pupil, 0, .08))
            glint = np.hypot(a + .16, b - .30)
            c = mix(c, [235, 238, 240], smooth(.13 - glint, 0, .05))
            rgb = mix(rgb, c, near)
            gloss = gloss * (1 - near) + .95 * near
            height = height * (1 - near)
            rim = (np.linalg.norm(r, axis=1) < 2.3) * (1 - w) * smooth(1.9 - np.linalg.norm(r, axis=1), 0, .6) * (q[:, 2] * forward > 0)
            rgb = mix(rgb, [26, 21, 20], rim * .8)
    return rgb, gloss, height


def yowie_base(p, n, info):
    fur = np.tile(np.float32([88, 56, 36]), (len(p), 1))
    fur = mix(fur, [118, 74, 42], smooth(cloud(p, .32), -.2, 1.4) * .7)
    fur = mix(fur, [50, 33, 25], smooth(n[:, 2], .1, .9) * smooth(p[:, 1], .7, 1.2) * .6)
    fur = mix(fur, [46, 32, 25], smooth(.75 - p[:, 1], 0, .5) * .5)
    fur = mix(fur, [126, 98, 74], smooth(-n[:, 2], .3, .9) * smooth(.17 - np.abs(p[:, 0]), 0, .1) * smooth(p[:, 1], 1.0, 1.25) * smooth(1.6 - p[:, 1], 0, .12) * .45)
    fur = mix(fur, [112, 101, 92], smooth(cloud(p + 4, .12), .5, 1.6) * smooth(p[:, 1], 1.45, 1.7) * .5)
    return fur


def yowie_skin(p, n, d, skin, info):
    fur = yowie_base(p, n, info)
    h = strands(p, d, .0045, .07) * .6 + strands(p + 5, d, .012, .15) * .6
    rgb = fur * (.86 + .24 * np.clip(h, -1.8, 1.8) + .08 * cloud(p, .08))[:, None]
    gloss = np.full(len(p), .10, np.float32)
    height = h * 1.0
    crease = -np.abs(noise(p, .010)) * .7 - np.abs(noise(p * [1, 2.2, 1], .022)) * .7 + .8
    pore = noise(p, .0028) * .35
    q = p - info["head"]
    for kind, colour in (("face", [92, 72, 62]), ("hand", [74, 58, 50])):
        w = smooth(skin[kind] + cloud(p, .02) * .10, .40, .68)
        c = np.float32(colour) * (1 + .22 * crease + .16 * pore + .10 * cloud(p, .05))[:, None]
        if kind == "face":
            c = mix(c, [52, 38, 34], smooth(.012 - np.abs(q[:, 1] + .0785), 0, .010) * smooth(.052 - np.abs(q[:, 0]), 0, .015) * .7)
            c = mix(c, [44, 33, 30], smooth(.026 - np.hypot(np.abs(q[:, 0]) - .038, q[:, 1] - .006), 0, .018) * .6)
            c = mix(c, [24, 17, 16], smooth(.0075 - np.hypot(np.abs(q[:, 0]) - .016, q[:, 1] + .041), 0, .004) * (q[:, 2] < -.145))
        rgb = mix(rgb, c, w)
        gloss = gloss * (1 - w) + (.24 + .08 * crease) * w
        height = height * (1 - w) + (crease * 1.2 + pore) * w
    w = smooth(skin["claw"], .4, .7)
    rgb = mix(rgb, np.float32([62, 52, 42]) * (1 + .12 * pore)[:, None], w)
    gloss = gloss * (1 - w) + .35 * w
    height *= 1 - w
    return eyes(rgb, gloss, height, q, skin["eye"], [(.038, .006, -.116)], .0125, [176, 96, 26], slit=False, forward=-1)


def bake(uv, faces, size, attrs, unpack, colour, strength):
    mask, data = rasterise(uv, faces, size, attrs)
    rgb = np.zeros((size, size, 3), np.float32)
    gloss = np.zeros((size, size), np.float32)
    height = np.zeros((size, size), np.float32)
    texels = data[mask]
    a, b, c = colour(*unpack(texels))
    rgb[mask], gloss[mask], height[mask] = a, b, c
    co = Image.fromarray(np.uint8(np.clip(bleed(rgb, mask), 0, 255)))
    g = np.clip(bleed(gloss, mask), 0, 1)
    smdi = np.stack([np.ones_like(g), g, np.clip(.25 + g * .7, 0, 1)], -1)
    return co, normal_map(height, mask, strength), Image.fromarray(np.uint8(smdi * 255)), mask


# --- fur cards ---------------------------------------------------------------------------------

TILES = 4


def fur_atlas(rows, size=1024, hairs=95, curl=.10, seed=3):
    """rows: base colours, top to bottom. Each row has TILES clumps, root at the top of the tile."""
    rng = np.random.default_rng(seed)
    ss = 3
    big = size * ss
    tw, th = big // TILES, big // len(rows)
    rgb = np.zeros((size, size, 3), np.float32)
    alpha = np.zeros((size, size), np.float32)
    for r, colour in enumerate(rows):
        for t in range(TILES):
            a = Image.new("L", (tw, th), 0)
            shade = Image.new("L", (tw, th), 118)
            da, ds = ImageDraw.Draw(a), ImageDraw.Draw(shade)
            for i in range(hairs):
                x0 = rng.uniform(.14, .86)
                ln = rng.uniform(.55, .97) * (1 - .35 * abs(x0 - .5) * 2)
                lean, phase = rng.normal(0, .07) + (.5 - x0) * .18, rng.uniform(0, 6.3)
                amp = rng.uniform(.2, 1) * curl * .12
                w0 = rng.uniform(.010, .021)
                tone = int(np.clip(rng.normal(128, 30), 50, 215))
                last = None
                for s in np.linspace(0, 1, 22):
                    x = (x0 + lean * s * s + amp * np.sin(phase + s * 7) * s) * tw
                    y = s * ln * th
                    if last:
                        w = max(1, int(w0 * tw * (1 - s) ** .7 + 1))
                        da.line([last, (x, y)], fill=255, width=w)
                        ds.line([last, (x, y)], fill=int(np.clip(tone * (.72 + .42 * s), 0, 255)), width=w)
                    last = (x, y)
            tile = (tw // ss, th // ss)
            am = np.asarray(a.resize(tile, Image.LANCZOS), np.float32) / 255
            sm = np.asarray(shade.filter(ImageFilter.GaussianBlur(1)).resize(tile, Image.LANCZOS), np.float32) / 128
            fade = np.clip(np.linspace(0, 1, tile[1]) / .05, 0, 1)[:, None]
            y0, x0 = r * tile[1], t * tile[0]
            rgb[y0:y0 + tile[1], x0:x0 + tile[0]] = np.float32(colour) * sm[..., None]
            alpha[y0:y0 + tile[1], x0:x0 + tile[0]] = am * fade
    out = np.dstack([np.clip(rgb, 0, 255), np.clip(alpha * 1.15, 0, 1) * 255])
    return Image.fromarray(np.uint8(out), "RGBA")


def card_uv(row, tile, rows, x, t):
    pad = .012
    u = (tile + pad + (1 - 2 * pad) * x) / TILES
    v = (row + .01 + .97 * t) / rows
    return u, v
