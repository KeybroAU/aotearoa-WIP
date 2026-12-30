"""Mesh building: surface extraction, bone weights, unwrapping, fur cards and level-of-detail."""
import fast_simplification
import numpy as np
import xatlas
from skimage import measure

from sdf import union


def extract(parts, voxel, k, carve=()):
    lo = np.min([p.box()[0] for p in parts], 0) - 4 * voxel
    hi = np.max([p.box()[1] for p in parts], 0) + 4 * voxel
    axes = [np.arange(lo[i], hi[i] + voxel, voxel) for i in range(3)]
    grid = np.stack(np.meshgrid(*axes, indexing="ij"), -1).astype(np.float32)
    d = np.empty(grid.shape[:3], np.float32)
    for i in range(len(axes[0])):
        d[i] = union(parts, grid[i], k)
        for part, soft in carve:
            h = np.clip(0.5 - 0.5 * (d[i] + part.dist(grid[i])) / soft, 0, 1)
            d[i] = d[i] * (1 - h) - part.dist(grid[i]) * h + soft * h * (1 - h)
    v, f, _, _ = measure.marching_cubes(d, 0, spacing=(voxel,) * 3)
    v = v + lo
    used = biggest(len(v), f)
    f = f[used[f[:, 0]]]
    remap = np.cumsum(used) - 1
    return v[used], remap[f]


def biggest(n, f):
    from scipy.sparse import coo_matrix
    from scipy.sparse.csgraph import connected_components
    e = np.vstack([f[:, :2], f[:, 1:]])
    _, lab = connected_components(coo_matrix((np.ones(len(e)), (e[:, 0], e[:, 1])), shape=(n, n)), directed=False)
    return lab == np.bincount(lab).argmax()


def simplify(v, f, faces):
    if len(f) <= faces:
        return v, f
    v, f = fast_simplification.simplify(v.astype(np.float32), f.astype(np.int32), target_count=faces, agg=3)
    return v.astype(float), f


def orient(v, f):
    a, b, c = v[f[:, 0]], v[f[:, 1]], v[f[:, 2]]
    return f if np.einsum("ij,ij->i", a, np.cross(b, c)).sum() > 0 else f[:, ::-1]


def normals(v, f):
    n = np.zeros_like(v)
    fn = np.cross(v[f[:, 1]] - v[f[:, 0]], v[f[:, 2]] - v[f[:, 0]])
    for i in range(3):
        np.add.at(n, f[:, i], fn)
    return n / np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-12)


def influence(parts, v, tau):
    d = np.stack([p.dist(v) for p in parts], 1)
    e = -(d - d.min(1, keepdims=True)) / tau
    w = np.exp(np.maximum(e, -40))
    return w / w.sum(1, keepdims=True)


def bone_weights(parts, v, tau, limit=4):
    inf = influence(parts, v, tau)
    bones = {}
    for i, part in enumerate(parts):
        split = {part.bone: 1.0} if isinstance(part.bone, str) else part.bone(v)
        for name, w in split.items():
            bones[name] = bones.get(name, 0) + inf[:, i] * w
    names = sorted(bones)
    w = np.stack([np.broadcast_to(bones[n], len(v)) for n in names], 1).copy()
    cut = np.sort(w, 1)[:, -limit][:, None] if len(names) > limit else 0
    w[(w < cut) | (w < 0.02)] = 0
    return names, w / w.sum(1, keepdims=True)


def flow(parts, v, n, tau=0.02):
    inf = influence(parts, v, tau)
    d = inf @ np.stack([p.flow / np.linalg.norm(p.flow) for p in parts])
    d = d - n * np.einsum("ij,ij->i", d, n)[:, None]
    ln = np.linalg.norm(d, axis=1, keepdims=True)
    return d / np.maximum(ln, 1e-6)


def skin_weights(parts, v, tau=0.004):
    inf = influence(parts, v, tau)
    out = {}
    for i, p in enumerate(parts):
        out[p.skin] = out.get(p.skin, 0) + inf[:, i]
    return out


def unwrap(v, f, size):
    atlas = xatlas.Atlas()
    atlas.add_mesh(v.astype(np.float32), f.astype(np.uint32))
    chart, pack = xatlas.ChartOptions(), xatlas.PackOptions()
    chart.max_iterations = 4
    chart.max_cost = 6.0
    pack.padding = 6
    pack.resolution = size
    pack.bilinear = True
    atlas.generate(chart, pack)
    vmap, idx, uv = atlas[0]
    return vmap, idx.astype(int), uv


def cards(v, f, n, direction, density, length, width, count, lift, segments, seed, droop=0.0):
    """Strips of fur along the surface. Returns quads as (points, normals, uv-in-strip, root index)."""
    rng = np.random.default_rng(seed)
    a, b, c = v[f[:, 0]], v[f[:, 1]], v[f[:, 2]]
    area = np.linalg.norm(np.cross(b - a, c - a), axis=1) * density[f].mean(1)
    pick = rng.choice(len(f), count, p=area / area.sum())
    r = np.sort(rng.random((count, 2)), 1)
    bary = np.stack([r[:, 0], r[:, 1] - r[:, 0], 1 - r[:, 1]], 1)
    tri = f[pick]

    def at(x):
        return np.einsum("ij,ij...->i...", bary, x[tri])

    root, nn, dd = at(v), at(n), at(direction)
    nn /= np.linalg.norm(nn, axis=1, keepdims=True)
    dd = dd + rng.normal(0, 0.18, dd.shape)
    dd -= nn * np.einsum("ij,ij->i", dd, nn)[:, None]
    dd /= np.maximum(np.linalg.norm(dd, axis=1, keepdims=True), 1e-6)
    side = np.cross(dd, nn)
    roll = rng.uniform(-0.5, 0.5, count)[:, None]
    side = side * np.cos(roll) + nn * np.sin(roll)
    ln = (at(length) * rng.uniform(0.75, 1.25, count))[:, None]
    wd = (at(width) * rng.uniform(0.8, 1.2, count))[:, None]
    lf = (at(lift) * rng.uniform(0.6, 1.4, count))[:, None]
    rows = []
    for s in range(segments + 1):
        t = s / segments
        mid = root - nn * 0.003 + (dd * t + nn * lf * (t - 0.45 * t * t)) * ln
        mid[:, 1] -= (droop * t * t) * ln[:, 0]
        rows.append((mid - side * wd * (0.5 - 0.1 * t), mid + side * wd * (0.5 - 0.1 * t), t))
    return root, nn, rows, tri, bary, rng
