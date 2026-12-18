// MerkGod — Jesus-outfit clothing pack (Harri).
// Layout matches KeybrosKiwiClothing: $PBOPREFIX$, config.cpp, mod.cpp, textures in data\.
// PNG print layers live in data\png\ (flat_*) and UV bake in data\uv\; convert to *.paa
// with ImageToPAA before packing. Config always references the .paa names below.
// Placeholder models = closest vanilla parents until custom p3ds exist (see
// docs/jesus-outfit-p3d-rundown.md / Project store jesus-outfit-p3d-rundown).

class CfgPatches
{
	class MerkGod
	{
		units[] =
		{
			"MerkGod_Tunic",
			"MerkGod_Robe",
			"MerkGod_Kilt",
			"MerkGod_Sombrero",
			"MerkGod_Sporran",
			"MerkGod_Belt",
			"MerkGod_Glasses"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Tops",
			"DZ_Characters_Pants",
			"DZ_Characters_Headgear",
			"DZ_Characters_Glasses",
			"DZ_Characters_Belts",
			"DZ_Characters_Vests"
		};
	};
};

class CfgMods
{
	class MerkGod
	{
		dir = "MerkGod";
		picture = "";
		action = "https://keybrogaming.com";
		hideName = 0;
		hidePicture = 1;
		name = "MerkGod";
		credits = "KeybroAU / Harri";
		author = "KeybroAU";
		authorID = "0";
		version = "0.1";
		extra = 0;
		type = "mod";
	};
};

class CfgVehicles
{
	class Tshirt_ColorBase;
	class Hoodie_ColorBase;
	class CargoPants_ColorBase;
	class CowboyHat_ColorBase;
	class SportGlasses_ColorBase;
	class CivilianBelt;
	class PlateCarrierPouches;

	// --- Tunic (tee) — Sacred Heart baked onto chest UV of tunic_merkgod_co ---

	class MerkGod_Tunic: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Linen Tunic";
		descriptionShort = "Off-white linen tunic with Sacred Heart chest piece. Yeah good thanks.";
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\tunic_merkgod_co.paa",
			"MerkGod\data\tunic_merkgod_co.paa",
			"MerkGod\data\tunic_merkgod_co.paa"
		};
	};

	// --- Red robe / cape volume as hoodie placeholder ---

	class MerkGod_Robe: Hoodie_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Crimson Robe";
		descriptionShort = "Heavy red robe energy on a hoodie silhouette until the cape p3d lands.";
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\robe_merkgod_co.paa",
			"MerkGod\data\robe_merkgod_co.paa",
			"MerkGod\data\robe_merkgod_co.paa"
		};
	};

	// --- Kilt as cargo pants placeholder (plaid UV) ---

	class MerkGod_Kilt: CargoPants_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Plaid Kilt";
		descriptionShort = "Red/green tartan kilt vibes. Pleats pending custom p3d.";
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\kilt_merkgod_co.paa",
			"MerkGod\data\kilt_merkgod_co.paa",
			"MerkGod\data\kilt_merkgod_co.paa"
		};
	};

	// --- Sombrero on cowboy-hat UV (data\uv\sombrero_cowboyhat_co.png → sombrero_merkgod_co.paa) ---

	class MerkGod_Sombrero: CowboyHat_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Sombrero";
		descriptionShort = "Black embroidered sombrero cut for the vanilla cowboy-hat UV. Wide brim salvation.";
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\sombrero_merkgod_co.paa",
			"MerkGod\data\sombrero_merkgod_co.paa",
			"MerkGod\data\sombrero_merkgod_co.paa"
		};
	};

	// --- Sporran as pouch attachment placeholder (hangs off vest/belt until own p3d) ---

	class MerkGod_Sporran: PlateCarrierPouches
	{
		scope = 2;
		displayName = "MerkGod Sporran";
		descriptionShort = "Fur sporran with Celtic cantle. Pouch attachment stand-in until belt proxy exists.";
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\sporran_merkgod_co.paa",
			"MerkGod\data\sporran_merkgod_co.paa",
			"MerkGod\data\sporran_merkgod_co.paa"
		};
	};

	// --- Belt ---

	class MerkGod_Belt: CivilianBelt
	{
		scope = 2;
		displayName = "MerkGod Leather Belt";
		descriptionShort = "Thick black leather belt, engraved brass buckle. Holds the outfit together spiritually.";
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\belt_merkgod_co.paa",
			"MerkGod\data\belt_merkgod_co.paa",
			"MerkGod\data\belt_merkgod_co.paa"
		};
	};

	// --- Sunglasses ---

	class MerkGod_Glasses: SportGlasses_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Shades";
		descriptionShort = "Dark aviator energy. Don't stare into the Sacred Heart without these.";
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\glasses_merkgod_co.paa",
			"MerkGod\data\glasses_merkgod_co.paa",
			"MerkGod\data\glasses_merkgod_co.paa"
		};
	};
};
