"""The drop bear's claw swipe: it rears up, cocks its right paw and rakes it across.

    python swipe.py            writes KeybrosAussieWildlife/anim/dropbear_swipe.anm

It is made for the fox skeleton. STAND is how the fox stands when it is nervous, which is the pose the
drop bear is in before and after, so the swipe blends in and out of it.
"""
import pathlib

import numpy as np

import animals
import anm
import assemble
from sdf import rot

OUT = pathlib.Path(__file__).resolve().parents[2] / "KeybrosAussieWildlife" / "anim" / "dropbear_swipe.anm"
FPS, FRAMES = 30, 31
LUNGE = 1.0                                             # metres it springs forward
PELVIS = np.array((0, .3403, -.1633))

STAND = """Pelvis 0 0 .7071 .7071|Spine1 .0217 -.6326 -.0322 .7735|Spine2 .0072 -.0517 .0668 .9964
Chest -.0028 -.0727 .0691 .9949|Neck1 .0001 .1658 .0055 .9861|Neck2 .0041 .3597 .0033 .9330
Head 0 -.5597 0 .8287|Jaw 0 -.0858 0 .9963|LEar .0845 .7012 .0885 .7023|REar -.0905 .7120 -.1155 .6866
pin_lookat -.1599 .1351 -.6895 .6933
LFLegCollarbone .2570 -.2949 .3382 .8559|LFLeg1 .6665 .0822 .5954 .4412|LFLeg2 -.0490 -.3465 .0268 .9364
LFLeg3 -.0134 .0187 -.0072 .9997|LFLegAnkle .0041 -.5185 -.0162 .8549
RFLegCollarbone -.2571 -.2949 -.3382 .8559|RFLeg1 .6452 -.1157 .6071 -.4492|RFLeg2 -.0196 -.3853 -.0715 .9198
RFLeg3 -.0549 .0312 .0646 .9959|RFLegAnkle -.0079 -.4850 -.0500 .8731
Tail1 .0093 .9282 .0149 .3717|Tail2 0 -.0379 0 .9993|Tail3 0 -.0522 0 .9986|Tail4 0 0 0 1
LBLeg1 .3646 .0269 .9297 .0440|LBLeg2 .0479 .6683 .1352 .7299|LBLeg3 .0236 -.5957 -.1284 .7925
LBLegAnkle .0226 -.2605 .1093 .9590
RBLeg1 .2045 .0205 .9725 -.1092|RBLeg2 -.0174 .6638 -.1030 .7405|RBLeg3 .0263 -.4432 .0667 .8936
RBLegAnkle -.0104 -.5983 -.0749 .7977"""
STAND = [line.split() for line in STAND.replace("\n", "|").split("|")]
STAND = [(name, np.array([float(v) for v in q])) for name, *q in STAND]

# Degrees at each moment. Names: up = rear up, turn = chest to the right, out/fore/bend = right front
# leg away from the body, swept forward (and across), and folded; left = left front leg tucked up.
#        frame  up  turn  out  fore  bend  left  head  jaw
MOMENTS = [(0,   0,   0,    0,    0,    0,    0,   0,   0),
           (6,  20,  14,   45,  -10,   30,   20,   4,   8),
           (11, 34,  26,   88,    5,   34,   30,  10,  26),
           (15, 30, -12,   84,  -95,    8,   26,   4,  28),
           (18, 22, -26,   62, -128,   16,   16,  -2,  18),
           (23,  8, -10,   28,  -60,   28,    5,   0,   6),
           (30,  0,   0,    0,    0,    0,    0,   0,   0)]


def curve(column):
    """Smooth between the moments without overshooting."""
    from scipy.interpolate import PchipInterpolator
    m = np.array(MOMENTS, float)
    return PchipInterpolator(m[:, 0], m[:, column])(np.arange(FRAMES))


def turns(f, c):
    up, turn, out, fore, bend, left, head, jaw = (c[i][f] for i in range(8))
    return dict(
        pelvis=rot(-up * .55), spine2=rot(-up * .45, turn * .4), chest=rot(0, turn * .6),
        neck1=rot(up * .45, -turn * .5), head=rot(up * .35 + head, -turn * .3), jaw=rot(jaw),
        rfleg1=rot(0, fore) @ rot(0, 0, out), rfleg2=rot(-bend),
        lfleg1=rot(-left), lfleg2=rot(-left * .6), lflegankle=rot(left * .5),
        lbleg1=rot(up * .55), rbleg1=rot(up * .55))


def matrix(q):
    x, y, z, w = q / np.linalg.norm(q)
    return np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
                     [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
                     [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])


def quaternion(m):
    from scipy.spatial.transform import Rotation
    return Rotation.from_matrix(m).as_quat()


def pelvis_at(t):
    """Where the pelvis has to be for the hips to stay put while it tilts."""
    hip = np.array((0, animals.FOX["lbleg1"][1], animals.FOX["lbleg1"][2])) - animals.FOX["pelvis"]
    return PELVIS + hip - t["pelvis"] @ hip


def build():
    parent = animals.FOX_PARENT
    c = [curve(i) for i in range(1, 9)]
    rest = {}
    for name, q in STAND:
        b = name.lower()
        if b in parent:
            rest[b] = (rest[parent[b]] if parent[b] else np.eye(3)) @ matrix(q)
    every = [turns(f, c) for f in range(FRAMES)]
    spring = np.clip((np.arange(FRAMES) - 6) / 9, 0, 1)
    spring = spring * spring * (3 - 2 * spring) * LUNGE
    bones = [anm.Bone("Scene_Root", 0, [(0, 0, 0)], [(0, 0, 0, 1)]),
             anm.Bone("EntityPosition", 0, [(0, 0, -s) for s in spring], [(0, 1, 0, 0)])]
    for name, q in STAND:
        b, keys, last = name.lower(), [], q
        for t in every if b in t_names(every) else []:
            up = rest[parent[b]] if parent[b] else np.eye(3)
            k = quaternion(up.T @ t.get(b, np.eye(3)) @ rest[b])
            last = k if k @ last >= 0 else -k
            keys.append(tuple(last))
        where = [tuple(pelvis_at(t)) for t in every] if b == "pelvis" else ()
        bones.append(anm.Bone(name, 0 if where else 2, where, keys or [tuple(q / np.linalg.norm(q))]))
    return bones


def t_names(every):
    return every[0].keys()


if __name__ == "__main__":
    OUT.parent.mkdir(exist_ok=True)
    anm.write(OUT, FPS, FRAMES, build())
    print(OUT, OUT.stat().st_size, "bytes")
