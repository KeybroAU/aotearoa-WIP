"""Colour, shine and relief for each fish, painted on the unrolled side of the body and on the fins."""
import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter, sobel

SIZE = (2048, 1024)                 # whole texture, width then height
BODY = 640                          # rows used by the body: back at the top, belly at the bottom
TILES = dict(dorsal=(0, 384), second=(384, 512), anal=(896, 320), tail=(1216, 384), pectoral=(1600, 256), pelvic=(1856, 96), eye=(1952, 96))
PAD = 6


def smooth(x, a, b):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def mix(a, b, k):
    return a + (np.float32(b) - a) * np.clip(k, 0, 1)[..., None]


def cloud(rng, shape, su, sv=None):
    """Smooth noise, about -2 to 2, with blobs su by sv pixels."""
    sv = sv or su
    step = max(1, int(min(su, sv) / 3))
    small = (shape[0] // step + 2, shape[1] // step + 2)
    n = gaussian_filter(rng.normal(size=small).astype(np.float32), (sv / step, su / step))
    n /= n.std()
    if step > 1:
        n = np.asarray(Image.fromarray(n).resize((small[1] * step, small[0] * step), Image.BICUBIC))
    return n[:shape[0], :shape[1]]


def scales(x, g, size):
    """Overlapping scales. Returns how near each point is to the free edge of its scale, and its height."""
    r = size * .78
    edge, rise = np.ones_like(x), np.zeros_like(x)
    row = np.round(g / (size * .5)).astype(int)
    best = np.full(x.shape, np.inf, np.float32)
    for dr in (-1, 0, 1):
        k = row + dr
        off = (k % 2) * .5 * size
        for dc in (-1, 0, 1):
            cx = (np.round((x - off) / size) + dc) * size + off
            d = np.hypot(x - cx, (g - k * size * .5) * 1.15)
            top = (d < r) & (cx < best)                       # the scale nearer the head lies on top
            best = np.where(top, cx, best)
            edge = np.where(top, d / r, edge)
            rise = np.where(top, (x - cx) / r, rise)
    return edge, rise


def spots(rng, x, g, where, count, lo, hi, ragged=.25, gap=1.5):
    """Spots dropped where `where` allows. Returns 0..1 strength and distance from each edge in spot radii."""
    near = np.full(x.shape, 9., np.float32)
    ys, xs = np.nonzero(where > rng.random(where.shape) * 1.0)
    done = []
    for i in rng.permutation(len(ys))[:count * 12]:
        cx, cg, r = x[ys[i], xs[i]], g[ys[i], xs[i]], rng.uniform(lo, hi)
        if any((cx - a) ** 2 + (cg - b) ** 2 < (gap * (r + c)) ** 2 for a, b, c in done):
            continue
        done.append((cx, cg, r))
        pu, pv = x[0, 1] - x[0, 0], max(abs(g[ys[i] - 1, xs[i]] - cg), 1e-6)
        a, b = int(r * 3 / pu) + 2, int(r * 3 / pv) + 2
        win = np.s_[max(0, ys[i] - b):ys[i] + b, max(0, xs[i] - a):xs[i] + a]
        dx, dg = x[win] - cx, g[win] - cg
        th = np.arctan2(dg, dx)
        wob = 1 + ragged * (np.sin(th * 2 + rng.uniform(0, 6)) * .6 + np.sin(th * 3 + rng.uniform(0, 6)) * .4)
        near[win] = np.minimum(near[win], np.hypot(dx, dg) / (r * wob))
        if len(done) >= count:
            break
    return near


class Side:
    """Every texel of the body: s along, k up (1 back, -1 belly), x and g in metres along and around."""

    def __init__(self, name, f, outline):
        self.name, self.f, self.rng = name, f, np.random.default_rng(sum(map(ord, name)))
        w, h = SIZE[0], BODY
        L = f["length"]
        u = (np.arange(w, dtype=np.float32) + .5) / w
        v = (np.arange(h, dtype=np.float32) + .5) / h
        top, bottom, half = (np.float32(a) for a in outline(u * f["body_end"]))
        phi = v[:, None] * np.pi
        self.s = np.broadcast_to(u * f["body_end"], (h, w))
        self.k = np.broadcast_to(np.cos(phi), (h, w)).astype(np.float32)
        self.x = self.s * L
        self.h = (top + bottom) / 2 + (top - bottom) / 2 * self.k        # height as a fraction of the length
        ring = np.pi * np.sqrt(((top - bottom) ** 2 / 4 + half ** 2) / 2) * L
        self.g = v[:, None] * ring[None]
        self.px, self.py = L * f["body_end"] / w, float(np.median(ring)) / h
        self.shape = (h, w)
        self.rise = np.zeros(self.shape, np.float32)                     # relief in metres
        self.top, self.bottom = top, bottom

    def cloud(self, size, stretch=1.0):
        return cloud(self.rng, self.shape, size * stretch / self.px, size / self.py)

    def up(self, lo, hi):
        """0 below height lo to 1 above hi, with a slightly uneven border."""
        return smooth(self.k + self.cloud(.02, 3) * .035, lo, hi)


def silver(a, back, flank, belly, line=.35, soft=.5):
    rgb = np.broadcast_to(np.float32(flank), a.shape + (3,)).copy()
    rgb = mix(rgb, back, a.up(line - soft / 2, line + soft / 2))
    rgb = mix(rgb, belly, 1 - a.up(-.85, -.35))
    shine = a.cloud(.0035, 6) * .5 + a.cloud(.012, 4) * .5
    return rgb * (1 + .045 * shine)[..., None]


def body_colour(a):
    n, r = a.name, a.rng
    s, k = a.s, a.k
    if n == "snapper":
        c = silver(a, (176, 98, 78), (212, 164, 146), (230, 220, 212), .45, 1.2)
        c = mix(c, (196, 132, 74), a.up(.1, .7) * .28 * smooth(a.cloud(.03), -.6, 1.2))
        d = spots(r, a.x, a.g, (k > -.25) * (k < .9) * (s > .26) * .8, 130, .0011, .0021, .15, 2.6)
        c = mix(c, (92, 168, 214), (1 - smooth(d, .6, 1.5)) * .85)
        c = mix(c, (150, 62, 54), (1 - smooth(np.hypot((s - .10) / .07, (a.h - .11) / .05), .5, 1.2)) * .4)
        return c, .62
    if n == "bluecod":
        c = silver(a, (62, 92, 100), (104, 138, 140), (214, 214, 200), .25, .8)
        c = mix(c, (72, 72, 54), smooth(a.cloud(.016, 1.3), .3, 1.5) * a.up(-.25, .3) * .55)
        bars = np.sin(s * 46 + a.cloud(.03) * .7)
        c = mix(c, (52, 66, 66), smooth(bars, .25, .95) * a.up(-.1, .45) * .40)
        c = mix(c, (76, 134, 158), smooth(a.cloud(.022, 2), .1, 1.4) * a.up(-.5, .1) * .40)
        c = mix(c, (64, 116, 142), (s < .25) * a.up(-.5, .2) * .38)
        return c, .42
    if n == "hoki":
        c = silver(a, (72, 88, 116), (176, 184, 194), (214, 216, 216), .48, .55)
        c = mix(c, (92, 84, 130), a.up(.2, .8) * smooth(a.cloud(.05, 2), -.4, 1.2) * .30)
        c = mix(c, (44, 48, 62), smooth(s, .62, .97) * .5)
        return c, .85
    if n == "kahawai":
        c = silver(a, (58, 92, 98), (172, 186, 186), (226, 228, 222), .34, .65)
        d = spots(r, a.x, a.g, (k > .05) * (s > .22) * .9, 190, .0022, .0040, .45, 1.15)
        c = mix(c, (34, 54, 62), (1 - smooth(d, .55, 1.25)) * .78 * a.up(-.05, .25))
        c = mix(c, (196, 178, 112), np.exp(-((s - .22) / .03) ** 2) * (np.abs(k) < .5) * .25)
        return c, .78
    if n == "kingfish":
        c = silver(a, (34, 74, 84), (184, 196, 196), (230, 230, 224), .30, .40)
        band = np.exp(-((k - .16 - a.cloud(.05, 4) * .02) / .10) ** 2) * smooth(s, .07, .16)
        c = mix(c, (190, 150, 50), band * .85)
        c = mix(c, (60, 110, 120), np.exp(-((k - .42) / .12) ** 2) * .4)
        return c, .80
    if n == "tarakihi":
        c = silver(a, (122, 130, 134), (190, 194, 196), (226, 226, 222), .45, .9)
        wob = a.cloud(.02) * .006
        saddle = smooth(s + wob, .205, .235) * (1 - smooth(s + wob, .285 + .02 * k, .320 + .02 * k))
        c = mix(c, (26, 27, 30), saddle * a.up(-.05, .30) * .96)
        c = mix(c, (150, 156, 150), smooth(a.cloud(.03, 2), .4, 1.6) * .22)
        return c, .76
    if n == "gurnard":
        c = silver(a, (158, 62, 44), (186, 96, 72), (226, 212, 202), -.05, .55)
        c = mix(c, (122, 34, 28), smooth(a.cloud(.012, 1.4), .3, 1.6) * a.up(-.2, .3) * .55)
        c = mix(c, (216, 128, 88), smooth(a.cloud(.020), .5, 1.6) * a.up(-.35, .1) * .40)
        return c, .34
    if n == "browntrout":
        c = silver(a, (74, 64, 36), (158, 126, 62), (222, 204, 150), .42, 1.1)
        c = mix(c, (186, 156, 84), smooth(a.cloud(.035, 2), .2, 1.5) * .3)
        for count, lo, hi, col, where in ((125, .0022, .0042, (34, 28, 20), (k > -.15) * (s > .05)), (42, .0022, .0034, (176, 46, 26), (np.abs(k + .02) < .32) * (s > .22))):
            d = spots(r, a.x, a.g, where * .8, count, lo, hi, .22, 1.9)
            c = mix(c, (204, 182, 122), np.exp(-((d - 1.45) / .35) ** 2) * .62 * (1 - a.up(.45, .95)))
            c = mix(c, col, (1 - smooth(d, .75, 1.15)) * .92)
        return c, .52
    if n == "rainbowtrout":
        c = silver(a, (70, 88, 66), (176, 182, 172), (226, 224, 214), .45, .7)
        band = np.exp(-((k - .02 - a.cloud(.06, 3) * .03) / .24) ** 2) * smooth(s, .04, .12)
        c = mix(c, (206, 92, 104), band * .66)
        c = mix(c, (214, 84, 92), np.exp(-((s - .14) / .035) ** 2 - ((k + .1) / .4) ** 2) * .5)
        d = spots(r, a.x, a.g, (k > -.12) * (s > .05) * (.35 + .65 * a.up(.1, .7)), 380, .0010, .0023, .30, 1.35)
        c = mix(c, (24, 26, 24), (1 - smooth(d, .7, 1.2)) * .9)
        return c, .70
    c = silver(a, (34, 31, 26), (58, 52, 40), (136, 126, 100), -.10, .9)          # eel
    c = mix(c, (82, 72, 48), smooth(a.cloud(.025, 2), .5, 1.8) * .30)
    return c, .74


def head(a, c, gloss):
    """Mouth, gill covers, nostrils and the lateral line, as relief and colour."""
    f, s, h, L = a.f, a.s, a.h, a.f["length"]
    dark = np.float32((26, 18, 16))
    size = f["eye"][2] / .018
    gs, arc = f["gill"]
    mid = (np.interp(gs, a.s[0], a.top) + np.interp(gs, a.s[0], a.bottom)) / 2
    tall = np.interp(gs, a.s[0], a.top) - mid
    rel = np.clip((h - mid) / tall, -1.3, 1.3)
    for at, depth, width, tone in ((gs, .0016, .0042, .62), (gs - .28 * gs, .0007, .0034, .20)):
        line = at + arc * (1 - rel ** 2) - .25 * at * np.maximum(-rel - .25, 0) ** 1.3
        d = (s - line) / width
        inside = smooth(rel, -1.25, -.9) * (1 - smooth(rel, .55, .85))
        a.rise += inside * depth * (1 - smooth(d, -1.2, .15)) * smooth(d, -14, -1)        # the plate stands proud, then drops
        c = mix(c, dark, np.exp(-((d - .35) / .55) ** 2) * inside * tone)
        c = mix(c, c * 1.10, np.exp(-((d + 1.8) / 1.1) ** 2) * inside * .6)
        if tone > .5:                                                            # a little blood from the gills
            c = mix(c, (122, 40, 34), smooth(d, -.5, .4) * (1 - smooth(d, .6, np.maximum(1.2, 3.5 + a.cloud(.006) * 1.6))) * inside * smooth(-rel, -.3, .7) * .45)
    my, mx, mh = f["mouth"]                             # corner of the mouth is at mx, mh
    t = np.clip(s / mx, 0, 1)
    d = (h - (my + (mh - my) * t ** 1.4)) / (.0030 * size + .0009)
    inside = 1 - smooth(s, mx * .93, mx * 1.03)
    a.rise -= np.exp(-d ** 2) * inside * .0022
    a.rise += (np.exp(-((d - 2.6) / 1.5) ** 2) + np.exp(-((d + 2.6) / 1.5) ** 2)) * inside * .0011      # lips
    c = mix(c, dark, np.exp(-(d / .85) ** 2) * inside * .76)
    c = mix(c, c * .5 + np.float32((96, 62, 56)), (np.exp(-((d - 2.4) / 1.3) ** 2) + np.exp(-((d + 2.4) / 1.3) ** 2)) * inside * .35)
    ex, eh, er = f["eye"]
    for dx in (1.75, 2.25):
        d = np.hypot(s - (ex - er * dx), h - (eh + er * .35)) / (er * .17)
        c, a.rise = mix(c, dark, (1 - smooth(d, .5, 1.1)) * .8), a.rise - np.exp(-d ** 2) * .0008
    d = np.hypot(s - ex, h - eh) / er
    c = mix(c, c * .62, np.exp(-((d - 1.05) / .22) ** 2) * .8)
    a.rise += np.exp(-((d - 1.25) / .25) ** 2) * .0007
    lat = .42 - .40 * smooth(s, gs, f["body_end"] * .8)
    on = np.exp(-((a.k - lat) / .018) ** 2) * smooth(s, gs, gs + .04)
    dash = .6 + .4 * np.sin(a.x / max(f["scale"], .004) * 2 * np.pi)
    c = mix(c, c * .55, on * dash * .60)
    a.rise += on * dash * .0003
    bone = smooth(gs * .92 - s, 0, .03)                # bare skin over the skull
    if a.name == "gurnard":                            # plates of bone with rough ridges
        ridge = np.abs(a.cloud(.008)) * .8 + np.abs(a.cloud(.003))
        a.rise += bone * a.up(-.25, .1) * .0007 * np.exp(-ridge)
        c = mix(c, c * .72, bone * a.up(-.25, .1) * np.exp(-ridge * 2.5) * .8)
    return c, gloss * (1 - .15 * bone), bone


def worn(c, k):
    """Take some of the life out of the colour."""
    return mix(c, c.mean(-1, keepdims=True) * np.float32((1.01, 1.0, .97)), np.full(c.shape[:2], k))


def body(name, f, outline):
    a = Side(name, f, outline)
    c, gloss = body_colour(a)
    c, gloss, bone = head(a, c, gloss)
    gloss = np.broadcast_to(gloss, a.shape) * (1 + .10 * a.cloud(.01))
    size = f["scale"]
    if size:
        edge, rise = scales(a.x, a.g, size)
        skin = (1 - bone) * smooth(a.k, -1.0, -.8)
        small = min(1, size / .008)
        a.rise += rise * skin * size * .050
        c = c * (1 + skin * small * (.13 * smooth(-rise, -.9, .7) - .07))[..., None]
        c = mix(c, c * .58, smooth(edge, .80, 1.0) * skin * small * .60)
        gloss = gloss * (1 + skin * .25 * (rise - .3))
    a.rise += a.cloud(.0030) * .00005 + a.cloud(.015) * .00015
    c = worn(c, .24) * (1 + .018 * a.cloud(.0012))[..., None]
    blotch = a.cloud(.030, 1.6) * .6 + a.cloud(.009, 1.5) * .4                 # handled, drying skin is never even
    c = mix(c * (.90 + .055 * blotch)[..., None], (150, 134, 108), smooth(blotch, 0, 2.6) * .16)
    c = mix(c, (176, 134, 118), smooth(-a.k + a.cloud(.02, 2) * .12, .55, 1.0) * smooth(a.cloud(.030, 2.5), -1.2, 2.4) * .22)
    gloss = gloss * (1 - .18 * smooth(blotch, 0, 1.8))
    c = c * (1 - .28 * smooth(-a.s, -.012, 0))[..., None]
    return np.clip(c, 0, 255), np.clip(gloss, 0, 1), a.rise, (a.px, a.py)


# --- fins ------------------------------------------------------------------------------------------

FIN = dict(   # base colour, tip colour, ray colour
    snapper=((196, 134, 118), (176, 112, 112), (222, 174, 158)), bluecod=((92, 104, 88), (70, 104, 118), (150, 152, 126)),
    hoki=((96, 102, 116), (40, 42, 52), (150, 154, 160)), kahawai=((98, 110, 106), (56, 66, 70), (150, 158, 150)),
    kingfish=((176, 150, 60), (150, 132, 52), (206, 184, 96)), tarakihi=((136, 140, 142), (92, 96, 100), (188, 190, 190)),
    gurnard=((178, 86, 64), (154, 66, 54), (208, 132, 104)), browntrout=((132, 104, 54), (104, 80, 44), (172, 142, 82)),
    rainbowtrout=((126, 130, 104), (110, 108, 88), (166, 166, 134)), eel=((52, 46, 34), (36, 32, 26), (74, 66, 48)))


def fin(name, f, part, w, h):
    """One fin tile: across is along the base, down is from base to tip."""
    rng = np.random.default_rng(sum(map(ord, name + part)))
    base, tip, ray = (np.float32(x) for x in FIN[name])
    if name == "tarakihi" and part == "pectoral" or name in ("bluecod", "browntrout") and part == "pelvic":
        ray = ray * .9 + 20
    if name == "browntrout" and part in ("pelvic", "pectoral", "anal"):
        base, tip = np.float32((166, 126, 54)), np.float32((136, 100, 46))
    if name == "rainbowtrout" and part in ("pelvic", "anal"):
        base, tip, ray = np.float32((188, 128, 112)), np.float32((196, 148, 130)), np.float32((208, 164, 148))
    if name == "gurnard" and part == "pectoral":
        base, tip, ray = np.float32((110, 118, 78)), np.float32((62, 110, 112)), np.float32((196, 142, 100))
    a, r = np.meshgrid((np.arange(w) + .5) / w, (np.arange(h) + .5) / h)
    a, r = a.astype(np.float32), r.astype(np.float32)
    rays = dict(dorsal=f["dorsal"][4], second=(f["second"] or f["dorsal"])[4], anal=f["anal"][4], tail=26, pectoral=f["pectoral"][7], pelvic=(f["pelvic"] or [0] * 8)[7] or 6)[part]
    bend = a + .02 * np.sin(r * 2.2)
    off = np.abs((bend * rays) % 1 - .5) * 2                              # 1 on a ray, 0 between
    soft = smooth(r, .35, .9) * (0 if part == "dorsal" and f["dorsal"][5] else 1)   # soft rays split towards the tip
    split = np.abs((bend * rays * 2) % 1 - .5) * 2
    line = smooth(off, .62, .95) * (1 - soft * .6) + smooth(split, .62, .95) * soft * .6
    joint = .85 + .15 * np.sin(r * 90 + np.floor(bend * rays) * 1.7)
    c = np.broadcast_to(base, (h, w, 3)).copy()
    c = mix(c, tip, smooth(r, .25, 1))
    c = c * (1 + .07 * cloud(rng, (h, w), 14, 20))[..., None]
    c = mix(c, c * .66, (1 - line) * .55)
    c = mix(c, ray, line * joint * .60)
    if name == "snapper" and part == "tail":
        c = mix(c, (150, 62, 58), smooth(r, .85, 1) * .7)
    if name == "gurnard" and part == "pectoral":
        edge = smooth(r, .88, .97)
        c = mix(c, (74, 156, 206), edge * .95)
        dark = np.exp(-((a - .70) / .15) ** 2 - ((r - .55) / .20) ** 2)
        c = mix(c, (20, 26, 30), dark * .92)
        d = spots(rng, a * .1, r * .1, (dark > .25) * .9, 16, .0016, .0026, .1, 1.5)
        c = mix(c, (132, 200, 222), 1 - smooth(d, .7, 1.2))
    if name in ("browntrout", "rainbowtrout") and (part == "dorsal" or part == "tail" and name == "rainbowtrout"):
        size = .0024 if name == "browntrout" else .0021
        d = spots(rng, a * .1, r * .1 * h / w, np.full((h, w), .9), 46 if part == "dorsal" else 70, size * .8, size * 1.3, .25, 1.5)
        c = mix(c, (28, 24, 20), (1 - smooth(d, .7, 1.2)) * .85)
    if name == "kingfish" and part == "tail":
        c = mix(c, (198, 166, 56), np.full((h, w), .45))
    if name == "tarakihi" and part == "dorsal":
        c = mix(c, (40, 42, 46), np.exp(-(a / .10) ** 2) * .6)
    c = worn(c, .22) * .93
    rise = line * .00035 * (1 - r * .5)
    return np.clip(c, 0, 255), np.full((h, w), .42, np.float32) + line * .12, rise


def eye(name, n):
    y, x = np.mgrid[0:n, 0:n].astype(np.float32)
    x, y = (x + .5) / n * 2 - 1, (y + .5) / n * 2 - 1
    r, th = np.hypot(x, y), np.arctan2(y, x)
    rng = np.random.default_rng(3)
    ring = dict(snapper=(196, 138, 96), bluecod=(120, 132, 116), hoki=(176, 186, 188), kahawai=(196, 190, 150), kingfish=(190, 180, 130),
                tarakihi=(196, 196, 186), gurnard=(190, 130, 82), browntrout=(176, 148, 84), rainbowtrout=(186, 178, 130), eel=(112, 96, 60))[name]
    pupil = dict(hoki=.58, eel=.50).get(name, .46)
    streak = gaussian_filter(rng.normal(size=256), 1.2, mode="wrap")
    c = np.broadcast_to(np.float32(ring), (n, n, 3)) * (.88 + .22 * streak[((th / np.pi + 1) * 127.9).astype(int)][..., None])
    c = mix(c, (236, 226, 190), np.exp(-((r - pupil - .07) / .05) ** 2) * .6)
    c = mix(c, (10, 11, 14), 1 - smooth(r, pupil - .03, pupil + .04))
    c = mix(c, (30, 26, 24), smooth(r, .78, .98) * .85)
    c = mix(c, (150, 160, 170), np.exp(-(((x + .2) / .32) ** 2 + ((y + .25) / .2) ** 2)) * .16)        # a little cloudy: it is dead
    return np.clip(c, 0, 255), np.full((n, n), .95, np.float32), np.zeros((n, n), np.float32)


def normal(rise, px, py):
    """Relief in metres to a normal map, the way the other Keybros models do it."""
    gx, gy = sobel(rise, 1) / 8 / px, sobel(rise, 0) / 8 / py
    n = np.stack([-gx, -gy, np.ones_like(rise)], -1)
    return n / np.linalg.norm(n, axis=-1, keepdims=True)


def texture(name, f, outline, folder):
    w, h = SIZE
    co, gl, no = np.zeros((h, w, 3), np.float32), np.full((h, w), .4, np.float32), np.zeros((h, w, 3), np.float32)
    no[..., 2] = 1
    c, g, rise, (px, py) = body(name, f, outline)
    co[:BODY], gl[:BODY], no[:BODY] = c, g, normal(rise, px, py)
    stump = gaussian_filter(c[:, -40:].mean(1), (12, 0))[::-1]               # body colour where the tail starts, belly first
    for part, (x0, tw) in TILES.items():
        th = 96 if part == "eye" else h - BODY
        c, g, rise = eye(name, tw) if part == "eye" else fin(name, f, part, tw, th)
        if part == "tail":
            row = stump[np.linspace(0, BODY - 1, tw).astype(int)][None]
            fade = 1 - smooth((np.arange(th)[:, None] + .5) / th, .10, .42)
            c = c + (row - c) * fade[..., None]
        if part in ("pectoral", "pelvic"):                                       # skin runs onto the base of the fin
            i, j = (np.abs(at - b).argmin() for at, b in ((np.linspace(0, f["body_end"], w), f[part][0] if f[part] else .2), (np.cos(np.linspace(0, np.pi, BODY)), -.25 if part == "pectoral" else -.8)))
            skin = co[max(0, j - 12):j + 12, i:i + 24].mean((0, 1))
            c = mix(c, skin, (1 - smooth((np.arange(th)[:, None] + .5) / th, .04, .30)) * np.ones((1, tw)))
        box = np.s_[BODY:BODY + th, x0:x0 + tw]
        co[box], gl[box], no[box] = c, g, normal(rise, f["length"] * .25 / tw, f["length"] * .1 / th)
    half = (w // 2, h // 2)
    Image.fromarray(np.uint8(co)).save(folder / f"{name}_co.png", optimize=True)
    Image.fromarray(np.uint8(no * 127.5 + 127.5)).resize(half, Image.LANCZOS).save(folder / f"{name}_nohq.png", optimize=True)
    smdi = np.stack([np.ones_like(gl), gl * .75, np.clip(.25 + gl * .6, 0, 1)], -1)
    Image.fromarray(np.uint8(smdi * 255)).resize((w // 4, h // 4), Image.LANCZOS).save(folder / f"{name}_smdi.png", optimize=True)


# --- fillets ---------------------------------------------------------------------------------------

STAGES = ("raw", "baked", "boiled", "dried", "burned", "rotten")
FLESH = dict(white=((188, 166, 152), (210, 197, 182)), pink=((224, 122, 88), (246, 186, 156)), dark=((176, 98, 86), (214, 156, 140)))


def fillet(kind, stage, folder, w=1024, h=512):
    """Left half of the tile is the flesh, right half the skin side. Nose end at the top... across is the width."""
    rng = np.random.default_rng(11)
    n = w // 2
    a, b = np.meshgrid((np.arange(n) + .5) / n * 2 - 1, (np.arange(h) + .5) / h)      # across, along
    a, b = a.astype(np.float32), b.astype(np.float32)
    meat, fat = (np.float32(c) for c in FLESH[kind])
    wob = cloud(rng, (h, n), 40) * .03
    flake = (b * 17 + np.abs(np.abs(a) - .42) * 5.5 + wob * 6) % 1                       # W-shaped muscle bands
    band = np.exp(-((flake - .5) / .10) ** 2)
    c = np.broadcast_to(meat, (h, n, 3)).copy()
    c = mix(c, fat, band * .75)
    c = mix(c, meat * np.float32((.86, .66, .62)), np.exp(-(a / .07) ** 2) * .65)           # blood line down the middle
    c = c * (1 + .04 * cloud(rng, (h, n), 5) + .04 * cloud(rng, (h, n), 24))[..., None]
    grey = np.float32((126, 128, 126)) if kind != "pink" else np.float32((120, 116, 96))
    edge, _ = scales(b * .22, (a + 1) * .04, .0062)
    under = mix(np.broadcast_to(grey, (h, n, 3)).copy(), (206, 204, 196), smooth(np.abs(a + wob), .15, .9))
    under = mix(under, under * .6, smooth(edge, .78, 1) * .7) * (1 + .05 * cloud(rng, (h, n), 30))[..., None]
    c = np.concatenate([c, under], 1)
    rise = np.concatenate([-band * .5, -smooth(edge, .8, 1) * .3], 1)
    big, fine = cloud(rng, (h, w), 46), cloud(rng, (h, w), 7)
    gloss = .45
    if stage == "baked":
        c = mix(c * .45 + 128 * np.float32((1.0, .93, .82)), (190, 126, 58), smooth(big * .8 + fine * .5, -1.6, 1.3) * .74)
        c = mix(c, (112, 64, 30), smooth(big + fine * .8, 1.1, 2.3) * .65)
        gloss = .40
    elif stage == "boiled":
        c, gloss = c * .40 + np.float32((146, 142, 134)), .58
    elif stage == "dried":
        c = mix(c * .62, (126, 70, 36), np.full((h, w), .50))
        c, gloss = mix(c, c * .6, smooth(fine + big * .5, .6, 1.8) * .7), .30
    elif stage == "burned":
        c = mix(c * .18, (20, 17, 15), smooth(big + fine, -1.2, .8) * .85)
        c, gloss = mix(c, (92, 84, 76), smooth(fine - big * .4, 1.5, 2.4) * .5), .10
    elif stage == "rotten":
        c = mix(c * .72, (104, 108, 62), smooth(big, -.6, 1.4) * .62)
        c = mix(c, (50, 54, 36), smooth(fine + big * .6, .9, 2.0) * .75)
        gloss = .5
    Image.fromarray(np.uint8(np.clip(c, 0, 255))).save(folder / f"fillet_{kind}_{stage}_co.png", optimize=True)
    if stage == "raw" and kind == "white":
        Image.fromarray(np.uint8(normal(gaussian_filter(rise, 1.2) * .0011, .00016, .0004) * 127.5 + 127.5)).save(folder / "fillet_nohq.png", optimize=True)
    return gloss
