"""Signed distance shapes, with the bone, fur direction and skin type each one carries."""
import numpy as np


def rot(ax=0.0, ay=0.0, az=0.0):
    ax, ay, az = np.radians([ax, ay, az])
    x = np.array([[1, 0, 0], [0, np.cos(ax), -np.sin(ax)], [0, np.sin(ax), np.cos(ax)]])
    y = np.array([[np.cos(ay), 0, np.sin(ay)], [0, 1, 0], [-np.sin(ay), 0, np.cos(ay)]])
    z = np.array([[np.cos(az), -np.sin(az), 0], [np.sin(az), np.cos(az), 0], [0, 0, 1]])
    return z @ y @ x


class Part:
    """bone: a name, or a function of points giving {bone: weight}. flow: fur direction."""

    def __init__(self, bone, flow=(0, -1, 0), skin="fur", k=None):
        self.bone, self.flow, self.skin, self.k = bone, np.array(flow, float), skin, k


class Ellipsoid(Part):
    def __init__(self, c, r, bone, R=None, **kw):
        super().__init__(bone, **kw)
        self.c, self.r, self.R = np.array(c, float), np.array(r, float), R

    def dist(self, p):
        q = p - self.c
        if self.R is not None:
            q = q @ self.R
        k0 = np.linalg.norm(q / self.r, axis=-1)
        k1 = np.linalg.norm(q / self.r ** 2, axis=-1)
        return np.where(k1 < 1e-9, -self.r.min(), k0 * (k0 - 1) / np.maximum(k1, 1e-9))

    def box(self):
        m = self.r.max()
        return self.c - m, self.c + m


class Capsule(Part):
    def __init__(self, a, b, ra, rb, bone, **kw):
        kw.setdefault("flow", np.array(b, float) - np.array(a, float))
        super().__init__(bone, **kw)
        self.a, self.b, self.ra, self.rb = np.array(a, float), np.array(b, float), ra, rb

    def dist(self, p):
        ab = self.b - self.a
        t = np.clip(((p - self.a) @ ab) / (ab @ ab), 0, 1)
        return np.linalg.norm(p - self.a - t[..., None] * ab, axis=-1) - (self.ra + (self.rb - self.ra) * t)

    def box(self):
        m = max(self.ra, self.rb)
        return np.minimum(self.a, self.b) - m, np.maximum(self.a, self.b) + m


def smin(a, b, k):
    h = np.clip(0.5 + 0.5 * (b - a) / k, 0, 1)
    return b + (a - b) * h - k * h * (1 - h)


def union(parts, p, k):
    d = None
    for part in parts:
        e = part.dist(p)
        d = e if d is None else smin(d, e, part.k or k)
    return d


def mirror(x):
    return np.array(x, float) * (-1, 1, 1)
