"""Put the fruit plants into a copy of Kiwide's plant pack, so they work there without Keybros mods.

    python for_kiwide.py PACK OUT

PACK is the NZBushAndFauna source folder that holds config.cpp. OUT must not exist yet: PACK is copied
there and only the copy is changed. Everything of ours gets new NZ_ names, so a server can run this
pack and Keybros Wild Kai together. The planting script is left alone: it lists its plants by name.
"""
import pathlib
import re
import shutil
import sys

FRUIT = pathlib.Path(__file__).resolve().parents[3] / "KeybrosWildKai/Fruit"
PLANTS = {f"Land_KB_{a}_{b}": f"NZ_{a.capitalize()}_{b.capitalize()}" for a, b in
          (("feijoa", "tree"), ("tamarillo", "tree"), ("lemon", "tree"), ("kiwifruit", "vine"), ("blackberry", "bush"))}

NOTE = """Fruit plants for your pack, made by KeybroAU

Plants: {plants}
They don't need any Keybros mod.

To set up a server: add the entries in nz_fruit_types.xml to the mission's types.xml,
or load the file through cfgeconomycore.xml. Without them, picked fruit can be cleaned up early.

The planting script doesn't place these yet. Put them on the map by hand, or add their
names to the lists in NZFloraSpawner.c.

Sign the pack again with your own key after you build it.
"""


def rename(text):
    for old, new in PLANTS.items():
        text = text.replace(old, new)
    text = text.replace("KeybrosWildKai\\Fruit\\data\\", "NZBushAndFauna\\Fruit\\Data\\")
    text = text.replace("ActionKBPickFruit", "ActionNZPickFruit").replace("m_KB", "m_NZ")
    text = re.sub(r"\bKB([A-Z]\w+)\(", r"NZ\1(", text)
    text = re.sub(r"\bkb(Fruit|Stock|PerPick|RegrowMinutes)\b", r"nz\1", text)
    return text.replace("KB_", "NZ_").replace("\\kb_", "\\nz_")


def block(text, name):
    """Where the inside of a top-level class starts and ends."""
    plain = re.sub(r'//[^\n]*|/\*.*?\*/|"[^"\n]*"', lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)
    m = re.search(rf"^[ \t]*class\s+{name}\s*\{{", plain, re.M)
    if not m:
        raise SystemExit(f"config.cpp has no class {name}")
    depth, i = 1, m.end()
    while depth:
        depth += {"{": 1, "}": -1}.get(plain[i], 0)
        i += 1
    return m.end(), i - 1


def main():
    pack, out = map(pathlib.Path, sys.argv[1:3])
    if out.exists():
        raise SystemExit(f"{out} is already there")
    original = (pack / "config.cpp").read_bytes()
    nl = "\r\n" if b"\r\n" in original else "\n"
    theirs = original.decode("utf-8-sig").replace("\r\n", "\n")
    if "NZ_Feijoa" in theirs:
        raise SystemExit("this pack already has the fruit")
    shutil.copytree(pack, out)

    ours = (FRUIT / "config.cpp").read_text()
    a, b = block(ours, "CfgVehicles")
    add = rename(ours[a:b])
    a, b = block(theirs, "CfgVehicles")
    for known in ("HouseNoDestruct", "Edible_Base"):        # DayZ classes the pack may already name
        if re.search(rf"^\s*class\s+{known}\s*;", theirs[a:b], re.M):
            add = re.sub(rf"\n\tclass {known};", "", add)
    # a model in a map file is looked up as Land_ and its file name
    add += "".join(f"\tclass Land_{n.lower()}: {n}\n\t{{\n\t\tscope = 1;\n\t}};\n" for n in PLANTS.values())
    add = add.replace("scope = 1;\n\t\tdisplayName", "scope = 2;\n\t\tdisplayName")
    theirs = theirs[:b].rstrip() + "\n\n\t// Fruit plants and fruit, by KeybroAU\n" + add.strip("\n") + "\n" + theirs[b:]
    theirs, n = re.subn(r'(requiredAddons\[\]\s*=\s*\{[^}]*?)\s*\}', lambda m: m[0] if "DZ_Gear_Food" in m[0] else m[1] + ', "DZ_Gear_Food"}', theirs, count=1)
    if not n:
        raise SystemExit("config.cpp has no requiredAddons")
    # admin tools find things through units[]
    units = [*PLANTS.values(), *dict.fromkeys(re.findall(r"class (NZ_\w+(?<!_Base)): NZ_(?:Fruit|Berries)_Base", add))]
    listed = ", ".join(f'"{u}"' for u in units)
    theirs, n = re.subn(r"(units\[\]\s*=\s*\{)([^}]*?)(\s*\})",
                        lambda m: m[1] + m[2] + (", " if m[2].strip() else "") + listed + m[3], theirs, count=1)
    if not n:
        raise SystemExit("config.cpp has no units[]")
    (out / "config.cpp").write_bytes(theirs.replace("\n", nl).encode())

    data = out / "Fruit" / "Data"
    data.mkdir(parents=True)
    for f in (FRUIT / "data").iterdir():
        name = re.sub(r"^kb_", "nz_", f.name)
        if f.suffix == ".p3d":      # texture paths in these models are plain text that may change length
            (data / name).write_bytes(f.read_bytes().replace(b"KeybrosWildKai\\Fruit\\data\\", b"NZBushAndFauna\\Fruit\\Data\\"))
        elif f.name == "model.cfg":
            (data / name).write_text(f.read_text().replace("class kb_", "class nz_"))
        elif f.suffix == ".rvmat":
            (data / name).write_text(rename(f.read_text()))
        elif f.suffix == ".png":
            shutil.copy(f, data / name)
    scripts = next(p for p in (out / "Scripts").iterdir() if p.name.lower() == "4_world")
    for f in (FRUIT / "scripts/4_World").rglob("*.c"):
        (scripts / f.name.replace("KB", "NZ")).write_text(rename(f.read_text()))
    (out / "Fruit" / "nz_fruit_types.xml").write_text(rename((FRUIT / "Server_Files/wild_kai_fruit_types.xml").read_text()))
    (out / "Fruit" / "README.txt").write_text(NOTE.format(plants=", ".join(PLANTS.values())))

    left = [str(p.relative_to(out)) for p in [*out.glob("Fruit/**/*"), *scripts.glob("NZ_Fruit*.c"), *scripts.glob("ActionNZ*.c")]
            if p.is_file() and p.suffix != ".png" and re.search(rb"KeybrosWildKai|\bKB_|\bkb[A-Z_]|KBPick", p.read_bytes())]
    if left or re.search(r"KeybrosWildKai|\bKB_|\bkb[A-Z_]", add):
        raise SystemExit(f"old names left in {left or 'config.cpp'}")
    print(f"{out}: " + ", ".join(PLANTS.values()))


if __name__ == "__main__":
    main()
