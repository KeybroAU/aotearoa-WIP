// MerkGodTunicTest — three Jesus robe versions from edited vanilla coat MLODs.
// Separate addon, same split as MerkGodSombrero. Vanilla P:\ files are unchanged.
// PR 73 t-shirt tunic is a different branch and is not part of this pack.
// Clean robes stay. Blood-stained robes are separate p3ds and spawn classes.

class CfgPatches
{
	class MerkGodTunicTest
	{
		units[] =
		{
			"MerkGod_JesusRobeWinter",
			"MerkGod_JesusRobeKameez",
			"MerkGod_JesusRobeLab",
			"MerkGod_JesusRobeWinterBlood",
			"MerkGod_JesusRobeKameezBlood",
			"MerkGod_JesusRobeLabBlood",
			"MerkGod_JesusOnePieceRobe"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Tops",
			"DZ_Characters_Nasdara_Tops"
		};
	};
};

class CfgMods
{
	class MerkGodTunicTest
	{
		dir = "MerkGodTunicTest";
		picture = "";
		action = "https://keybrogaming.com";
		hideName = 0;
		hidePicture = 1;
		name = "MerkGod Jesus Robes";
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
	class WinterMilitaryCoat_ColorBase;
	class KameezShirt_ColorBase;
	class LabCoat;

	class MerkGod_JesusRobeWinter: WinterMilitaryCoat_ColorBase
	{
		scope = 2;
		displayName = "Jesus Robe (Winter Coat)";
		descriptionShort = "Cream ankle robe cut from the military winter coat. Red stole over the cream robe, Sacred Heart on the chest.";
		model = "MerkGodTunicTest\data\robe_winter_g.p3d";
		weight = 800;
		heatIsolation = 0.7;
		hiddenSelectionsTextures[] =
		{
			"MerkGodTunicTest\data\robe_winter_co.paa",
			"MerkGodTunicTest\data\robe_winter_co.paa",
			"MerkGodTunicTest\data\robe_winter_co.paa"
		};
		class ClothingTypes
		{
			male = "MerkGodTunicTest\data\robe_winter_m.p3d";
			female = "MerkGodTunicTest\data\robe_winter_f.p3d";
		};
	};

	class MerkGod_JesusRobeKameez: KameezShirt_ColorBase
	{
		scope = 2;
		displayName = "Jesus Robe (Kameez)";
		descriptionShort = "Cream ankle robe cut from the kameez. Red stole over the cream robe, Sacred Heart on the chest.";
		model = "MerkGodTunicTest\data\robe_kameez_g.p3d";
		hiddenSelectionsTextures[] =
		{
			"MerkGodTunicTest\data\robe_kameez_co.paa",
			"MerkGodTunicTest\data\robe_kameez_co.paa",
			"MerkGodTunicTest\data\robe_kameez_co.paa"
		};
		class ClothingTypes
		{
			male = "MerkGodTunicTest\data\robe_kameez_m.p3d";
			female = "MerkGodTunicTest\data\robe_kameez_f.p3d";
		};
	};

	class MerkGod_JesusRobeLab: LabCoat
	{
		scope = 2;
		displayName = "Jesus Robe (Lab Coat)";
		descriptionShort = "Cream ankle robe cut from the lab coat. Red stole over the cream robe, Sacred Heart on the chest.";
		model = "MerkGodTunicTest\data\robe_lab_g.p3d";
		hiddenSelectionsTextures[] =
		{
			"MerkGodTunicTest\data\robe_lab_co.paa",
			"MerkGodTunicTest\data\robe_lab_co.paa",
			"MerkGodTunicTest\data\robe_lab_co.paa"
		};
		class ClothingTypes
		{
			male = "MerkGodTunicTest\data\robe_lab_m.p3d";
			female = "MerkGodTunicTest\data\robe_lab_f.p3d";
		};
	};

	class MerkGod_JesusRobeWinterBlood: WinterMilitaryCoat_ColorBase
	{
		scope = 2;
		displayName = "Jesus Robe (Winter Coat, Blood)";
		descriptionShort = "Blood-stained cream ankle robe cut from the military winter coat. Red stole, Sacred Heart, and the Jesus tunic blood stains.";
		model = "MerkGodTunicTest\data\robe_winter_blood_g.p3d";
		weight = 800;
		heatIsolation = 0.7;
		hiddenSelectionsTextures[] =
		{
			"MerkGodTunicTest\data\robe_winter_blood_co.paa",
			"MerkGodTunicTest\data\robe_winter_blood_co.paa",
			"MerkGodTunicTest\data\robe_winter_blood_co.paa"
		};
		class ClothingTypes
		{
			male = "MerkGodTunicTest\data\robe_winter_blood_m.p3d";
			female = "MerkGodTunicTest\data\robe_winter_blood_f.p3d";
		};
	};

	class MerkGod_JesusRobeKameezBlood: KameezShirt_ColorBase
	{
		scope = 2;
		displayName = "Jesus Robe (Kameez, Blood)";
		descriptionShort = "Blood-stained cream ankle robe cut from the kameez. Red stole, Sacred Heart, and the Jesus tunic blood stains.";
		model = "MerkGodTunicTest\data\robe_kameez_blood_g.p3d";
		hiddenSelectionsTextures[] =
		{
			"MerkGodTunicTest\data\robe_kameez_blood_co.paa",
			"MerkGodTunicTest\data\robe_kameez_blood_co.paa",
			"MerkGodTunicTest\data\robe_kameez_blood_co.paa"
		};
		class ClothingTypes
		{
			male = "MerkGodTunicTest\data\robe_kameez_blood_m.p3d";
			female = "MerkGodTunicTest\data\robe_kameez_blood_f.p3d";
		};
	};

	class MerkGod_JesusRobeLabBlood: LabCoat
	{
		scope = 2;
		displayName = "Jesus Robe (Lab Coat, Blood)";
		descriptionShort = "Blood-stained cream ankle robe cut from the lab coat. Red stole, Sacred Heart, and the Jesus tunic blood stains.";
		model = "MerkGodTunicTest\data\robe_lab_blood_g.p3d";
		hiddenSelectionsTextures[] =
		{
			"MerkGodTunicTest\data\robe_lab_blood_co.paa",
			"MerkGodTunicTest\data\robe_lab_blood_co.paa",
			"MerkGodTunicTest\data\robe_lab_blood_co.paa"
		};
		class ClothingTypes
		{
			male = "MerkGodTunicTest\data\robe_lab_blood_m.p3d";
			female = "MerkGodTunicTest\data\robe_lab_blood_f.p3d";
		};
	};

	class MerkGod_JesusOnePieceRobe: WinterMilitaryCoat_ColorBase
	{
		scope = 2;
		displayName = "Jesus One-Piece Robe";
		descriptionShort = "Cream robe shirt with the Sacred Heart, and a red cape over the shoulders. Long at the back and sides, open at the front so a kilt can show.";
		model = "MerkGodTunicTest\data\robe_onepiece_g.p3d";
		weight = 800;
		heatIsolation = 0.7;
		hiddenSelectionsTextures[] =
		{
			"MerkGodTunicTest\data\robe_onepiece_co.paa",
			"MerkGodTunicTest\data\robe_onepiece_co.paa",
			"MerkGodTunicTest\data\robe_onepiece_co.paa"
		};
		class ClothingTypes
		{
			male = "MerkGodTunicTest\data\robe_onepiece_m.p3d";
			female = "MerkGodTunicTest\data\robe_onepiece_f.p3d";
		};
	};
};