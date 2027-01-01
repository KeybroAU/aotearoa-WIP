"""Check the fruit pack's files against each other: python check.py [folder with the vanilla scripts]"""
import pathlib
import re
import struct
import sys

import numpy as np

MOD = pathlib.Path(__file__).resolve().parents[3] / "KeybrosWildKai/Fruit"
REPO = MOD.parents[1]
problems = []


def clean(text):
    return re.sub(r"//[^\n]*", "", re.sub(r"/\*.*?\*/", "", text, flags=re.S))


def read_model(path):
    """Read a model back the way DayZ Tools would, and return its levels."""
    b, at, levels = path.read_bytes(), 12, []
    for _ in range(struct.unpack_from("<I", b, 8)[0]):
        magic, _, _, np_, nn, nf, _ = struct.unpack_from("<4s6I", b, at)
        assert magic == b"P3DM"
        at += 28
        pts = np.frombuffer(b, np.dtype([("p", "<f4", 3), ("f", "<u4")]), np_, at)["p"]
        at += 16 * np_
        nor = np.frombuffer(b, "<f4", nn * 3, at).reshape(-1, 3)
        at += 12 * nn
        faces, looks = [], set()
        for _ in range(nf):
            n = struct.unpack_from("<I", b, at)[0]
            faces.append([struct.unpack_from("<IIff", b, at + 4 + 16 * i) for i in range(n)])
            at += 4 + 64 + 4
            names = []
            for _ in range(2):
                end = b.index(b"\0", at)
                names.append(b[at:end].decode())
                at = end + 1
            looks |= set(names) - {""}
        assert b[at:at + 4] == b"TAGG"
        at += 4
        tags = {}
        while True:
            end = b.index(b"\0", at + 1)
            tag, size = b[at + 1:end].decode(), struct.unpack_from("<I", b, end + 1)[0]
            body = b[end + 5:end + 5 + size]
            at = end + 5 + size
            if tag == "#EndOfFile#":
                break
            if tag == "#Property#":
                tags[body[:64].rstrip(b"\0").decode()] = body[64:].rstrip(b"\0").decode()
            else:
                tags[tag] = body
        levels.append((struct.unpack_from("<f", b, at)[0], pts, nor, faces, looks, tags))
        at += 4
    assert at == len(b), "bytes left over"
    return levels


config = clean((MOD / "config.cpp").read_text())
scripts = {p: clean(p.read_text()) for p in MOD.glob("scripts/**/*.c")}
for name, text in [("config.cpp", config), ("model.cfg", clean((MOD / "data/model.cfg").read_text()))] + [(p.name, t) for p, t in scripts.items()]:
    bare = re.sub(r'"[^"\n]*"', '""', text)
    for a, b in ("{}", "()", "[]"):
        if bare.count(a) != bare.count(b):
            problems.append(f"{name}: {a}{b} don't match")
    if not text.isascii():
        problems.append(f"{name}: has characters DayZ may not read")

paths = set(re.findall(r'"\\?(KeybrosWildKai\\Fruit\\[^"]+)"', config))
for p in MOD.glob("data/*.rvmat"):
    paths |= set(re.findall(r'"(KeybrosWildKai\\[^"]+)"', p.read_text()))
sections = (MOD / "data/model.cfg").read_text()
solid = {1e13, 6e15, 7e15}
for p in sorted(MOD.glob("data/*.p3d")):
    levels = read_model(p)
    if not re.search(rf"class {p.stem}: Default", sections):
        problems.append(f"{p.name}: not in model.cfg")
    for res, pts, nor, faces, looks, tags in levels:
        paths |= {x for x in looks if not x.lower().startswith("dz\\")}
        if not (np.isfinite(pts).all() and np.isfinite(nor).all()):
            problems.append(f"{p.name} {res:g}: broken numbers")
        if res in solid or res == 1e13:
            comps = [k for k in tags if k.lower().startswith("component")]
            if not comps:
                problems.append(f"{p.name} {res:g}: no components")
            for k in comps:            # convex, closed, and facing into the model as DayZ stores it
                chosen = np.frombuffer(tags[k], np.uint8)[len(pts):]
                tris = np.array([[pts[q[0]] for q in f] for f, c in zip(faces, chosen) if c])
                n = np.cross(tris[:, 1] - tris[:, 0], tris[:, 2] - tris[:, 0])
                n /= np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-12)
                every = tris.reshape(-1, 3)
                out = (np.einsum("ij,kj->ik", n, every) - np.einsum("ij,ij->i", n, tris[:, 0])[:, None])
                if out.min() < -2e-3:
                    problems.append(f"{p.name} {res:g} {k}: not convex or inside out ({out.min():.4f})")
    shown = [sum(len(f) - 2 for f in l[3]) for l in levels if l[0] < 100]
    if p.stem.split("_")[-1] in ("tree", "vine", "bush"):
        if f"class Land_{p.stem.replace('kb_', 'KB_')}:" not in config:
            problems.append(f"{p.name}: no matching Land_ class")
        if shown[-1] > 40:
            problems.append(f"{p.name}: the far level has {shown[-1]} triangles")
    if shown != sorted(shown, reverse=True):
        problems.append(f"{p.name}: levels of detail don't get lighter: {shown}")
for path in paths:
    f = REPO / path.replace("\\", "/")
    if not (f.with_suffix(".png") if f.suffix == ".paa" else f).exists():
        problems.append(f"missing file: {path}")
used = {p.replace("\\", "/").split("/")[-1].rsplit(".", 1)[0] for p in paths}
for p in MOD.glob("data/*.png"):
    if p.stem not in used:
        problems.append(f"{p.name}: nothing uses it")

classes = set(re.findall(r"class\s+(\w+)", config))
for c in re.findall(r'kbFruit = "(\w+)"', config):
    if c not in classes:
        problems.append(f"kbFruit {c} is not a class")
for c in re.findall(r'type name="(\w+)"', (MOD / "Server_Files/wild_kai_fruit_types.xml").read_text()):
    if c not in classes:
        problems.append(f"types: {c} is not in config.cpp")

if len(sys.argv) > 1:
    vanilla = "\n".join(clean(p.read_text(errors="replace")) for p in pathlib.Path(sys.argv[1]).rglob("*.c"))
    ours = "\n".join(scripts.values())
    for fn in set(re.findall(r"\b([A-Z]\w+)\s*\(", ours)):
        if not re.search(rf"\b{fn}\s*\(", vanilla) and f" {fn}(" not in re.sub(r"[.=] *", "", ours):
            problems.append(f"{fn}() is not in the vanilla scripts")
    for fn, args in re.findall(r"override \w+ (\w+)\(([^)]*)\)", ours):
        kinds = lambda s: [a.split()[0] for a in re.sub(r"=[^,]*", "", s).split(",") if a.strip()]
        if not any(kinds(a) == kinds(args) for a in re.findall(rf"\w+\s+{fn}\s*\(([^)]*)\)", vanilla)):
            problems.append(f"{fn}({args}) overrides nothing")
    for c in set(re.findall(r"(?:new|AddAction\(|:|Insert\()\s*([A-Z]\w+)", ours)) | set(re.findall(r"\b([A-Z]\w+)\.[A-Z]", ours)):
        if not re.search(rf"\b(class|enum|typedef \w+)\s+{c}\b", vanilla + ours):
            problems.append(f"{c} is not a script class")
    print("checked against the vanilla scripts")

print("\n".join(problems) or f"OK: {len(paths)} files, {len(classes)} config classes, {len(scripts)} scripts")
sys.exit(bool(problems))
