// MerkGodSombrero — wide-brim sombrero from Harri's cowboy-hat MLOD copies.
// Original MerkGod sombrero files are unchanged. This pack is a separate addon.
// Worn mesh: MerkGodSombrero\data\Sombrero.p3d
// Ground / inventory: MerkGodSombrero\data\Sombrero_g.p3d
// Texture: MerkGodSombrero\data\sombrero_merkgod_co.paa (cowboy-hat UV).

class CfgPatches
{
	class MerkGodSombrero
	{
		units[] =
		{
			"MerkGod_SombreroWide"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Headgear"
		};
	};
};

class CfgMods
{
	class MerkGodSombrero
	{
		dir = "MerkGodSombrero";
		picture = "";
		action = "https://keybrogaming.com";
		hideName = 0;
		hidePicture = 1;
		name = "MerkGod Sombrero";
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
	class CowboyHat_ColorBase;

	class MerkGod_SombreroWide: CowboyHat_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Wide Sombrero";
		descriptionShort = "Black embroidered sombrero with a wider brim than the vanilla cowboy hat.";
		model = "MerkGodSombrero\data\Sombrero_g.p3d";
		hiddenSelectionsTextures[] =
		{
			"MerkGodSombrero\data\sombrero_merkgod_co.paa",
			"MerkGodSombrero\data\sombrero_merkgod_co.paa",
			"MerkGodSombrero\data\sombrero_merkgod_co.paa"
		};
		class ClothingTypes
		{
			male = "MerkGodSombrero\data\Sombrero.p3d";
			female = "MerkGodSombrero\data\Sombrero.p3d";
		};
	};
};
