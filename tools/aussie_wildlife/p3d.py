"""Write DayZ source models (MLOD .p3d) from meshes.

Give this module ordinary outward-facing triangles. DayZ stores the opposite: checked against
Bohemia's character_male.p3d, its faces and normals both point into the model, so both are
flipped here. Models written without the flip have collision that bullets pass through.
"""
import struct

import numpy as np

GEOMETRY, MEMORY, LANDCONTACT = 1e13, 1e15, 2e15
FIRE, VIEW, SHADOW = 7e15, 6e15, 1e4


def _cstr(s):
    return s.encode("latin1") + b"\0"


def _tag(name, data):
    return b"\x01" + _cstr(name) + struct.pack("<I", len(data)) + data


def _weight_bytes(w):
    w = np.clip(np.asarray(w, float), 0, 1)
    b = np.where(w <= 0.002, 0, np.where(w >= 0.998, 1, 256 - np.round(w * 255)))
    return b.astype(np.uint8).tobytes()


class Lod:
    def __init__(self, resolution):
        self.resolution = resolution
        self.points, self.normals, self.faces = [], [], []
        self.sel_points, self.sel_faces, self.props, self.mass = {}, {}, {}, None

    def add(self, v, faces, n=None, uv=None, tex="", mat="", weights=None, select=()):
        """weights: {name: per-point weight}. select: names that take every point and face."""
        base, nbase, fbase = len(self.points), len(self.normals), len(self.faces)
        v = np.asarray(v, float)
        if n is None:
            n = np.tile([0.0, 1.0, 0.0], (len(v), 1))
        self.points.extend(map(tuple, v))
        self.normals.extend(map(tuple, -np.asarray(n, float)))
        if uv is None:
            uv = np.zeros((len(v), 2))
        for face in faces:
            self.faces.append(([(base + i, nbase + i, uv[i][0], uv[i][1]) for i in reversed(list(face))], tex, mat))
        for name, w in (weights or {}).items():
            store = self.sel_points.setdefault(name, {})
            for i in np.nonzero(np.asarray(w) > 0.002)[0]:
                store[base + int(i)] = float(w[i])
            chosen = self.sel_faces.setdefault(name, set())
            for j, face in enumerate(faces):
                if all(w[i] > 0.002 for i in face):
                    chosen.add(fbase + j)
        for name in select:
            self.sel_points.setdefault(name, {}).update({base + i: 1.0 for i in range(len(v))})
            self.sel_faces.setdefault(name, set()).update(range(fbase, len(self.faces)))

    def point(self, name, p):
        self.add([p], [], select=(name,))

    def pack(self):
        out = [struct.pack("<4sIIIIII", b"P3DM", 28, 256, len(self.points), len(self.normals), len(self.faces), 0)]
        for p in self.points:
            out.append(struct.pack("<fffI", *p, 0))
        for n in self.normals:
            out.append(struct.pack("<fff", *n))
        for verts, tex, mat in self.faces:
            b = struct.pack("<I", len(verts))
            for q in verts:
                b += struct.pack("<IIff", *q)
            b += b"\0" * (16 * (4 - len(verts))) + struct.pack("<I", 0) + _cstr(tex) + _cstr(mat)
            out.append(b)
        out.append(b"TAGG")
        for name in sorted(self.sel_points):
            w = np.zeros(len(self.points))
            pts = self.sel_points[name]
            w[list(pts)] = list(pts.values())
            fs = np.zeros(len(self.faces), np.uint8)
            fs[list(self.sel_faces.get(name, ()))] = 1
            out.append(_tag(name, _weight_bytes(w) + fs.tobytes()))
        for key, value in self.props.items():
            out.append(_tag("#Property#", key.encode().ljust(64, b"\0") + value.encode().ljust(64, b"\0")))
        if self.mass is not None:
            out.append(_tag("#Mass#", struct.pack("<%df" % len(self.points), *([self.mass / len(self.points)] * len(self.points)))))
        uvs = b"".join(struct.pack("<ff", q[2], q[3]) for verts, _, _ in self.faces for q in verts)
        out.append(_tag("#UVSet#", struct.pack("<I", 0) + uvs))
        out.append(_tag("#EndOfFile#", b""))
        out.append(struct.pack("<f", self.resolution))
        return b"".join(out)


def write(path, lods):
    path.write_bytes(struct.pack("<4sII", b"MLOD", 257, len(lods)) + b"".join(l.pack() for l in lods))


def hull(points):
    from scipy.spatial import ConvexHull
    pts = np.asarray(points, float)
    h = ConvexHull(pts)
    used = np.unique(h.simplices)
    remap = {int(o): i for i, o in enumerate(used)}
    v = pts[used]
    faces = []
    centre = v.mean(0)
    for s in h.simplices:
        t = [remap[int(i)] for i in s]
        a, b, c = v[t]
        if np.dot(np.cross(b - a, c - a), a - centre) < 0:
            t.reverse()
        faces.append(t)
    return v, faces
