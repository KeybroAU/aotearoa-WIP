// MerkGodTunic — Jesus-style tunic reskin on the vanilla t-shirt mesh.
// Separate addon, same split as MerkGodSombrero. Existing MerkGod tunic classes are unchanged.
// Texture: MerkGodTunic\data\tunic_jesus_co.paa (vanilla tee UV).
// No tunic p3d is in this repo, so the class keeps the parent Tshirt model.

class CfgPatches
{
	class MerkGodTunic
	{
		units[] =
		{
			"MerkGod_JesusTunic"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Tops"
		};
	};
};

class CfgMods
{
	class MerkGodTunic
	{
		dir = "MerkGodTunic";
		picture = "";
		action = "https://keybrogaming.com";
		hideName = 0;
		hidePicture = 1;
		name = "MerkGod Tunic";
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

	class MerkGod_JesusTunic: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "MerkGod Jesus Tunic";
		descriptionShort = "Off-white linen tunic. Blood on the cloth, Sacred Heart on the chest.";
		// Same +1 inventory step as the MerkGod blood tunics.
		itemSize[] = {4, 2};
		hiddenSelectionsTextures[] =
		{
			"MerkGodTunic\data\tunic_jesus_co.paa",
			"MerkGodTunic\data\tunic_jesus_co.paa",
			"MerkGodTunic\data\tunic_jesus_co.paa"
		};
	};
};
