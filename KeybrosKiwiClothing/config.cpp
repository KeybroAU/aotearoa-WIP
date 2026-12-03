// KeybrosKiwiClothing. Packed .paa files live in data\.
// Source print-layer PNGs stay in ../data/kiwiana-clothing/ (not packed).
// Produce data\tshirt_keybro_co.paa from those PNGs over the vanilla tee UV before packing.

class CfgPatches
{
	class KeybrosKiwiClothing
	{
		units[] =
		{
			"Tshirt_keybrogaming"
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

class CfgVehicles
{
	class Tshirt_ColorBase;

	class Tshirt_keybrogaming: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "KeybroGaming.com Shirt";
		descriptionShort = "Checkout Keybrogaming.com";
		itemsCargoSize[] = {8, 10};
		heatIsolation = 0.7;
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_keybro_co.paa",
			"KeybrosKiwiClothing\data\tshirt_keybro_co.paa",
			"KeybrosKiwiClothing\data\tshirt_keybro_co.paa"
		};
	};
};
