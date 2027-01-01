"""Check the fish files against each other: python check.py"""
import pathlib
import re
import struct
import sys

REPO = pathlib.Path(__file__).resolve().parents[3]
MOD = REPO / "KeybrosWildKai" / "Fish"
problems = []
config = (MOD / "config.cpp").read_text()
scripts = "\n".join(re.sub(r"//.*", "", p.read_text()) for p in MOD.glob("scripts/**/*.c"))
model_cfg = (MOD / "data/model.cfg").read_text()

for name, text in (("config.cpp", config), ("model.cfg", model_cfg), ("scripts", scripts)):
    plain = re.sub(r'"[^"\n]*"', "", text)
    if any(plain.count(a) != plain.count(b) for a, b in ("{}", "()", "[]")) or not text.isascii():
        problems.append(f"{name}: brackets don't match, or odd characters")

paths = set(re.findall(r'"(KeybrosWildKai\\Fish\\[^"]+)"', config))
for p in MOD.glob("data/*.rvmat"):
    paths |= set(re.findall(r'"(KeybrosWildKai\\[^"]+)"', p.read_text()))
for p in MOD.glob("data/*.p3d"):
    blob = p.read_bytes()
    paths |= {m.decode() for m in re.findall(rb"KeybrosWildKai\\[ -~]+?\.(?:paa|rvmat)", blob)}
    if f"class {p.stem}: Default" not in model_cfg:
        problems.append(f"{p.name}: not in model.cfg")
    if struct.unpack_from("<4sII", blob)[:2] != (b"MLOD", 257):
        problems.append(f"{p.name}: not a source model")
for path in paths:
    f = REPO / path.replace("\\", "/")
    if not (f.with_suffix(".png") if f.suffix == ".paa" else f).exists():
        problems.append(f"missing file: {path}")
used = {path.split("\\")[-1].rsplit(".", 1)[0] for path in paths}
problems += [f"not used: {p.name}" for p in MOD.glob("data/*.png") if p.stem not in used]

classes = set(re.findall(r"\tclass (KB_\w+):", config))
scripted = set(re.findall(r"class (KB_\w+) extends KB_Fish", scripts))
units = set(re.findall(r'\t\t\t"(KB_\w+)"', config.split("requiredVersion")[0]))
types = set(re.findall(r'<type name="(\w+)"', (MOD / "Server_Files/wild_kai_fish_types.xml").read_text()))
for what, names in (("scripts", scripted), ("units[]", units), ("types", types)):
    problems += [f"{what} and config.cpp differ: {n}" for n in names ^ classes]
whole = {n for n in classes if not n.endswith("Fillet")}
for what, pattern in (("caught", r'KB_YieldFish\w*\(\d+, "(\w+)"'), ("gutted", r'SetFish\("(\w+)"')):
    problems += [f"never {what}, or unknown: {n}" for n in set(re.findall(pattern, scripts)) ^ whole]

print("\n".join(problems) or f"OK: {len(paths)} files, {len(classes)} items")
sys.exit(bool(problems))
