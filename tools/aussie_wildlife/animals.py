"""Shapes, bones and colours of the koala, drop bear and yowie.

Animals face +z with their left side at -x and use the fox skeleton. The yowie faces -z with its
left side at +x and uses the character skeleton that the infected use. Joint positions come from
Kiwi DE's possum (fox) and Bohemia's animation_rig_character.fbx.
"""
import numpy as np

from sdf import Capsule, Ellipsoid, mirror, rot

FOX = dict(
    pelvis=(0, .40, -.15), spine1=(0, .42, -.10), spine2=(0, .37, -.03), chest=(0, .36, .06),
    neck1=(0, .37, .18), neck2=(0, .35, .24), head=(0, .35, .285), jaw=(0, .33, .33),
    lear=(-.075, .42, .31), rear=(.075, .42, .31),
    lflegcollarbone=(-.10, .355, .175), lfleg1=(-.115, .285, .17), lfleg2=(-.075, .15, .11),
    lfleg3=(-.062, .07, .14), lflegankle=(-.055, .025, .15),
    lbleg1=(-.115, .36, -.19), lbleg2=(-.097, .19, -.16), lbleg3=(-.082, .10, -.195), lblegankle=(-.07, .045, -.165))
FOX.update({n.replace("lf", "rf", 1).replace("lb", "rb", 1): tuple(mirror(p)) for n, p in FOX.items() if n[:2] in ("lf", "lb")})
FOX_PARENT = dict(
    pelvis="", spine1="pelvis", spine2="spine1", chest="spine2", neck1="chest", neck2="neck1", head="neck2", jaw="head",
    lear="head", rear="head", lflegcollarbone="chest", lfleg1="lflegcollarbone", lfleg2="lfleg1", lfleg3="lfleg2",
    lflegankle="lfleg3", rflegcollarbone="chest", rfleg1="rflegcollarbone", rfleg2="rfleg1", rfleg3="rfleg2",
    rflegankle="rfleg3", lbleg1="pelvis", lbleg2="lbleg1", lbleg3="lbleg2", lblegankle="lbleg3", rbleg1="pelvis",
    rbleg2="rbleg1", rbleg3="rbleg2", rblegankle="rbleg3")

MAN = dict(
    Pelvis=(0, 1.0, 0), Spine=(0, 1.04, 0), Spine1=(0, 1.07, 0), Spine2=(0, 1.147, .008), Spine3=(0, 1.245, .03),
    Neck=(0, 1.5, .015), Neck1=(0, 1.575, 0), Head=(0, 1.63, 0),
    LeftShoulder=(.01, 1.40, -.02), LeftArm=(.16, 1.44, .01), LeftArmRoll=(.309, 1.315, .057),
    LeftForeArm=(.376, 1.259, .078), LeftForeArmRoll=(.532, 1.127, .074), LeftHand=(.586, 1.082, .073),
    LeftHandThumb1=(.586, 1.059, .043), LeftHandThumb2=(.606, 1.021, .014),
    LeftHandIndex1=(.652, 1.028, .034), LeftHandIndex2=(.679, .992, .026),
    LeftHandMiddle1=(.655, 1.029, .058), LeftHandMiddle2=(.686, .989, .054),
    LeftHandRing=(.612, 1.06, .063), LeftHandRing1=(.652, 1.03, .081), LeftHandRing2=(.68, .992, .081),
    LeftHandPinky1=(.643, 1.031, .101), LeftHandPinky2=(.664, 1.001, .106),
    LeftUpLeg=(.103, .93, 0), LeftUpLegRoll=(.119, .716, .004), LeftLeg=(.134, .511, .009),
    LeftLegRoll=(.15, .296, .051), LeftFoot=(.163, .115, .086), LeftToeBase=(.164, .029, -.049))
MAN.update({n.replace("Left", "Right"): tuple(mirror(p)) for n, p in list(MAN.items()) if n.startswith("Left")})


def ramp(axis, stops):
    """Bone weights that change smoothly along one axis: stops are (position, bone), ascending."""
    pos = np.array([s[0] for s in stops])

    def weights(v):
        x = v[:, axis]
        out = {}
        for i, (_, bone) in enumerate(stops):
            w = np.interp(x, pos, np.eye(len(stops))[i])
            out[bone] = out.get(bone, 0) + w * w * (3 - 2 * w)
        total = sum(out.values())
        return {b: w / total for b, w in out.items()}

    return weights


def both(make):
    """Call make(point-mapper, side prefix) for the left and right side."""
    return make(lambda p: np.array(p, float), "l") + make(mirror, "r")


def koala(bear=False):
    """bear=True builds the drop bear: heavier, taller, with long claws and fangs."""
    s = 1.0
    grow = 1.34 if bear else 1.0      # body mass around the same skeleton
    up = .055 if bear else 0.0        # how much higher the back and head sit
    torso = ramp(2, [(-.16, "pelvis"), (-.07, "spine1"), (.02, "spine2"), (.11, "chest")])
    neck = ramp(2, [(.10, "chest"), (.20, "neck1"), (.27, "neck2"), (.33, "head")])
    back = (0, -.35, -1)
    P = [
        Ellipsoid((0, .285 + up, -.07), np.array((.150, .150, .235)) * grow, torso, flow=back),
        Ellipsoid((0, .325 + up, -.045), np.array((.120, .125, .170)) * grow, torso, flow=back),
        Ellipsoid((0, .315 + up, -.185), np.array((.148, .148, .125)) * grow, torso, flow=(0, -.7, -.7)),
        Ellipsoid((0, .285 + up, .10), np.array((.138, .140, .125)) * grow, torso, flow=back),
        Ellipsoid((0, .345 + up * 1.4, .21), np.array((.118, .112, .11)) * grow, neck, flow=(0, -.5, -.8)),
    ]
    hc = np.array((0, .425, .335)) + ((0, .10, .085) if bear else (0, 0, 0))
    hs = 1.36 if bear else 1.0

    def H(x, y, z):
        return hc + np.array((x, y, z)) * hs

    hr = np.array((.108, .098, .100)) * hs
    P += [
        Ellipsoid(H(0, 0, 0), hr, "head", flow=(0, .15, -1), k=.035),
        Ellipsoid(H(0, -.038, .035), np.array((.092, .060, .066)) * hs, "head", flow=(0, -.3, -.9), k=.02),
        Ellipsoid(H(0, -.032, .086), np.array((.046, .040, .038)) * hs, "head", flow=(0, -.4, -.7), k=.022),
        Ellipsoid(H(0, -.066, .072), np.array((.034, .018, .034)) * hs, "jaw", flow=(0, -.6, -.6), k=.012),
        Ellipsoid(H(0, .000, .121), np.array((.0225, .038, .0175)) * hs, "head", R=rot(-14), skin="nose", k=.006),
        Ellipsoid(H(0, -.028, .125), np.array((.0275, .016, .0155)) * hs, "head", skin="nose", k=.008),
    ]
    carve = []
    for sx in (-1, 1):
        ear = "lear" if sx < 0 else "rear"
        R = rot(0, sx * 28, -sx * 28)
        P.append(Ellipsoid(H(sx * .118, .056, -.010), np.array((.066, .062, .021)) * hs, ear, R=R, flow=(sx * .8, .5, 0), k=.018))
        carve.append((Ellipsoid(H(sx * .128, .056, .019), np.array((.045, .042, .018)) * hs, ear, R=R), .010))
        P.append(Ellipsoid(H(sx * .043, .017, .0935), np.array((.0108, .0108, .0095)) * hs, "head", skin="eye", k=.002))
        if bear:   # heavy brow over the eye
            P.append(Ellipsoid(H(sx * .042, .033, .080), np.array((.028, .010, .018)) * hs, "head", R=rot(0, 0, sx * 20), k=.012, flow=(sx, .2, -.5)))

    lk = .014
    g = 1.28 if bear else 1.0
    sh, ey, wy = (.31 + up, .165, .078) if bear else (.30, .15, .07)

    def front(m, d):
        a, b, c = m((-.108 * (1.25 if bear else 1), sh, .165)), m((-.088 * (1.35 if bear else 1), ey, .115)), m((-.070 * (1.45 if bear else 1), wy, .150))
        toe = c + np.array((0, -.047 if bear else -.041, .035))
        out = [
            Ellipsoid(a, np.array((.055, .078, .066)) * g, d + "flegcollarbone", flow=(0, -1, -.2)),
            Capsule(a, b, .056 * g, .044 * g, d + "fleg1", k=.03),
            Capsule(b, c, .044 * g, .034 * g, d + "fleg2", k=.02),
            Capsule(c, toe, .034 * g, .026 * g, d + "fleg3", k=.02),
            Ellipsoid(toe + (0, .002, .012), np.array((.033, .021, .036)) * g, d + "flegankle", k=.015, flow=(0, 0, 1)),
        ]
        out += digits(toe, m, d + "flegankle", g, bear, front=True)
        return out

    def hind(m, d):
        a, b, c = m((-.108 * (1.25 if bear else 1), .285 + up, -.175)), m((-.108 * (1.3 if bear else 1), .165, -.125)), m((-.082 * (1.45 if bear else 1), .088, -.185))
        e = m((-.074 * (1.55 if bear else 1), .034, -.155))
        out = [
            Ellipsoid(a, np.array((.062, .098, .086)) * g, d + "bleg1", R=rot(-25), flow=(0, -1, -.1)),
            Capsule(a, b, .064 * g, .054 * g, d + "bleg1", k=.03),
            Capsule(b, c, .054 * g, .038 * g, d + "bleg2", k=.02),
            Capsule(c, e, .036 * g, .030 * g, d + "bleg3", k=.02),
            Ellipsoid(e + (0, -.008, .030), np.array((.033, .022, .050)) * g, d + "blegankle", k=.015, flow=(0, 0, 1)),
        ]
        out += digits(e + np.array((0, -.006, .035)), m, d + "blegankle", g, bear, front=False)
        return out

    P += both(front) + both(hind)
    fangs = []
    if bear:
        for sx in (-1, 1):
            t = H(sx * .021, -.058, .101)
            fangs.append(Capsule(t, t + np.array((sx * .002, -.046, .004)), .0068, .0012, "head", skin="claw", k=.002))
            t = H(sx * .013, -.062, .100)
            fangs.append(Capsule(t, t + np.array((0, -.022, .002)), .0040, .0012, "head", skin="claw", k=.002))
    return dict(parts=P + fangs, carve=carve, k=.045, lk=lk, voxel=.0042 if not bear else .0052, head=hc, hs=hs, bear=bear)


def digits(toe, m, bone, g, bear, front):
    out = []
    side = 1 if m((1, 0, 0))[0] > 0 else -1
    n = 5
    for i in range(n):
        u = (i - (n - 1) / 2) / ((n - 1) / 2)
        base = toe + np.array((side * u * .023 * g, -.004, .026 * g))
        tip = base + np.array((side * u * .012 * g, -.007, .026 * g * (1 - .18 * u * u)))
        base[1], tip[1] = max(base[1], .013 * g), max(tip[1], .011 * g)
        out.append(Capsule(base, tip, .0112 * g, .0090 * g, bone, k=.006, skin="pad"))
        reach = (.052 if front else .040) if bear else .020
        c = tip + np.array((side * u * .004, .006 * g, .003))
        mid = c + np.array((side * u * .003, .002 * g, reach * .55))
        end = c + np.array((side * u * .004, -.010 * g, reach))
        r = .0056 if bear else .0040
        out.append(Capsule(c, mid, r, r * .75, bone, k=.0025, skin="claw"))
        out.append(Capsule(mid, end, r * .75, .0012, bone, k=.0025, skin="claw"))
    return out


def yowie():
    spine = ramp(1, [(.98, "Pelvis"), (1.05, "Spine"), (1.13, "Spine1"), (1.24, "Spine2"), (1.36, "Spine3")])
    nape = ramp(1, [(1.55, "Spine3"), (1.64, "Neck"), (1.72, "Neck1"), (1.78, "Head")])
    down = (0, -1, .15)
    P = [
        Ellipsoid((0, .985, .02), (.225, .140, .180), spine, flow=down),
        Ellipsoid((0, 1.14, -.015), (.245, .20, .205), spine, flow=down),
        Ellipsoid((0, 1.38, .015), (.300, .240, .220), spine, flow=down),
        Ellipsoid((0, 1.57, .070), (.260, .165, .170), spine, flow=down),
        Ellipsoid((0, 1.675, .0), (.150, .135, .140), nape, flow=down),
    ]
    hc = np.array((0, 1.850, -.105))

    def H(x, y, z):
        return hc + np.array((x, y, z))

    P += [
        Ellipsoid(H(0, 0, 0), (.118, .135, .128), "Head", flow=(0, -.6, 1), k=.04),
        Ellipsoid(H(0, .105, .030), (.062, .085, .098), "Head", R=rot(-18), flow=(0, -.4, 1), k=.04),
        Ellipsoid(H(0, .038, -.108), (.086, .017, .034), "Head", k=.014, skin="face"),
        Ellipsoid(H(0, -.055, -.104), (.066, .050, .056), "Head", k=.022, skin="face"),
        Ellipsoid(H(0, -.094, -.126), (.048, .015, .034), "Head", k=.010, skin="face"),
        Ellipsoid(H(0, -.064, -.132), (.050, .017, .032), "Head", k=.010, skin="face"),
        Ellipsoid(H(0, -.118, -.082), (.062, .036, .052), "Head", k=.025, flow=(0, -1, -.2)),
        Ellipsoid(H(0, -.030, -.158), (.019, .015, .018), "Head", k=.008, skin="face"),
        Capsule(H(0, .028, -.130), H(0, -.022, -.154), .011, .015, "Head", k=.010, skin="face"),
    ]
    carve = [(Ellipsoid(H(0, -.0785, -.160), (.050, .0030, .022), "Head"), .004)]
    for sx in (-1, 1):
        P += [
            Ellipsoid(H(sx * .038, .006, -.116), (.0125, .0115, .012), "Head", skin="eye", k=.002),
            Ellipsoid(H(sx * .021, -.032, -.150), (.013, .011, .015), "Head", k=.006, skin="face"),
            Ellipsoid(H(sx * .066, -.030, -.085), (.032, .026, .034), "Head", k=.016, skin="face"),
            Ellipsoid(H(sx * .118, -.004, .004), (.012, .034, .024), "Head", k=.01, skin="face"),
        ]
        carve += [
            (Ellipsoid(H(sx * .040, .007, -.140), (.023, .013, .019), "Head"), .008),
            (Ellipsoid(H(sx * .016, -.041, -.166), (.0070, .006, .010), "Head"), .003),
        ]

    def side(m, d):
        L = "Left" if d == "l" else "Right"
        # "l" gets +x here, because the yowie faces -z
        q = (lambda p: np.array(p, float)) if d == "l" else mirror
        J = {k[4:]: q(v) for k, v in MAN.items() if k.startswith("Left")}
        elbow, wrist = J["ForeArm"], J["Hand"]
        sh = q((.290, 1.505, .025))
        down1 = (0, -1, .1)
        out = [
            Ellipsoid(q((.165, 1.545, .04)), (.135, .115, .125), L + "Shoulder", flow=down1),
            Ellipsoid(sh, (.132, .135, .130), L + "Arm", flow=down1),
            Capsule(sh, elbow, .112, .082, ramp_between(sh, elbow, L + "Arm", L + "ArmRoll")),
            Capsule(elbow, wrist, .092, .060, ramp_between(elbow, wrist, L + "ForeArm", L + "ForeArmRoll"), k=.04),
        ]
        palm = q((.632, 1.036, .066))
        out.append(Ellipsoid(palm, (.040, .058, .058), L + "Hand", R=rot(0, 0, 45 if q((1, 0, 0))[0] > 0 else -45), k=.03, skin="hand"))
        for finger, spread, ln in (("Index", -.040, 1.0), ("Middle", -.008, 1.12), ("Ring", .024, 1.05), ("Pinky", .054, .85)):
            a = J["Hand" + finger + "1"] + q((0, 0, spread * .35))
            dirn = q((.56, -.83, spread * 1.2))
            dirn /= np.linalg.norm(dirn)
            b = a + dirn * .055 * ln
            c = b + (dirn + q((-.35, -.25, 0))) * .050 * ln
            out.append(Capsule(a, b, .0190, .0170, L + "Hand" + finger + "1", k=.010, skin="hand"))
            out.append(Capsule(b, c, .0170, .0130, L + "Hand" + finger + "2", k=.010, skin="hand"))
            out.append(Capsule(c, c + (dirn + q((-.6, -.4, 0))) * .014, .0085, .0045, L + "Hand" + finger + "2", k=.003, skin="claw"))
        a = q((.600, 1.040, .020))
        b = q((.628, .985, -.022))
        out.append(Capsule(a, b, .024, .019, L + "HandThumb1", k=.014, skin="hand"))
        out.append(Capsule(b, q((.650, .940, -.040)), .018, .013, L + "HandThumb2", k=.01, skin="hand"))
        hip, knee, ankle = q((.122, .915, .005)), q((.142, .515, .0)), q((.163, .115, .062))
        out += [
            Capsule(hip, knee, .140, .096, ramp_between(hip, knee, L + "UpLeg", L + "UpLegRoll")),
            Ellipsoid(knee + (0, -.115, .030), (.070, .120, .072), L + "Leg", k=.05),
            Capsule(knee, ankle, .090, .058, ramp_between(knee, ankle, L + "Leg", L + "LegRoll"), k=.04),
            Ellipsoid(q((.165, .052, .075)), (.050, .048, .058), L + "Foot", k=.03, skin="hand", flow=(0, -1, -.3)),
            Ellipsoid(q((.170, .046, -.035)), (.060, .036, .115), L + "Foot", k=.03, skin="hand", flow=(0, -.3, -1)),
        ]
        for i in range(5):
            u = i / 4
            a = q((.128 + u * .092, .026, -.118 + u * u * .040))
            r = .023 - .010 * u ** .7
            b = a + q((.004 * (u - .3), -.004, -.044 + .016 * u))
            out.append(Capsule(a, b, r, r * .85, L + "ToeBase", k=.010, skin="hand"))
            out.append(Capsule(b + (0, r * .5, -r * .3), b + (0, r * .25, -r * 1.0), r * .5, r * .35, L + "ToeBase", k=.003, skin="claw"))
        return out

    P += side(None, "l") + side(None, "r")
    return dict(parts=P, carve=carve, k=.07, voxel=.0088, head=hc)


def ramp_between(a, b, first, second):
    a, ab = np.array(a, float), np.array(b, float) - np.array(a, float)

    def weights(v):
        t = np.clip(((v - a) @ ab) / (ab @ ab) * 1.4 - .2, 0, 1)
        t = t * t * (3 - 2 * t)
        return {first: 1 - t, second: t}

    return weights
