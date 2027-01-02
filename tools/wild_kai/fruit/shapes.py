"""Plant and fruit geometry. y is up, metres. uv counts down from the top of the texture, as DayZ does."""
import numpy as np

from studio import tube

UP = np.array((0, 1., 0))


def unit(v):
    return v / np.maximum(np.linalg.norm(v, axis=-1, keepdims=True), 1e-9)


def smooth(v, f):
    """Point normals, joined across texture seams."""
    n = np.zeros_like(v)
    for q in f:
        a = v[list(q)]
        n[list(q)] += np.cross(a[2] - a[0], a[3] - a[1]) if len(q) > 3 else np.cross(a[1] - a[0], a[2] - a[0])
    _, same = np.unique(np.round(v, 5), axis=0, return_inverse=True)
    same = same.ravel()
    total = np.zeros((same.max() + 1, 3))
    np.add.at(total, same, n)
    return unit(total[same])


class Part:
    """Meshes that share one texture."""
    def __init__(self, skin):
        self.skin, self.v, self.f, self.n, self.uv, self.count = skin, [], [], [], [], 0

    def add(self, v, f, n, uv):
        self.v.append(np.asarray(v, float)), self.n.append(np.asarray(n, float)), self.uv.append(np.asarray(uv, float))
        self.f += [tuple(int(i) + self.count for i in q) for q in f]
        self.count += len(v)

    def solid(self, v, f, uv):
        v = np.asarray(v, float)
        c = np.array([v[list(q)[:3]] for q in f])
        if np.einsum("ij,ij->i", c[:, 0] - v.mean(0), np.cross(c[:, 1] - c[:, 0], c[:, 2] - c[:, 0])).sum() < 0:
            f = [tuple(reversed(q)) for q in f]
        self.add(v, f, smooth(v, f), uv)

    def done(self):
        return np.vstack(self.v), self.f, np.vstack(self.n), np.vstack(self.uv)


# --- fruit ---------------------------------------------------------------------------------------

def profile(shape, t):
    """Radius (1 = widest) and height (0 stalk end to 1 far end) of each fruit."""
    a = np.pi * t
    y = (1 - np.cos(a)) / 2
    r = np.sin(a)
    if shape == "feijoa":
        r = r ** .82 * (1 - .05 * np.cos(a))
    elif shape == "tamarillo":
        r = r ** .9 * (1 + .16 * np.cos(a * .9 + 2.6))
    elif shape == "lemon":
        r = np.maximum(r ** .85 * (y < .999), 0)
        nip = np.exp(-((y - .97) / .05) ** 2) * .14
        r = np.where(y > .9, np.maximum(r * .80, nip), r)
    elif shape == "kiwifruit":
        r = r ** .74
    return r, y


def globe(shape, size, sides, rings, hang=True):
    """Fruit hanging from the origin. size = widest radius, half length."""
    t = np.linspace(0, 1, rings + 1)
    r, y = profile(shape, t)
    w = np.linspace(0, 2 * np.pi, sides + 1)
    v = np.stack([np.outer(r, np.cos(w)) * size[0], np.repeat(-y[:, None] * 2 * size[1], sides + 1, 1), np.outer(r, np.sin(w)) * size[0]], -1).reshape(-1, 3)
    uv = np.stack([np.tile(w / (2 * np.pi), rings + 1), np.repeat(t, sides + 1)], 1)
    s = sides + 1
    f = []
    for i in range(rings):
        for k in range(sides):
            q = (i * s + k, i * s + k + 1, (i + 1) * s + k + 1, (i + 1) * s + k)
            f.append((q[0], q[2], q[3]) if i == 0 else (q[0], q[1], q[2]) if i == rings - 1 else q)
    return v, f, uv


def berry(size, detail, rng):
    """A blackberry: small beads packed on a core (near), or a lumpy globe (far)."""
    if detail < 2:
        v, f, uv = globe("plain", size, 5, 3)
        return [(v, f, uv * (1, .05) + (0, .01) if rng.random() < .35 else uv * (1, .8) + (0, .12))]
    v, f, uv = globe("plain", (size[0] * .8, size[1] * .9), 6, 4)
    out = [(v, f, uv * (1, .8) + (0, .12))]
    rows = (5, 7, 7, 6, 3)
    for i, n in enumerate(rows):
        y = -size[1] * 2 * (.12 + .78 * i / (len(rows) - 1))
        c = np.sqrt(max(.05, 1 - ((y + size[1]) / size[1]) ** 2)) * size[0] * .74
        for k in range(n):
            a = 2 * np.pi * (k + .5 * (i % 2)) / n + rng.normal(0, .06)
            b = size[0] * rng.uniform(.34, .41)
            v, f, uv = globe("plain", (b, b), 6 if detail > 2 else 4, 3 if detail > 2 else 2)
            out.append((v + (np.cos(a) * c, y + b, np.sin(a) * c), f, uv * (1, .8) + (0, .12)))
    return out


def rotation(down):
    """Turns straight down (-y) to the given direction."""
    b = -unit(np.asarray(down, float))
    a = unit(np.cross(b, (.3, .1, 1.)))
    return np.stack([a, b, np.cross(a, b)], 1)


def hang_fruit(skin, stalk, shape, size, at, down, detail, rng, stem=0.0):
    """detail 3 in the hand, 2 near, 1 far."""
    r = rotation(down)
    spin = rng.uniform(0, 6.28)
    turn = np.array([[np.cos(spin), 0, np.sin(spin)], [0, 1, 0], [-np.sin(spin), 0, np.cos(spin)]])
    m = r @ turn
    if shape == "blackberry":
        pieces = berry(size, detail, rng)
    else:
        sides, rings = {3: (22, 16), 2: (7, 5), 1: (5, 3)}[detail]
        pieces = [globe(shape, size, sides, rings)]
    for v, f, uv in pieces:
        skin.solid(v @ m.T + at, f, uv)
    if stem and detail > 1:
        top = at - unit(np.asarray(down, float)) * stem
        v, f, uv = tube([top, (top + at) / 2 + rng.normal(0, stem * .05, 3), at + unit(np.asarray(down, float)) * size[1] * .04], [.0022, .002, .0032], 6 if detail > 2 else 3)
        stalk.solid(v, f, uv * .2)
    if detail > 2 and shape in ("feijoa", "blackberry"):       # the little crown of sepals
        end = -2 * size[1] * .965 if shape == "feijoa" else 0
        for k in range(4 if shape == "feijoa" else 5):
            a = 2 * np.pi * k / (4 if shape == "feijoa" else 5)
            o, s = np.array((np.cos(a), 0, np.sin(a))), np.array((-np.sin(a), 0, np.cos(a)))
            sign = -1 if shape == "feijoa" else .35
            g = size[0]
            v = np.array([o * g * .16 - s * g * .17, o * g * .16 + s * g * .17, o * g * .42 + s * g * .13 + UP * sign * g * .24,
                          o * g * .50 + UP * sign * g * .36, o * g * .42 - s * g * .13 + UP * sign * g * .24]) + (0, end, 0)
            v = v @ m.T + at
            f = [(0, 1, 2), (0, 2, 3), (0, 3, 4)]
            n = np.repeat(unit(o @ m.T + .2 * UP)[None], 5, 0)
            uv = np.array([(0, .2), (.1, .2), (.1, .1), (.05, 0), (0, .1)])
            stalk.add(v, f, n, uv)
            stalk.add(v, [q[::-1] for q in f], n, uv)


# --- leaf cards ----------------------------------------------------------------------------------

def card(part, root, along, face, size, tile, out, bend, rng):
    """One twig picture, seen from both sides."""
    along = unit(along)
    face = unit(face - along * (face @ along))
    side = np.cross(along, face)
    mid = root + along * size * .5 + face * size * bend
    tip = root + along * size
    half = size / 2
    v = np.array([root - side * half, root + side * half, mid - side * half, mid + side * half, tip - side * half, tip + side * half])
    x, y = (tile % 2) * .5, (tile // 2) * .5
    lo, hi = .004, .496
    uv = np.array([(x + u, y + w) for w in (hi, .25, lo) for u in (lo, hi)])
    n = unit(out + face * .35 + (v - v.mean(0)) / size * .5)
    f = [(0, 1, 3, 2), (2, 3, 5, 4)]
    c = np.cross(v[1] - v[0], v[3] - v[0])
    if c @ face < 0:
        f = [q[::-1] for q in f]
    part.add(v, f, n, uv)
    part.add(v, [q[::-1] for q in f], n, uv)


class Plant:
    def __init__(self, name, spec):
        self.name, self.spec, self.c = name, spec, spec["crown"]
        self.rng = np.random.default_rng(sum(map(ord, name)) + 11)
        self.centre, self.size = np.array(self.c["centre"], float), np.array(self.c["size"], float)
        self.lobes = [(unit(self.rng.normal(size=3)), self.rng.uniform(.5, 1)) for _ in range(9)]
        self.branches, self.posts, self.cards, self.fruit = [], [], [], []
        getattr(self, self.c["kind"])()

    def shell(self, d):
        """How far the crown reaches in direction d, 1 = the plain ellipsoid."""
        d = unit(np.asarray(d, float))
        bump = max((max(0, d @ l) ** 7) * s for l, s in self.lobes)
        return 1 - self.c["lumps"] + 1.5 * self.c["lumps"] * bump

    def point(self, d, r):
        d = unit(np.asarray(d, float))
        return self.centre + d * self.size * self.shell(d) * r

    def limb(self, a, b, r0, r1, sag=.0, steps=6, wobble=.05):
        t = np.linspace(0, 1, steps + 1)[:, None]
        a, b = np.asarray(a, float), np.asarray(b, float)
        length = np.linalg.norm(b - a)
        off = self.rng.normal(0, wobble * length, 3)
        pts = a + (b - a) * t + np.sin(np.pi * t) * off + UP * np.sin(np.pi * t) * length * sag
        self.branches.append((pts, np.linspace(r0, r1, steps + 1)))
        return pts

    def skeleton(self, starts, ends, thick, second):
        rng = self.rng
        for s, e in zip(starts, ends):
            pts = self.limb(s, e, thick, thick * .36, .06, 7)
            for j in range(second):
                q = rng.integers(2, 7)
                d = unit(pts[q] - self.centre + rng.normal(0, .8, 3) + UP * .15)
                end = self.point(d, rng.uniform(.72, .92))
                more = self.limb(pts[q], end, thick * .38, thick * .10, .04, 4)
                for _ in range(2):
                    d2 = unit(d + rng.normal(0, .5, 3))
                    self.limb(more[rng.integers(1, 4)], self.point(d2, .93), thick * .15, thick * .05, .02, 3)

    def leaves(self, count, lo=.55):
        rng, c = self.rng, self.c
        floor = self.centre[1] - self.size[1] * (1 - c["low"] * .25)
        while len(self.cards) < count:
            d = unit(rng.normal(size=3))
            r = lo + (1.0 - lo) * rng.random() ** .5
            p = self.point(d, r)
            if p[1] < floor + .1:
                continue
            out = unit((p - self.centre) / self.size)
            along = unit(out * .85 + UP * rng.uniform(-.15, .55) + rng.normal(0, .42, 3))
            face = unit(out * .6 + UP * .6 + rng.normal(0, .45, 3))
            size = c["card"] * rng.uniform(.82, 1.18)
            self.cards.append((p - along * size * .55, along, face, size, 3 if r < .74 else int(rng.integers(0, 3)), unit(out + UP * .35), r))

    def hang(self, pick):
        h, rng = self.spec["hang"], self.rng
        while len(self.fruit) < h["count"]:
            p = pick()
            for _ in range(h.get("bunch", 1)):
                q = p + rng.normal(0, h["size"][0] * (2.2 if h.get("show") else 1.5 if h.get("bunch") else 0) + 1e-6, 3) * (1, .6, 1)
                if all(np.linalg.norm(q - o) > h["size"][0] * 1.75 for o, _, _ in self.fruit[-4:]):
                    self.fruit.append((q, unit(-UP + rng.normal(0, .18, 3)), rng.uniform(.85, 1.12)))

    def low_outside(self, r=(.90, 1.0), up=(-.62, .45)):
        def pick():
            a = self.rng.uniform(0, 2 * np.pi)
            y = self.rng.uniform(*up)
            return self.point((np.cos(a) * np.sqrt(1 - y * y), y, np.sin(a) * np.sqrt(1 - y * y)), self.rng.uniform(*r))
        return pick

    # the shapes

    def bush(self):
        rng, n = self.rng, self.c["stems"]
        a = np.arange(n) * 2 * np.pi / n + rng.normal(0, .25, n)
        starts = [(np.cos(x) * .10, -.1, np.sin(x) * .10) for x in a]
        ends = [self.point((np.cos(x) * .8, rng.uniform(.35, 1.1), np.sin(x) * .8), .74) for x in a]
        self.skeleton(starts, ends, self.c["stem"], 5)
        self.leaves(self.c["cards"])
        self.hang(self.low_outside())

    def round(self):
        rng = self.rng
        fork = np.array((.04, self.centre[1] - self.size[1] * .62, -.03))
        self.limb((0, -.1, 0), fork, self.c["stem"] * 1.25, self.c["stem"], 0, 5, .03)
        a = np.arange(5) * 2 * np.pi / 5 + rng.normal(0, .2, 5)
        self.skeleton([fork - UP * .03] * 5, [self.point((np.cos(x), rng.uniform(.1, 1.0), np.sin(x)), .74) for x in a], self.c["stem"] * .66, 5)
        self.leaves(self.c["cards"])
        self.hang(self.low_outside())

    def umbrella(self):
        rng = self.rng
        fork = np.array((.05, 1.25, .02))
        self.limb((0, -.1, 0), fork, self.c["stem"] * 1.2, self.c["stem"] * .85, 0, 6, .03)
        a = np.arange(6) * 2 * np.pi / 6 + rng.normal(0, .2, 6)
        self.skeleton([fork - UP * .03] * 6, [self.point((np.cos(x), rng.uniform(-.1, .5), np.sin(x)), .72) for x in a], self.c["stem"] * .6, 3)
        self.leaves(self.c["cards"], .35)
        self.hang(self.low_outside((.80, 1.02), (-.72, -.30)))

    def bramble(self):
        rng = self.rng
        for _ in range(self.c["stems"]):
            a, b = rng.uniform(0, 6.28), rng.uniform(.75, 1.12)
            start = np.array((rng.normal(0, .35), -.05, rng.normal(0, .3)))
            end = np.array((np.cos(a) * self.size[0] * b, rng.uniform(.0, .45), np.sin(a) * self.size[2] * b))
            t = np.linspace(0, 1, 9)[:, None]
            arch = rng.uniform(.9, 1.65) * self.size[1]
            pts = start + (end - start) * t + UP * 4 * t * (1 - t) * arch + rng.normal(0, .025, (9, 3))
            self.branches.append((pts, np.linspace(.009, .004, 9)))
            for k in range(3, 9):
                along = unit(pts[min(k, 8)] - pts[k - 1] + rng.normal(0, .35, 3))
                out = unit(pts[k - 1] - self.centre * (1, .2, 1))
                size = self.c["card"] * rng.uniform(.75, 1.05)
                self.cards.append((pts[k - 1], along, unit(out + UP * .6), size, int(rng.integers(0, 3)), unit(out + UP * .5), 1.0))
        self.leaves(self.c["cards"], .5)
        self.hang(self.low_outside((1.03, 1.12), (-.1, .85)))

    def pergola(self):
        rng, (w, _, l), top = self.rng, self.size, self.centre[1]
        for z in (-1.7, 1.7):
            self.posts.append(((0, -.2, z), (0, top - .04, z), .065))
            self.posts.append(((-w + .05, top - .08, z), (w - .05, top - .08, z), .05))
            for s in (-1, 1):
                self.posts.append(((0, top - .75, z), (s * .85, top - .10, z), .035))
        for x in np.linspace(-w + .1, w - .1, 5):
            self.posts.append(((x, top - .01, -l), (x, top - .01, l), .004))
        fork = np.array((.05, top - .12, .05))
        self.limb((.08, -.1, -.02), fork, .062, .045, 0, 8, .05)
        for s in (-1, 1):
            arm = self.limb(fork, (0, top + .01, s * (l - .15)), .036, .016, .0, 8, .015)
            for p in arm[1:]:
                for side in (-1, 1):
                    self.limb(p, (side * (w - rng.uniform(.0, .4)), top + rng.uniform(-.02, .07), p[2] + rng.normal(0, .18)), .010, .004, .01, 4, .03)
        while len(self.cards) < self.c["cards"]:
            x, z = rng.uniform(-w, w), rng.uniform(-l, l)
            edge = max(0, abs(x) - w + .35) / .35
            a = rng.uniform(0, 6.28)
            along = unit(np.array((np.cos(a) + np.sign(x) * edge * 1.3, rng.normal(.05, .16) - edge * .9 * (rng.random() < .5), np.sin(a))))
            size = self.c["card"] * rng.uniform(.8, 1.15)
            y = top + rng.uniform(-.06, .16)
            root = np.array((x, y, z)) - along * size * .5
            root[[0, 2]] = np.clip(root[[0, 2]], (-w, -l), (w, l))
            self.cards.append((root, along, unit(UP + rng.normal(0, .28, 3)), size, 3 if y < top - .02 else int(rng.integers(0, 3)), unit(UP + rng.normal(0, .2, 3)), rng.uniform(.6, 1)))
        self.hang(lambda: np.array((rng.uniform(-w + .25, w - .25), top - rng.uniform(.12, .2), rng.uniform(-l + .2, l - .2))))

    # level of detail

    def parts(self, level):
        rng = np.random.default_rng(level)
        leaf, bark, fruit, stalk, post = (Part(k) for k in ("leaf", "bark", "fruit", "stalk", "post"))
        keep, grow = ((1, 1), (.40, 1.42), (.13, 2.15))[level]
        if self.c["kind"] == "pergola":
            grow = (1, 1.35, 2.0)[level]
        order = sorted(range(len(self.cards)), key=lambda i: -self.cards[i][6] + rng.random() * .45)
        for i in order[:int(len(order) * keep)]:
            root, along, face, size, tile, out, _ = self.cards[i]
            centre = root + along * size * .5
            s = size * grow
            card(leaf, centre - along * s * (.5 if level == 0 else .56), along, face, s, tile, out, .10, rng)
        thin = (0, .006, .03)[level]
        for pts, r in self.branches:
            if r[0] <= thin:
                continue
            if level:
                pts, r = pts[::2 if level == 1 else 3], r[::2 if level == 1 else 3]
                if len(pts) < 2:
                    continue
            sides = (8, 5, 4)[level] if r[0] > .03 else (5, 3, 3)[level] if r[0] > .012 else 3
            v, f, uv = tube(pts, r, sides)
            bark.solid(v, f, uv)
        for a, b, r in self.posts:
            if r < .01 and level:
                continue
            v, f, uv = tube([a, b], [r, r], (8 if r > .01 else 3, 5, 4)[level], .6)
            post.solid(v, f, uv)
        h = self.spec["hang"]
        some = self.fruit if level < 2 else self.fruit[::2]
        detail = (2, 1, 1)[level]
        for at, down, scale in some:
            size = np.array(h["size"]) * scale * (1, 1.05, 1.35)[level] * h.get("show", 1)     # show: drawn bigger on the plant, so you can spot it
            if h["shape"] == "blackberry" and level == 2:
                break
            hang_fruit(fruit, stalk, h["shape"], size, at, down, detail if h["shape"] != "blackberry" else 1, rng, h["drop"] if level == 0 else 0)
        return [p for p in (leaf, bark, fruit, stalk, post) if p.count]


def item(name, spec, level):
    """The fruit in your hand or on the ground, resting on y = 0."""
    rng = np.random.default_rng(5)
    skin, stalk = Part("fruit"), Part("stalk")
    h = spec["hang"]
    detail = (3, 2, 1)[level]
    if h["shape"] == "blackberry":
        spots = [(x * .022 + z * .011, 0, z * .022) for x in (-1, 0, 1) for z in (-.5, .5)] + [(.0, .018, .004), (.016, .018, -.006), (-.014, .018, -.006)]
        for x, y, z in spots:
            a = rng.uniform(0, 6.28)
            d = unit(np.array((np.cos(a), rng.uniform(-.25, .1), np.sin(a))))
            hang_fruit(skin, stalk, "blackberry", np.array(h["size"]) * rng.uniform(.9, 1.1), np.array((x, .0125 + y, z)) - d * h["size"][1], d, detail, rng, 0)
    else:
        r, half = h["size"]
        hang_fruit(skin, stalk, h["shape"], h["size"], np.array((-half, r, 0)), (1, .0, 0), detail, rng, {"tamarillo": .035, "feijoa": .006, "lemon": .005}.get(h["shape"], 0))
    parts = [p for p in (skin, stalk) if p.count]
    low = min(np.vstack(p.v)[:, 1].min() for p in parts)
    for p in parts:
        p.v = [v - (0, low, 0) for v in p.v]
    return parts
