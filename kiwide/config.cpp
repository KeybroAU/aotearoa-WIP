// DayZ Kiwide clothing / gear pack. Packed .paa files live in data\.
// Source GIMP-ready PNGs and brand layers stay in the Project store media/kiwide/.

class CfgPatches
{
	class kiwide
	{
		units[] =
		{
			"Tshirt_kiwide",
			"Hoodie_kiwide",
			"TortillaBag_kiwide",
			"PlateCarrierVest_kiwide"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Tops",
			"DZ_Characters_Vests",
			"DZ_Characters_Backpacks"
		};
	};
};

class CfgVehicles
{
	class Tshirt_ColorBase;
	class Hoodie_ColorBase;
	class TortillaBag;
	class PlateCarrierVest;

	class Tshirt_kiwide: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "DayZ Kiwide T-Shirt";
		descriptionShort = "Kiwide branded survival tee.";
		hiddenSelectionsTextures[] =
		{
			"kiwide\data\tshirt_kiwide_co.paa",
			"kiwide\data\tshirt_kiwide_co.paa",
			"kiwide\data\tshirt_kiwide_co.paa"
		};
	};

	class Hoodie_kiwide: Hoodie_ColorBase
	{
		scope = 2;
		displayName = "DayZ Kiwide Hoodie";
		descriptionShort = "Kiwide branded hoodie.";
		hiddenSelectionsTextures[] =
		{
			"kiwide\data\hoodie_kiwide_co.paa",
			"kiwide\data\hoodie_kiwide_co.paa",
			"kiwide\data\hoodie_kiwide_co.paa"
		};
	};

	class TortillaBag_kiwide: TortillaBag
	{
		scope = 2;
		displayName = "DayZ Kiwide Tortilla Bag";
		descriptionShort = "Kiwide branded tortilla backpack.";
		hiddenSelectionsTextures[] =
		{
			"kiwide\data\tortilla_kiwide_co.paa",
			"kiwide\data\tortilla_kiwide_co.paa",
			"kiwide\data\tortilla_kiwide_co.paa"
		};
	};

	class PlateCarrierVest_kiwide: PlateCarrierVest
	{
		scope = 2;
		displayName = "DayZ Kiwide Plate Carrier";
		descriptionShort = "Kiwide branded plate carrier / ballistic vest.";
		hiddenSelectionsTextures[] =
		{
			"kiwide\data\ballisticvest_kiwide_co.paa",
			"kiwide\data\ballisticvest_kiwide_co.paa",
			"kiwide\data\ballisticvest_kiwide_co.paa"
		};
	};
};
