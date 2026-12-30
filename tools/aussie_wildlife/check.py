"""Check the mod's files against each other: python check.py [folder with the vanilla scripts]"""
import pathlib
import re
import sys

REPO = pathlib.Path(__file__).resolve().parents[2]
MOD = REPO / "KeybrosAussieWildlife"
problems = []


def clean(text):
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return "\n".join(re.sub(r"//.*", "", line) for line in text.split("\n"))


def bare(text):
    return re.sub(r'"[^"\n]*"', '""', text)


def balanced(name, text):
    stack = []
    for i, c in enumerate(bare(text)):
        if c in "([{":
            stack.append(c)
        elif c in ")]}":
            if not stack or stack.pop() + c not in ("()", "[]", "{}"):
                problems.append(f"{name}: unexpected {c} at line {bare(text)[:i].count(chr(10)) + 1}")
                return
    if stack:
        problems.append(f"{name}: {len(stack)} brackets left open")


config = clean((MOD / "config.cpp").read_text())
scripts = {p: clean(p.read_text()) for p in MOD.glob("scripts/**/*.c")}
for name, text in [("config.cpp", config), ("model.cfg", (MOD / "data/model.cfg").read_text())] + [(p.name, t) for p, t in scripts.items()]:
    balanced(name, text)
    if not text.isascii():
        problems.append(f"{name}: has characters DayZ may not read")

# every file that is pointed at
paths = set(re.findall(r'"\\?(KeybrosAussieWildlife\\[^"]+)"', config))
for p in MOD.glob("data/**/*.rvmat"):
    paths |= set(re.findall(r'"(KeybrosAussieWildlife\\[^"]+)"', p.read_text()))
for p in MOD.glob("data/*.p3d"):
    blob = p.read_bytes()
    paths |= {m.decode() for m in re.findall(rb"KeybrosAussieWildlife\\[ -~]+?\.(?:paa|rvmat)", blob)}
    if re.search(rb"\0[A-Za-z]:\\[ -~]{4}", blob):
        problems.append(f"{p.name}: points at a drive")
    if f"class {p.stem}: Default" not in (MOD / "data/model.cfg").read_text():
        problems.append(f"{p.name}: not in model.cfg")
paths.discard("KeybrosAussieWildlife\\anim\\dropbear.asi")       # build.ps1 makes it from the fox's
for path in paths:
    f = REPO / path.replace("\\", "/")
    options = [f.with_suffix(".png")] if f.suffix == ".paa" else [f.with_suffix(".ogg")] if not f.suffix else [f]
    if not any(o.exists() for o in options):
        problems.append(f"missing file: {path}")

# names used in scripts and lists
classes = set(re.findall(r"class\s+(\w+)", config))
for p, text in scripts.items():
    for used in re.findall(r'"((?:Animal_)?KB_\w+)"', text):
        if used not in classes and not used.endswith(("_Roar", "_Whoop")):
            problems.append(f"{p.name}: {used} is not in config.cpp")
for used in re.findall(r'(?:item = |")((?:Animal_)?KB_\w+)"', config):
    if used not in classes:
        problems.append(f"config.cpp: {used} is used but not defined")
for used in re.findall(r'<type name="(\w+)"', (MOD / "Server_Files/aussie_wildlife_types.xml").read_text()):
    if used not in classes:
        problems.append(f"types: {used} is not in config.cpp")

# overrides must exist in the vanilla class they come from, with the same parameters
if len(sys.argv) > 1:
    vanilla = {}
    for p in pathlib.Path(sys.argv[1]).rglob("*.c"):
        text = clean(p.read_text(errors="replace"))
        for m in re.finditer(r"^\s*(?:modded\s+)?class\s+(\w+)(?:\s*<[^>]*>)?\s*(?:(?:extends|:)\s*(\w+))?[^{;]*\{", text, re.M):
            depth, i = 1, m.end()
            body = bare(text)
            while depth and i < len(body):
                depth += {"{": 1, "}": -1}.get(body[i], 0)
                i += 1
            entry = vanilla.setdefault(m[1], [m[2], ""])
            entry[1] += text[m.end():i]
    ours = {}
    for text in scripts.values():
        for m in re.finditer(r"^(modded )?class (\w+)(?: extends (\w+))?\n\{(.*?)^\}", text, re.M | re.S):
            ours[m[2]] = (m[2] if m[1] else m[3], m[4])
            if not m[1]:
                vanilla[m[2]] = [m[3], m[4]]
    call = r"(?!return\b)\b[\w<>]+\s+{}\s*\(([^)]*)\)"
    types = lambda s: [re.sub(r"=.*", "", a).split()[:-1] + ["[]"] * a.count("[]") for a in s.split(",") if a.strip()]
    for name, (parent, body) in ours.items():
        for fn, args in re.findall(r"override (?:protected )?\w+ (\w+)\(([^)]*)\)", body):
            c, found = parent, None
            while c and c in vanilla and not found:
                found = re.search(call.format(fn), vanilla[c][1])
                c = vanilla[c][0]
            if not found:
                problems.append(f"{name}.{fn}: nothing to override")
            elif types(found[1]) != types(args):
                problems.append(f"{name}.{fn}: parameters differ: ({found[1]}) / ({args})")
        chain, c = "", name
        while c and c in vanilla:
            chain += vanilla[c][1]
            c = vanilla[c][0]
        for fn in set(re.findall(r"(?<![.~\w])([A-Z]\w+)\(", body)):
            if not re.search(rf"\b{fn}\s*\(", chain.replace(body, "", 1)) and not re.search(rf"[\w>] {fn}\(", body) and fn not in ("GetGame", "Vector", "Print", "FileExist"):
                problems.append(f"{name}: {fn}() not found")
    every = "\n".join(v[1] for v in vanilla.values())
    for text in scripts.values():
        for fn in set(re.findall(r"\.([A-Z]\w+)\(", text)):
            if not re.search(rf"\b{fn}\s*\(", every):
                problems.append(f"{fn}() does not exist in the vanilla scripts")
    for p, text in scripts.items():
        for var in set(re.findall(r"^\s*(?:(?:protected|private|static|const|ref) )*[\w<>]+(?: [\w<>]+>)? (\w+)(?: = [^;]+)?;", text, re.M)):
            if var in vanilla:
                problems.append(f"{p.name}: variable {var} has the name of a class")
    print(f"checked against {len(vanilla)} script classes")

print("\n".join(problems) or f"OK: {len(paths)} files, {len(classes)} config classes, {len(scripts)} scripts")
sys.exit(bool(problems))
