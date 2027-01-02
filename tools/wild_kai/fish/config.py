"""Write config.cpp, model.cfg and the loot entries from the species table."""
import paint
from species import SPECIES

P = "KeybrosWildKai\\Fish\\data\\"
STAGE_ORDER = ("Raw", "Rotten", "Baked", "Boiled", "Dried", "Burned")
TEX = {s: i for i, s in enumerate(paint.STAGES)}
# {fullness, energy, water, nutritional index, toxicity, agents, digestibility, agents each digest}, then {lowest temperature, seconds, highest temperature}
# Agents: 4 is salmonella, 16 is food poisoning.
FOOD = dict(
    white=dict(Raw=(2, 90, 60, 1, 0, 4), Rotten=(2, 45, 30, 1, 0, 20), Baked=(2, 190, 70, 1, 0), Boiled=(2, 160, 110, 1, 0), Dried=(3, 190, 10, 1, 0), Burned=(2, 45, 0, 1, 0, 16)),
    pink=dict(Raw=(2, 110, 55, 1, 0, 4), Rotten=(2, 55, 30, 1, 0, 20), Baked=(2, 230, 65, 1, 0), Boiled=(2, 195, 105, 1, 0), Dried=(3, 240, 10, 1, 0), Burned=(2, 55, 0, 1, 0, 16)))
FOOD["dark"] = FOOD["pink"]
COOK = dict(Raw=(0, 0), Rotten=(0, 0), Baked=(70, 35), Boiled=(70, 45), Dried=(70, 120, 80), Burned=(100, 30))


def cls(name):
    return "KB_" + SPECIES[name]["title"].replace(" ", "")


def nums(v):
    return "{" + ", ".join(f"{x:g}" for x in v) + "}"


def damage(hp):
    levels = ",\n\t\t\t\t\t\t".join("{%s, {}}" % x for x in ("1.0", "0.7", "0.5", "0.3", "0.0"))
    return ("\t\tclass DamageSystem\n\t\t{\n\t\t\tclass GlobalHealth\n\t\t\t{\n\t\t\t\tclass Health\n\t\t\t\t{\n"
            f"\t\t\t\t\thitpoints = {hp};\n\t\t\t\t\thealthLevels[] =\n\t\t\t\t\t{{\n\t\t\t\t\t\t{levels}\n\t\t\t\t\t}};\n"
            "\t\t\t\t};\n\t\t\t};\n\t\t};\n")


def food(look, feed):
    out = "\t\tclass Food\n\t\t{\n\t\t\tclass FoodStages\n\t\t\t{\n"
    for stage in STAGE_ORDER:
        out += (f"\t\t\t\tclass {stage}\n\t\t\t\t{{\n\t\t\t\t\tvisual_properties[] = {nums(look[stage])};\n"
                f"\t\t\t\t\tnutrition_properties[] = {nums(feed[stage])};\n\t\t\t\t\tcooking_properties[] = {nums(COOK[stage])};\n\t\t\t\t}};\n")
    return out + "\t\t\t};\n\t\t\tclass FoodStageTransitions: MeatStageTransitions {};\n\t\t};\n"


def listing(key, items):
    return f"\t\t{key}[] =\n\t\t{{\n" + ",\n".join(f'\t\t\t"{i}"' for i in items) + "\n\t\t};\n"


def fish(name, f):
    grams = int(f["kg"] * 1000)
    look = {s: (0, 0, int(s == "Rotten")) for s in STAGE_ORDER}
    return (f"\tclass {cls(name)}: Mackerel\n\t{{\n\t\tscope = 2;\n\t\tdisplayName = \"{f['title']}\";\n\t\tdescriptionShort = \"{f['text']}\";\n"
            f"\t\tmodel = \"{P}{name}.p3d\";\n\t\titemSize[] = {{{f['size'][0]}, {f['size'][1]}}};\n"
            # the weight follows how much meat is on the fish, so a small catch is light
            f"\t\tweight = 0;\n\t\tweightPerQuantityUnit = 1;\n\t\tvarQuantityInit = {grams};\n\t\tvarQuantityMin = 0;\n\t\tvarQuantityMax = {grams};\n"
            + listing("hiddenSelections", ["camo"]) + listing("hiddenSelectionsTextures", [f"{P}{name}_co.paa"])
            + listing("hiddenSelectionsMaterials", [f"{P}{name}.rvmat", f"{P}{name}_rotten.rvmat"])
            + damage(60) + food(look, FOOD["white"]) + "\t};\n")


def fillet(name, f):
    grams = max(150, round(f["kg"] * 1000 * .34 / f["fillets"] / 10) * 10)
    grams = min(grams, 500)
    look = {s: (0, TEX[s.lower()], TEX[s.lower()]) for s in STAGE_ORDER}
    return (f"\tclass {cls(name)}Fillet: MackerelFilletMeat\n\t{{\n\t\tscope = 2;\n\t\tdisplayName = \"{f['title']} Fillet\";\n\t\tdescriptionShort = \"{f['fillet_text']}\";\n"
            f"\t\tmodel = \"{P}fillet.p3d\";\n\t\tweight = 0;\n\t\tweightPerQuantityUnit = 1;\n\t\tvarQuantityInit = {grams};\n\t\tvarQuantityMin = 0;\n\t\tvarQuantityMax = {grams};\n"
            + listing("hiddenSelections", ["camo"]) + listing("hiddenSelectionsTextures", [f"{P}fillet_{f['flesh']}_{s}_co.paa" for s in paint.STAGES])
            + listing("hiddenSelectionsMaterials", [f"{P}fillet_{s}.rvmat" for s in paint.STAGES])
            + food(look, FOOD[f["flesh"]]) + "\t};\n")


def write(root):
    names = [cls(n) + end for end in ("", "Fillet") for n in SPECIES]
    text = ("// Made by tools/wild_kai/fish/build.py from species.py. Change it there, not here.\nclass CfgPatches\n{\n\tclass KeybrosWildKai_Fish\n\t{\n"
            + listing("units", names) + "\t\tweapons[] = {};\n\t\trequiredVersion = 0.1;\n" + listing("requiredAddons", ["DZ_Data", "DZ_Scripts", "DZ_Gear_Food", "KeybrosCore"]) + "\t};\n};\n\n"
            "class CfgMods\n{\n\tclass KeybrosWildKai_Fish\n\t{\n\t\tdir = \"KeybrosWildKai\";\n\t\tname = \"Keybros Wild Kai: Fish\";\n\t\tcredits = \"KeybroAU\";\n\t\tauthor = \"KeybroAU\";\n"
            "\t\tversion = \"0.1\";\n\t\ttype = \"mod\";\n\t\tdependencies[] = {\"World\", \"Mission\"};\n\t\tclass defs\n\t\t{\n"
            "\t\t\tclass worldScriptModule\n\t\t\t{\n\t\t\t\tvalue = \"\";\n\t\t\t\tfiles[] = {\"KeybrosWildKai/Fish/scripts/4_World\"};\n\t\t\t};\n"
            "\t\t\tclass missionScriptModule\n\t\t\t{\n\t\t\t\tvalue = \"\";\n\t\t\t\tfiles[] = {\"KeybrosWildKai/Fish/scripts/5_Mission\"};\n\t\t\t};\n\t\t};\n\t};\n};\n\n"
            "class CfgVehicles\n{\n\tclass Mackerel;\n\tclass MackerelFilletMeat;\n\tclass MeatStageTransitions;\n")
    text = text.replace("class CfgVehicles\n{\n\tclass Mackerel;\n\tclass MackerelFilletMeat;\n\tclass MeatStageTransitions;\n", "class MeatStageTransitions;\n\nclass CfgVehicles\n{\n\tclass Mackerel;\n\tclass MackerelFilletMeat;\n")
    text += "".join(fish(n, f) for n, f in SPECIES.items()) + "".join(fillet(n, f) for n, f in SPECIES.items()) + "};\n"
    (root / "config.cpp").write_text(text, newline="\n")

    models = "".join(f'\tclass {n}: Default\n\t{{\n\t\tsections[] = {{"camo"}};\n\t\tskeletonName = "";\n\t}};\n' for n in [*SPECIES, "fillet"])
    (root / "data" / "model.cfg").write_text('class CfgModels\n{\n\tclass Default\n\t{\n\t\tsectionsInherit = "";\n\t\tsections[] = {};\n\t\tskeletonName = "";\n\t};\n' + models + "};\n", newline="\n")

    # same numbers as the game's own mackerel: nothing lies around as loot, and a catch stays for four hours
    entry = ('\t<type name="{}">\n\t\t<nominal>0</nominal>\n\t\t<lifetime>14400</lifetime>\n\t\t<restock>0</restock>\n\t\t<min>0</min>\n\t\t<quantmin>-1</quantmin>\n\t\t<quantmax>-1</quantmax>\n\t\t<cost>100</cost>\n'
             '\t\t<flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="1" deloot="0"/>\n\t\t<category name="food"/>\n\t</type>\n')
    (root / "Server_Files").mkdir(exist_ok=True)
    (root / "Server_Files" / "wild_kai_fish_types.xml").write_text('<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\n<types>\n' + "".join(entry.format(n) for n in names) + "</types>\n", newline="\n")
