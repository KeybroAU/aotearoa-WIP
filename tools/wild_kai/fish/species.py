"""The fish. Shapes are fractions of the total length, nose at 0 and tail tip at 1, heights up from the nose line.

top, bottom, width: (along, value) points of the back line, belly line and half thickness.
body_end: where the body stops and the tail fin takes over.
fins: median fins are (start, end, [(along the base, height)], lean back in degrees, rays, spiny).
side fins are (along, height, base size, length, direction in degrees below straight back, spread, opening angle, rays).
"""


def fish(**k):
    k.setdefault("adipose", None)
    k.setdefault("second", None)
    k.setdefault("pelvic", None)
    k.setdefault("fillets", 2)
    return k


SPECIES = dict(
    snapper=fish(
        title="Snapper", length=.46, kg=1.9, size=(4, 2), flesh="white",
        text="A pink-gold snapper with blue freckles. Everyone's uncle has caught a bigger one.",
        fillet_text="Firm white snapper fillet. Made for batter and a beer.",
        top=[(0, .0), (.03, .056), (.09, .138), (.16, .190), (.25, .215), (.36, .21), (.50, .165), (.64, .095), (.74, .048), (.80, .042)],
        bottom=[(0, -.015), (.04, -.055), (.12, -.105), (.22, -.145), (.34, -.158), (.48, -.140), (.62, -.085), (.73, -.038), (.80, -.036)],
        width=[(0, .012), (.05, .04), (.14, .070), (.27, .082), (.42, .072), (.60, .044), (.74, .018), (.80, .012)],
        body_end=.80, tail=(.20, .115, .30), dorsal=(.25, .69, [(0, .035), (.12, .085), (.3, .092), (.6, .065), (.85, .058), (1, .02)], 38, 22, True),
        anal=(.55, .70, [(0, .03), (.2, .065), (.7, .048), (1, .018)], 42, 11, False),
        pectoral=(.265, -.055, .035, .255, 8, 11, 14, 14), pelvic=(.285, -.148, .02, .135, 24, 12, 8, 6),
        eye=(.135, .065, .026), mouth=(-.005, .085, -.040), gill=(.255, .03), scale=.0105, second=None),
    bluecod=fish(
        title="Blue Cod", length=.42, kg=1.1, size=(3, 1), flesh="white",
        text="A blue-green southern favourite. Nosy enough to follow your bait all the way up.",
        fillet_text="Sweet, flaky blue cod fillet. The pride of the deep south.",
        top=[(0, .005), (.03, .035), (.09, .068), (.17, .092), (.28, .104), (.45, .096), (.62, .072), (.76, .050), (.85, .043)],
        bottom=[(0, -.02), (.04, -.050), (.12, -.082), (.22, -.100), (.36, -.100), (.52, -.080), (.68, -.055), (.78, -.043), (.85, -.040)],
        width=[(0, .025), (.05, .055), (.14, .080), (.24, .086), (.40, .074), (.60, .046), (.76, .024), (.85, .016)],
        body_end=.85, tail=(.15, .135, .07), dorsal=(.26, .80, [(0, .025), (.1, .042), (.2, .052), (.5, .058), (.85, .056), (1, .022)], 40, 26, False),
        anal=(.45, .79, [(0, .022), (.1, .044), (.8, .046), (1, .02)], 42, 18, False),
        pectoral=(.255, -.025, .055, .140, 4, 30, 18, 16), pelvic=(.205, -.088, .022, .115, 20, 18, 8, 6),
        eye=(.115, .046, .021), mouth=(-.008, .085, -.034), gill=(.245, .022), scale=.0058),
    hoki=fish(
        title="Hoki", length=.90, kg=2.2, size=(5, 1), flesh="white",
        text="A long silver hoki from the deep, well off its usual track. Comes up to feed at night.",
        fillet_text="Long, soft hoki fillet. You have eaten this in more fish fingers than you think.",
        top=[(0, .0), (.03, .022), (.08, .042), (.14, .058), (.22, .068), (.34, .064), (.50, .048), (.68, .030), (.85, .014), (.97, .004)],
        bottom=[(0, -.016), (.035, -.036), (.09, -.056), (.16, -.070), (.25, -.076), (.36, -.066), (.50, -.046), (.68, -.026), (.85, -.012), (.97, -.004)],
        width=[(0, .009), (.04, .022), (.12, .034), (.22, .038), (.36, .032), (.52, .022), (.70, .012), (.86, .006), (.97, .002)],
        body_end=.97, tail=(.03, .0045, .0), dorsal=(.19, .27, [(0, .05), (.15, .088), (.5, .058), (1, .012)], 38, 11, False),
        second=(.285, .97, [(0, .018), (.08, .030), (.5, .027), (.85, .018), (1, .008)], 48, 60, False),
        anal=(.37, .97, [(0, .018), (.06, .030), (.5, .024), (.85, .016), (1, .008)], 48, 54, False),
        pectoral=(.195, -.010, .020, .115, 2, 9, 12, 16), pelvic=(.215, -.072, .014, .068, 22, 12, 8, 7),
        eye=(.072, .016, .0165), mouth=(-.008, .062, -.026), gill=(.172, .012), scale=.0),
    kahawai=fish(
        title="Kahawai", length=.55, kg=2.1, size=(4, 1), flesh="dark",
        text="The people's fish. Fights like one twice its size and tastes best off the smoker.",
        fillet_text="Dark, oily kahawai fillet. Crying out for manuka smoke.",
        top=[(0, .0), (.03, .030), (.09, .064), (.17, .098), (.28, .122), (.40, .116), (.54, .086), (.68, .046), (.77, .026), (.81, .027)],
        bottom=[(0, -.014), (.04, -.042), (.12, -.082), (.22, -.114), (.34, -.126), (.48, -.108), (.62, -.064), (.73, -.030), (.81, -.025)],
        width=[(0, .010), (.05, .034), (.14, .056), (.27, .068), (.42, .060), (.60, .036), (.74, .016), (.81, .010)],
        body_end=.81, tail=(.19, .125, .62), dorsal=(.29, .69, [(0, .04), (.06, .088), (.14, .098), (.3, .062), (.45, .036), (.8, .028), (1, .012)], 36, 24, True),
        anal=(.55, .70, [(0, .026), (.2, .042), (1, .012)], 42, 11, False),
        pectoral=(.255, -.025, .026, .115, 10, 13, 13, 14), pelvic=(.305, -.120, .018, .085, 22, 12, 8, 6),
        eye=(.088, .024, .0165), mouth=(-.006, .070, -.022), gill=(.225, .018), scale=.0078),
    kingfish=fish(
        title="Kingfish", length=.98, kg=9.5, size=(6, 2), flesh="dark", fillets=4,
        text="A yellowtail kingfish. Pound for pound the hardest fighter in the bay.",
        fillet_text="A thick slab of kingfish. Good enough to eat raw, if you trust your knife.",
        top=[(0, .0), (.03, .028), (.09, .060), (.18, .092), (.30, .112), (.42, .108), (.56, .082), (.70, .044), (.79, .018), (.82, .016)],
        bottom=[(0, -.012), (.04, -.034), (.12, -.066), (.22, -.092), (.34, -.106), (.48, -.096), (.62, -.064), (.74, -.028), (.82, -.016)],
        width=[(0, .009), (.05, .030), (.14, .050), (.28, .062), (.44, .056), (.62, .034), (.75, .016), (.82, .012)],
        body_end=.82, tail=(.18, .135, .70), dorsal=(.31, .40, [(0, .018), (.3, .030), (1, .010)], 48, 7, True),
        second=(.415, .78, [(0, .05), (.06, .070), (.2, .038), (.6, .022), (1, .012)], 46, 32, False),
        anal=(.52, .78, [(0, .036), (.08, .050), (.25, .028), (1, .010)], 46, 20, False),
        pectoral=(.225, -.022, .022, .105, 10, 11, 12, 16), pelvic=(.245, -.095, .016, .105, 18, 12, 8, 6),
        eye=(.088, .020, .0135), mouth=(-.006, .066, -.018), gill=(.205, .016), scale=.0045),
    tarakihi=fish(
        title="Tarakihi", length=.42, kg=1.2, size=(3, 2), flesh="white",
        text="Silver, with a black saddle behind the head. Small mouth, so small hooks.",
        fillet_text="Delicate tarakihi fillet. The fish and chip shop's best-kept secret.",
        top=[(0, .0), (.03, .036), (.09, .092), (.16, .142), (.25, .170), (.36, .164), (.50, .122), (.64, .068), (.75, .034), (.80, .030)],
        bottom=[(0, -.012), (.04, -.044), (.12, -.090), (.22, -.130), (.34, -.142), (.48, -.118), (.60, -.072), (.73, -.032), (.80, -.028)],
        width=[(0, .009), (.05, .032), (.14, .056), (.27, .066), (.42, .056), (.60, .034), (.74, .015), (.80, .010)],
        body_end=.80, tail=(.20, .135, .52), dorsal=(.24, .73, [(0, .03), (.12, .072), (.3, .078), (.5, .050), (.6, .052), (1, .016)], 38, 30, True),
        anal=(.52, .69, [(0, .03), (.2, .056), (1, .014)], 42, 12, False),
        pectoral=(.255, -.045, .030, .270, 12, 7, 12, 12), pelvic=(.315, -.140, .018, .105, 22, 12, 8, 6),
        eye=(.108, .052, .0215), mouth=(-.006, .052, -.024), gill=(.232, .026), scale=.0078),
    gurnard=fish(
        title="Red Gurnard", length=.42, kg=.9, size=(3, 2), flesh="white",
        text="Bright red, built like a tank and grunts at you. Walks the sand on its fins.",
        fillet_text="Firm pinkish gurnard fillet. Holds together in any pan.",
        top=[(0, -.006), (.04, .032), (.10, .072), (.17, .091), (.26, .096), (.38, .086), (.54, .062), (.70, .038), (.80, .026), (.83, .026)],
        bottom=[(0, -.030), (.05, -.052), (.13, -.072), (.24, -.084), (.36, -.078), (.52, -.056), (.68, -.034), (.83, -.022)],
        width=[(0, .030), (.04, .050), (.12, .072), (.20, .080), (.32, .068), (.50, .044), (.68, .024), (.83, .012)],
        body_end=.83, tail=(.17, .095, .22), dorsal=(.27, .43, [(0, .05), (.15, .095), (.35, .088), (1, .012)], 36, 9, True),
        second=(.455, .79, [(0, .028), (.12, .046), (.8, .034), (1, .014)], 42, 16, False),
        anal=(.45, .78, [(0, .024), (.12, .038), (.8, .030), (1, .014)], 42, 15, False),
        pectoral=(.265, -.018, .045, .275, 6, 64, 32, 11), pelvic=(.255, -.070, .022, .150, 14, 18, 10, 6),
        eye=(.125, .052, .0195), mouth=(-.022, .065, -.046), gill=(.240, .014), scale=.0042),
    browntrout=fish(
        title="Brown Trout", length=.58, kg=2.3, size=(4, 1), flesh="pink",
        text="A wary old brown with red and black spots. Did well to fool it.",
        fillet_text="Pink trout fillet. Butter, lemon, done.",
        top=[(0, .0), (.03, .030), (.09, .060), (.18, .088), (.30, .104), (.44, .102), (.60, .076), (.74, .048), (.82, .038), (.86, .040)],
        bottom=[(0, -.014), (.04, -.038), (.11, -.066), (.22, -.096), (.36, -.112), (.52, -.100), (.66, -.066), (.77, -.040), (.86, -.038)],
        width=[(0, .010), (.05, .032), (.13, .050), (.27, .060), (.44, .056), (.62, .038), (.76, .020), (.86, .012)],
        body_end=.86, tail=(.14, .105, .06), dorsal=(.41, .55, [(0, .045), (.12, .092), (.5, .070), (1, .032)], 38, 13, False),
        anal=(.68, .77, [(0, .034), (.15, .070), (1, .022)], 42, 10, False), adipose=(.755, .785, [(0, .016), (.5, .032), (1, .020)], 52, 3, False),
        pectoral=(.205, -.062, .024, .115, 16, 15, 10, 13), pelvic=(.475, -.104, .020, .080, 20, 14, 8, 9),
        eye=(.090, .022, .0145), mouth=(-.006, .125, -.030), gill=(.195, .018), scale=.0032),
    rainbowtrout=fish(
        title="Rainbow Trout", length=.56, kg=2.0, size=(4, 1), flesh="pink",
        text="A fat Taupo rainbow with a pink stripe down its side. Goes straight for the sky when hooked.",
        fillet_text="Bright pink rainbow trout fillet. Better smoked, and everyone will tell you so.",
        top=[(0, .0), (.03, .028), (.08, .054), (.17, .090), (.30, .114), (.44, .110), (.60, .080), (.74, .048), (.82, .036), (.86, .038)],
        bottom=[(0, -.012), (.04, -.034), (.10, -.062), (.21, -.100), (.36, -.120), (.52, -.106), (.66, -.068), (.77, -.039), (.86, -.036)],
        width=[(0, .009), (.05, .030), (.13, .050), (.27, .062), (.44, .058), (.62, .038), (.76, .019), (.86, .011)],
        body_end=.86, tail=(.14, .115, .22), dorsal=(.42, .55, [(0, .045), (.12, .090), (.5, .066), (1, .030)], 38, 12, False),
        anal=(.68, .77, [(0, .034), (.15, .070), (1, .022)], 42, 11, False), adipose=(.755, .785, [(0, .016), (.5, .030), (1, .018)], 52, 3, False),
        pectoral=(.195, -.062, .024, .110, 16, 14, 10, 13), pelvic=(.485, -.112, .020, .078, 20, 14, 8, 9),
        eye=(.082, .022, .0150), mouth=(-.006, .092, -.026), gill=(.182, .018), scale=.0030),
    eel=fish(
        title="Longfin Eel", length=.95, kg=2.4, size=(5, 1), flesh="white",
        text="Tuna, the longfin eel. Some of these are older than your grandad, so maybe let the big ones be.",
        fillet_text="Rich, fatty eel. Hang it over a smoky fire and be patient.",
        top=[(0, .002), (.02, .014), (.06, .026), (.12, .034), (.25, .038), (.45, .037), (.65, .030), (.82, .020), (.94, .010), (.985, .003)],
        bottom=[(0, -.008), (.02, -.018), (.06, -.028), (.12, -.036), (.25, -.042), (.45, -.040), (.65, -.030), (.82, -.019), (.94, -.009), (.985, -.003)],
        width=[(0, .010), (.02, .018), (.06, .026), (.12, .032), (.25, .036), (.45, .034), (.65, .024), (.82, .013), (.94, .006), (.985, .002)],
        body_end=.985, tail=(.015, .0035, .0), dorsal=(.29, .985, [(0, .004), (.15, .016), (.7, .024), (.95, .018), (1, .010)], 50, 90, False),
        anal=(.43, .985, [(0, .004), (.12, .014), (.7, .022), (.95, .018), (1, .010)], 50, 80, False),
        pectoral=(.135, .000, .018, .046, 4, 34, 20, 14),
        eye=(.036, .008, .0052), mouth=(-.006, .052, -.010), gill=(.122, .004), scale=.0),
)
