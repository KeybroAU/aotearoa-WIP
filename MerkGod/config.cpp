// MerkGod — Jesus-outfit clothing pack (Harri).
// Layout matches KeybrosKiwiClothing: $PBOPREFIX$, config.cpp, mod.cpp, textures in data\.
// Texture basenames match Harri's MerkGod Desktop\data GIMP PAA drop. Config paths are
// MerkGod\data\<exact-basename>.paa. Convert / drop .paa beside this config before packing.
// Skirt_Kilt: ground model MerkGod\data\Skirt_Kilt.p3d + Kilt_Texture.paa.
// ClothingTypes must override vanilla Skirt_m / Skirt_f or the character wears the short skirt.
// Worn meshes: MerkGod\data\Skirt_Kilt_M.p3d / Skirt_Kilt_F.p3d (Harri Desktop exact basenames — case matters on Linux).
// Sombrero = CowboyHat_ColorBase (vanilla cowboy-hat UV), same pattern as other Keybros hat reskins.
// itemSize on tshirt_* and Skirt_Kilt is +1 inventory footprint vs vanilla parent defaults.

class CfgPatches
{
	class MerkGod
	{
		units[] =
		{
			"Tshirt_TunicBlood",
			"Tshirt_TunicBloodheart",
			"Tshirt_black_ZEN",
			"Tshirt_ZenBlack",
			"Skirt_Kilt",
			"MerkGod_Sombrero"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Tops",
			"DZ_Characters_Pants",
			"DZ_Characters_Headgear"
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
		version = "0.4";
		extra = 0;
		type = "mod";
	};
};

class CfgVehicles
{
	class Tshirt_ColorBase;
	class Skirt_ColorBase;
	class CowboyHat_ColorBase;

	// --- Blood tunic (tee UV) ---

	class Tshirt_TunicBlood: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Blood Tunic";
		descriptionShort = "Off-white linen tunic. The stains are historical. Allegedly.";
		// Vanilla Tshirt_ColorBase itemSize {3,2} → +1 footprint
		itemSize[] = {4, 2};
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\tshirt_TunicBlood.paa",
			"MerkGod\data\tshirt_TunicBlood.paa",
			"MerkGod\data\tshirt_TunicBlood.paa"
		};
	};

	// --- Blood tunic + Sacred Heart ---

	class Tshirt_TunicBloodheart: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Sacred Heart Blood Tunic";
		descriptionShort = "Blood-stained linen with the Sacred Heart still glowing. Yeah good thanks.";
		itemSize[] = {4, 2};
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\tshirt_TunicBloodheart.paa",
			"MerkGod\data\tshirt_TunicBloodheart.paa",
			"MerkGod\data\tshirt_TunicBloodheart.paa"
		};
	};

	// --- Zen black tees (same basenames as Desktop data drop) ---

	class Tshirt_black_ZEN: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Zen Black T-Shirt";
		descriptionShort = "MerkGod-approved Zenarchist black tee. Quietly loud.";
		itemSize[] = {4, 2};
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\tshirt_black_ZEN.paa",
			"MerkGod\data\tshirt_black_ZEN.paa",
			"MerkGod\data\tshirt_black_ZEN.paa"
		};
	};

	class Tshirt_ZenBlack: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Zenarchist Black T-Shirt";
		descriptionShort = "The other Zen black. Same vibes, different bake.";
		itemSize[] = {4, 2};
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\tshirt_ZenBlack.paa",
			"MerkGod\data\tshirt_ZenBlack.paa",
			"MerkGod\data\tshirt_ZenBlack.paa"
		};
	};

	// --- Kilt as Skirt_ColorBase (custom p3d + Kilt_Texture.paa) ---
	// hiddenSelections inherited from Skirt_ColorBase (camoGround / camoMale / camoFemale)
	// model = inventory/ground (vanilla Skirt_g role). ClothingTypes = on-body worn meshes.
	// Without ClothingTypes override, inherit points at vanilla \dz\characters\pants\Skirt_m/f.p3d.

	class Skirt_Kilt: Skirt_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Plaid Kilt";
		descriptionShort = "It's a skirt. It's a kilt. Pleats and all — don't ask, just wear it.";
		model = "MerkGod\data\Skirt_Kilt.p3d";
		// Vanilla Skirt_ColorBase itemSize {3,2} → +1 footprint (same step-up as tees)
		itemSize[] = {4, 2};
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\Kilt_Texture.paa",
			"MerkGod\data\Kilt_Texture.paa",
			"MerkGod\data\Kilt_Texture.paa"
		};
		class ClothingTypes
		{
			male = "MerkGod\data\Skirt_Kilt_M.p3d";
			female = "MerkGod\data\Skirt_Kilt_F.p3d";
		};
	};

	// --- Sombrero on vanilla CowboyHat (cowboy-hat UV → sombrero_merkgod_co.paa) ---

	class MerkGod_Sombrero: CowboyHat_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Sombrero";
		descriptionShort = "Black embroidered sombrero on the vanilla cowboy-hat class. Wide brim salvation.";
		hiddenSelectionsTextures[] =
		{
			"MerkGod\data\sombrero_merkgod_co.paa",
			"MerkGod\data\sombrero_merkgod_co.paa",
			"MerkGod\data\sombrero_merkgod_co.paa"
		};
	};
};
