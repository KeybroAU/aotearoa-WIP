// KeybrosKiwiClothing. Packed .paa files live in data\.
// Source print-layer PNGs stay in Project store media/clothing-layers/ (not packed).
// Texture basenames match Harri's clothing PAA inventory; convert mich2001_kiwi.png → .paa before packing.

class CfgPatches
{
	class KeybrosKiwiClothing
	{
		units[] =
		{
			"Tshirt_keybrogaming",
			"Tshirt_AB",
			"Tshirt_black_ZEN",
			"Tshirt_chch",
			"Tshirt_HF",
			"Tshirt_kiwi",
			"Tshirt_kiwicamo",
			"Tshirt_kiwide_classic",
			"Tshirt_kiwide_black",
			"Tshirt_kiwide_blk2",
			"Tshirt_white",
			"Tshirt_ZenBlack",
			"Hoodie_fonterra",
			"BeanieHat_fonterra",
			"PlateCarrierVest_kiwicamo",
			"BallisticHelmet_kiwi",
			"TortillaBag_tortila_Kiwide"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Tops",
			"DZ_Characters_Headgear",
			"DZ_Characters_Vests",
			"DZ_Characters_Backpacks"
		};
	};
};

class CfgVehicles
{
	class Tshirt_ColorBase;
	class Hoodie_ColorBase;
	class BeanieHat_ColorBase;
	class TortillaBag;
	class PlateCarrierVest;
	class BallisticHelmet_ColorBase;

	// --- T-shirts ---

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

	class Tshirt_AB: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "AB T-Shirt";
		descriptionShort = "Kiwiana AB branded tee.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_AB_co.paa",
			"KeybrosKiwiClothing\data\tshirt_AB_co.paa",
			"KeybrosKiwiClothing\data\tshirt_AB_co.paa"
		};
	};

	class Tshirt_black_ZEN: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Zen Black T-Shirt";
		descriptionShort = "Zenarchist black tee.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_black_ZEN.paa",
			"KeybrosKiwiClothing\data\tshirt_black_ZEN.paa",
			"KeybrosKiwiClothing\data\tshirt_black_ZEN.paa"
		};
	};

	class Tshirt_chch: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Christchurch T-Shirt";
		descriptionShort = "Christchurch / CHCH branded tee.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_chch_co.paa",
			"KeybrosKiwiClothing\data\tshirt_chch_co.paa",
			"KeybrosKiwiClothing\data\tshirt_chch_co.paa"
		};
	};

	class Tshirt_HF: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "HF T-Shirt";
		descriptionShort = "Hardcore / HF branded tee.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_HF.paa",
			"KeybrosKiwiClothing\data\tshirt_HF.paa",
			"KeybrosKiwiClothing\data\tshirt_HF.paa"
		};
	};

	class Tshirt_kiwi: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Kiwi T-Shirt";
		descriptionShort = "Kiwi branded survival tee.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_kiwi.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwi.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwi.paa"
		};
	};

	class Tshirt_kiwicamo: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Kiwi Camo T-Shirt";
		descriptionShort = "Kiwi camo patterned tee.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_kiwicamo.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwicamo.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwicamo.paa"
		};
	};

	// Distinct from kiwide pack class Tshirt_kiwide (uses tshirt_kiwide_co.paa).
	class Tshirt_kiwide_classic: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Kiwide Classic T-Shirt";
		descriptionShort = "Kiwide branded tee (inventory tshirt_kiwide.paa).";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_kiwide.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwide.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwide.paa"
		};
	};

	class Tshirt_kiwide_black: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Kiwide Black T-Shirt";
		descriptionShort = "Kiwide black branded tee.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_kiwide_black.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwide_black.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwide_black.paa"
		};
	};

	class Tshirt_kiwide_blk2: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Kiwide Black T-Shirt 2";
		descriptionShort = "Kiwide black tee variant 2.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_kiwide_blk2.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwide_blk2.paa",
			"KeybrosKiwiClothing\data\tshirt_kiwide_blk2.paa"
		};
	};

	class Tshirt_white: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "White T-Shirt";
		descriptionShort = "White Kiwiana tee.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_white_co.paa",
			"KeybrosKiwiClothing\data\tshirt_white_co.paa",
			"KeybrosKiwiClothing\data\tshirt_white_co.paa"
		};
	};

	class Tshirt_ZenBlack: Tshirt_ColorBase
	{
		scope = 2;
		displayName = "Zenarchist Black T-Shirt";
		descriptionShort = "Zenarchist black branded tee.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tshirt_ZenBlack.paa",
			"KeybrosKiwiClothing\data\tshirt_ZenBlack.paa",
			"KeybrosKiwiClothing\data\tshirt_ZenBlack.paa"
		};
	};

	// --- Hoodie / headgear ---

	class Hoodie_fonterra: Hoodie_ColorBase
	{
		scope = 2;
		displayName = "Fonterra Hoodie";
		descriptionShort = "Fonterra hi-vis hoodie.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\hoodie_fonterra.paa",
			"KeybrosKiwiClothing\data\hoodie_fonterra.paa",
			"KeybrosKiwiClothing\data\hoodie_fonterra.paa"
		};
	};

	class BeanieHat_fonterra: BeanieHat_ColorBase
	{
		scope = 2;
		displayName = "Fonterra Beanie";
		descriptionShort = "Fonterra branded beanie.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\BeanieHat_fonterra.paa",
			"KeybrosKiwiClothing\data\BeanieHat_fonterra.paa",
			"KeybrosKiwiClothing\data\BeanieHat_fonterra.paa"
		};
	};

	// --- Vest / helmet / backpack ---

	class PlateCarrierVest_kiwicamo: PlateCarrierVest
	{
		scope = 2;
		displayName = "Kiwi Camo Plate Carrier";
		descriptionShort = "Kiwi camo ballistic vest / plate carrier.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\ballisticvest_kiwicamo.paa",
			"KeybrosKiwiClothing\data\ballisticvest_kiwicamo.paa",
			"KeybrosKiwiClothing\data\ballisticvest_kiwicamo.paa"
		};
	};

	// Vanilla MICH 2001-style helmet. Pack mich2001_kiwi.paa (source inventory also has mich2001_kiwi.png).
	class BallisticHelmet_kiwi: BallisticHelmet_ColorBase
	{
		scope = 2;
		displayName = "Kiwi MICH 2001 Helmet";
		descriptionShort = "Kiwi branded ballistic / MICH 2001 helmet.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\mich2001_kiwi.paa",
			"KeybrosKiwiClothing\data\mich2001_kiwi.paa",
			"KeybrosKiwiClothing\data\mich2001_kiwi.paa"
		};
	};

	// Filename keeps Harri's inventory spelling tortila_*. Distinct from kiwide::TortillaBag_kiwide.
	class TortillaBag_tortila_Kiwide: TortillaBag
	{
		scope = 2;
		displayName = "Kiwide Tortilla Bag";
		descriptionShort = "Kiwide tortilla backpack (tortila_Kiwide.paa).";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiClothing\data\tortila_Kiwide.paa",
			"KeybrosKiwiClothing\data\tortila_Kiwide.paa",
			"KeybrosKiwiClothing\data\tortila_Kiwide.paa"
		};
	};
};
