"""Fur, skin and pelt textures. Everything is worked out in 3D, so seams in the unwrap don't show."""
import cv2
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


def comb(step, area, where, length, width, count, seed=1):
    """Draw hairs one by one across the unwrap, following the fur.

    step: texels moved per metre along the fur, for every texel. area: texels that may grow hair.
    where: 3D point of every texel, so hairs of one tuft share a shade. width: in texels.
    Returns per-texel (light and dark, 0-1 gap between tufts, warm or cool, height).
    """
    size = len(area)
    rng = np.random.default_rng(seed)
    img = np.zeros((size, size, 3), np.uint8)
    img[:] = (70, 128, 40)
    ys, xs = np.nonzero(area)
    parts = 7
    for share, lo, hi, thick, reach in ((.35, 62, 112, 1.7, .8), (.65, 88, 214, 1.0, 1.0)):   # wool, then longer hair
        n = int(count * share)
        pick = rng.integers(0, len(ys), n)
        pos = np.stack([xs[pick], ys[pick]], 1).astype(np.float32)
        root = where[ys[pick], xs[pick]]
        lock = np.clip(.5 + .22 * noise(root, length * .55) + .10 * noise(root + 5, length * 2), 0, 1)
        tone = lo + (hi - lo) * np.clip(lock * .65 + rng.random(n) * .35 + rng.normal(0, .06, n), 0, 1)
        warm = np.clip(128 + 40 * noise(root + 8, length * .4) * .5 + rng.normal(0, 30, n), 20, 236)
        turn = .30 * noise(root + 2, length * .9) + rng.normal(0, .10, n)
        curl = rng.normal(0, .35, n)
        ln = length * reach * rng.uniform(.6, 1.25, n) / parts
        track, alive = [pos], np.ones(n, bool)
        stop = np.full(n, parts)
        for k in range(parts):
            q = np.clip(pos.astype(int), 0, size - 1)
            alive &= area[q[:, 1], q[:, 0]]
            stop[~alive] = np.minimum(stop[~alive], k)
            ang = turn + curl * (k / parts - .3)
            d = step[q[:, 1], q[:, 0]] * ln[:, None]
            c, sn = np.cos(ang), np.sin(ang)
            pos = pos + np.stack([d[:, 0] * c - d[:, 1] * sn, d[:, 0] * sn + d[:, 1] * c], 1)
            track.append(pos)
        track = np.int32(np.round(np.stack(track, 1) * 16)).tolist()
        shades = [(tone * (.66 + .50 * k / parts)).clip(0, 255).tolist() for k in range(parts)]
        lift = [(60 + 150 * (k / parts) * (.7 + .3 * lock)).tolist() for k in range(parts)]
        thicks = [np.maximum(1, np.round(width * thick * (1.15 - .75 * k / parts) + rng.uniform(-.3, .3, n))).astype(int).tolist() for k in range(parts)]
        warm, stop = warm.tolist(), stop.tolist()
        for i in range(n):
            t = track[i]
            for k in range(stop[i]):
                cv2.line(img, t[k], t[k + 1], (shades[k][i], warm[i], lift[k][i]), thicks[k][i], cv2.LINE_AA, 4)
    return img


def furred(base, strand):
    """Fur colour from combed hairs: dark roots, paler tips, and hairs that differ a little in warmth."""
    tone, tint = strand[:, 0:1] / 128, strand[:, 1:2] / 128 - 1
    rgb = base * (.22 + .78 * tone) * (1 + tint * np.float32([.05, 0, -.055]))
    pale = smooth(tone[:, 0], 1.25, 1.75)
    gloss = np.clip(.015 + .02 * tone[:, 0], .01, .06)      # any more and bare patches mirror the sky
    return mix(rgb, rgb * 1.06 + 8, pale), gloss, (strand[:, 2] - 110) / 38


def smooth(x, a, b):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def mix(a, b, t):
    return a + (np.asarray(b, np.float32) - a) * np.asarray(t)[:, None]


def rasterise(uv, faces, size, attrs):
    """Interpolate per-vertex attributes into texels. Returns (mask, attributes, face index)."""
    mask = np.zeros((size, size), bool)
    owner = np.zeros((size, size), np.int32)
    out = np.zeros((size, size, attrs.shape[1]), np.float32)
    px = uv * size - .5
    for i, t in enumerate(faces):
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
        owner[yy, xx] = i
    return mask, out, owner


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
        fur = np.tile(np.float32([108, 104, 101]), (len(p), 1))
        fur = mix(fur, [98, 87, 79], smooth(cloud(p, .20), 0, 1.5) * .55)
        fur = mix(fur, [82, 79, 78], smooth(n[:, 1], .5, 1) * .35)
        pale, dark = [186, 180, 169], [74, 70, 69]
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


def koala_skin(p, n, strand, skin, info):
    bear, head, s = info["bear"], info["head"], info["hs"]
    q = (p - head) / s
    fur = koala_base(p, n, info)
    # grizzled: patches of paler and darker hair, so the coat isn't one flat colour
    fur = fur * (1 + .07 * cloud(p, .03) + .06 * cloud(p + 6, .09))[:, None]
    rgb, gloss, height = furred(fur, strand)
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
    fur = np.tile(np.float32([80, 57, 42]), (len(p), 1))
    fur = mix(fur, [104, 73, 49], smooth(cloud(p, .32), -.2, 1.4) * .7)
    fur = mix(fur, [50, 33, 25], smooth(n[:, 2], .1, .9) * smooth(p[:, 1], .7, 1.2) * .6)
    fur = mix(fur, [46, 32, 25], smooth(.75 - p[:, 1], 0, .5) * .5)
    fur = mix(fur, [116, 95, 76], smooth(-n[:, 2], .3, .9) * smooth(.17 - np.abs(p[:, 0]), 0, .1) * smooth(p[:, 1], 1.0, 1.25) * smooth(1.6 - p[:, 1], 0, .12) * .45)
    fur = mix(fur, [112, 101, 92], smooth(cloud(p + 4, .12), .5, 1.6) * smooth(p[:, 1], 1.45, 1.7) * .15)
    return fur


def yowie_skin(p, n, strand, skin, info):
    fur = yowie_base(p, n, info)
    fur = fur * (.90 + .08 * cloud(p, .08) + .06 * cloud(p + 6, .25))[:, None]
    rgb, gloss, height = furred(fur, strand)
    # leathery skin: thin folds across the face, with pores between them
    fold = np.exp(-(noise(p * [1, 3.0, 1], .024) / .22) ** 2) + .7 * np.exp(-(noise(p * [1, 2.0, 1] + 3, .011) / .20) ** 2)
    crease = .55 - .85 * np.clip(fold, 0, 1.2)
    pore = noise(p, .0022) * .30 + noise(p + 2, .0045) * .25
    q = p - info["head"]
    for kind, colour in (("face", [92, 72, 62]), ("hand", [74, 58, 50])):
        w = smooth(skin[kind] + cloud(p, .02) * .10, .40, .68)
        c = np.float32(colour) * (1 + .24 * crease + .14 * pore + .13 * cloud(p, .05))[:, None]
        if kind == "face":
            c = mix(c, [52, 38, 34], smooth(.012 - np.abs(q[:, 1] + .0785), 0, .010) * smooth(.052 - np.abs(q[:, 0]), 0, .015) * .7)
            c = mix(c, [44, 33, 30], smooth(.026 - np.hypot(np.abs(q[:, 0]) - .038, q[:, 1] - .006), 0, .018) * .6)
            c = mix(c, [24, 17, 16], smooth(.0075 - np.hypot(np.abs(q[:, 0]) - .016, q[:, 1] + .041), 0, .004) * (q[:, 2] < -.145))
        rgb = mix(rgb, c, w)
        gloss = gloss * (1 - w) + (.24 + .08 * crease) * w
        height = height * (1 - w) + (crease * 1.0 + pore * .9) * w
    w = smooth(skin["claw"], .4, .7)
    rgb = mix(rgb, np.float32([62, 52, 42]) * (1 + .12 * pore)[:, None], w)
    gloss = gloss * (1 - w) + .35 * w
    height *= 1 - w
    return eyes(rgb, gloss, height, q, skin["eye"], [(.038, .006, -.116)], .0125, [176, 96, 26], slit=False, forward=-1)


def uv_step(v, uv, faces, size):
    """Per face, the matrix that turns a direction in metres into texels."""
    e = np.stack([v[faces[:, 1]] - v[faces[:, 0]], v[faces[:, 2]] - v[faces[:, 0]]], 2)
    u = np.stack([uv[faces[:, 1]] - uv[faces[:, 0]], uv[faces[:, 2]] - uv[faces[:, 0]]], 2) * size
    return (u @ np.linalg.pinv(e, rcond=1e-4)).astype(np.float32)


def bake(v, uv, faces, size, attrs, unpack, colour, strength, length, width, cover=5):
    """attrs: point, normal and fur direction of every vertex."""
    mask, data, owner = rasterise(uv, faces, size, attrs)
    m = uv_step(v, uv, faces, size)[owner[mask]]
    step = np.zeros((size, size, 2), np.float32)
    step[mask] = np.einsum("nij,nj->ni", m, data[mask][:, 6:9])
    scale = np.linalg.norm(step[mask], axis=1)
    texel = np.median(scale)
    step[mask] *= np.minimum(1, 2 * texel / np.maximum(scale, 1e-6))[:, None]
    count = int(cover * mask.sum() / (length * texel * width))
    strand = comb(step, mask, data[..., :3], length, width, count)[mask].astype(np.float32)
    rgb = np.zeros((size, size, 3), np.float32)
    gloss = np.zeros((size, size), np.float32)
    height = np.zeros((size, size), np.float32)
    p, n, skin, info = unpack(data[mask])
    rgb[mask], gloss[mask], height[mask] = colour(p, n, strand, skin, info)
    co = Image.fromarray(np.uint8(np.clip(bleed(rgb, mask), 0, 255)))
    g = np.clip(bleed(gloss, mask), 0, 1)
    smdi = np.stack([np.ones_like(g), g, np.clip(.25 + g * .7, 0, 1)], -1)
    return co, normal_map(height, mask, strength), Image.fromarray(np.uint8(smdi * 255)), mask


# --- fur cards ---------------------------------------------------------------------------------

TILES = 4
ROWS = 8
TILE_TOP = .06


def palette(colour, weight, rows=ROWS):
    """The coat's main colours, so each fur card can match the skin it grows from."""
    rng = np.random.default_rng(2)
    c = colour[rng.choice(len(colour), 6000, p=weight / weight.sum())]
    mid = c[np.argsort(c.sum(1))[np.linspace(200, 5800, rows).astype(int)]]
    for _ in range(25):
        near = np.linalg.norm(c[:, None] - mid[None], axis=2).argmin(1)
        mid = np.stack([c[near == k].mean(0) if (near == k).any() else mid[k] for k in range(rows)])
    return mid[np.argsort(mid.sum(1))].astype(np.float32)


def fur_atlas(rows, size=2048, hairs=150, curl=.10, seed=3):
    """rows: base colours, top to bottom. Each row has TILES clumps, root at the top of the tile."""
    rng = np.random.default_rng(seed)
    ss = 2
    tile = (size // TILES, size // len(rows))
    tw, th = tile[0] * ss, tile[1] * ss
    rgb = np.zeros((size, size, 3), np.float32)
    alpha = np.zeros((size, size), np.float32)
    for r, colour in enumerate(rows):
        for t in range(TILES):
            a = Image.new("L", (tw, th), 0)
            shade = Image.new("L", (tw, th), 118)
            warm = Image.new("L", (tw, th), 128)
            da, ds, dw = ImageDraw.Draw(a), ImageDraw.Draw(shade), ImageDraw.Draw(warm)
            tufts = rng.uniform(.18, .82, 7)
            for i in range(hairs):
                under = i < hairs * .55          # short dense wool first, longer hairs over it
                x0 = rng.uniform(.10, .90)
                reach = 1 - .45 * abs(x0 - .5) * 2
                ln = (rng.uniform(.40, .68) if under else rng.uniform(.66, .97)) * reach
                to = tufts[np.abs(tufts - x0).argmin()]
                lean = rng.normal(0, .035) + (to - x0) * rng.uniform(.3, .8)
                phase, amp = rng.uniform(0, 6.3), rng.uniform(.2, 1) * curl * .09
                w0 = rng.uniform(.009, .015) if under else rng.uniform(.006, .011)
                tone = np.clip(rng.normal(108 if under else 134, 20), 60, 200)
                hue = int(np.clip(rng.normal(128, 40), 20, 236))
                last = None
                for s in np.linspace(0, 1, 20):
                    x = (x0 + lean * s ** 1.5 + amp * np.sin(phase + s * 7) * s) * tw
                    y = (TILE_TOP + s * ln * (1 - TILE_TOP)) * th      # clear of the row above when seen from afar
                    if last:
                        w = max(1, int(w0 * tw * (1 - s) ** .6 + 1))
                        da.line([last, (x, y)], fill=255, width=w)
                        ds.line([last, (x, y)], fill=int(np.clip(tone * (.74 + .46 * s), 0, 255)), width=w)
                        dw.line([last, (x, y)], fill=hue, width=w)
                    last = (x, y)
            am, sm, wm = (np.asarray(z.resize(tile, Image.LANCZOS), np.float32) for z in (a, shade, warm))
            fade = np.clip((np.linspace(0, 1, tile[1]) - TILE_TOP) / .08, 0, 1)[:, None]
            y0, x0 = r * tile[1], t * tile[0]
            c = np.float32(colour) * (sm / 122)[..., None] * (1 + (wm / 128 - 1)[..., None] * np.float32([.07, 0, -.08]))
            # hair colour runs out past each hair, or distant fur would pick up the empty background
            solid = am > 40
            idx = ndimage.distance_transform_edt(~solid, return_distances=False, return_indices=True)
            rgb[y0:y0 + tile[1], x0:x0 + tile[0]] = c[idx[0], idx[1]]
            alpha[y0:y0 + tile[1], x0:x0 + tile[0]] = am / 255 * fade
    out = np.dstack([np.clip(rgb, 0, 255), np.clip(alpha * 1.15, 0, 1) * 255])
    return Image.fromarray(np.uint8(out), "RGBA")


def card_uv(row, tile, rows, x, t):
    pad = .012
    u = (tile + pad + (1 - 2 * pad) * x) / TILES
    v = (row + TILE_TOP + (.985 - TILE_TOP) * t) / rows
    return u, v
