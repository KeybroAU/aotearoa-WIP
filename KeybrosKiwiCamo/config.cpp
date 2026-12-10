// Made with DevilZ DayZ Retexture Tool - The Devils Wish
// Mod pack: 19 retextured DayZ items
class CfgPatches
{
	class KeybrosKiwiCamo
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters_Headgear",
			"DZ_Characters_Backpacks",
			"DZ_Characters_Masks",
			"DZ_Characters_Pants",
			"DZ_Characters_Tops",
			"DZ_Characters_Vests",
			"DZ_Gear_Containers",
			"DZ_Characters_Gloves",
			"DZ_Characters_Shoes",
			"DZ_Weapons_Supports",
			"DZ_Weapons_Firearms_M4"
		};
	};
};

class CfgVehicles
{
	class Mich2001Helmet;
	class TortillaBag_Desert;
	class BalaclavaMask_BDU;
	class CargoPants_Black;
	class HuntingJacket_Brown;
	class PlateCarrierVest_Green;
	class PlateCarrierPouches_Winter;
	class TacticalShirt_Olive;
	class TShirt_Black;
	class Hoodie_Brown;
	class NBCJacketWhite;
	class NBCPantsWhite;
	class NBCGlovesGray;
	class NBCBootsWhite;
	class NBCHoodWhite;
	class GP5GasMask;
	class GhillieAtt_Tan;
	class TacticalGloves_Black;
	class KiwiCamo_Mich2001: Mich2001Helmet
	{
		scope = 2;
		displayName = "Kiwi Camo Mich2001";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Mich2001_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Mich2001_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Mich2001_co.paa"
		};
	};
	class KiwiCamo_Tortilla: TortillaBag_Desert
	{
		scope = 2;
		displayName = "Kiwi Camo Tortilla Bag";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Tortilla_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Tortilla_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Tortilla_co.paa"
		};
	};
	class KiwiCamo_Balaclava: BalaclavaMask_BDU
	{
		scope = 2;
		displayName = "KiwiCamoBalaclava";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Balaclava_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Balaclava_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Balaclava_co.paa"
		};
	};
	class Kiwicamo_Cargo_Pants: CargoPants_Black
	{
		scope = 2;
		displayName = "Kiwicamo Cargo Pants";
		hiddenSelectionsTextures[] =
		{
			"DZ\characters\pants\data\CargoPants_g_Black_co.paa",
			"KeybrosKiwiCamo\data\Kiwicamo_Cargo_Pants_co.paa",
			"KeybrosKiwiCamo\data\Kiwicamo_Cargo_Pants_co.paa"
		};
	};
	class KiwiCamo_Hunting_Jacket: HuntingJacket_Brown
	{
		scope = 2;
		displayName = "KiwiCamo Hunting Jacket";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Hunting_Jacket_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Hunting_Jacket_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Hunting_Jacket_co.paa"
		};
	};
	class KiwiCamo_Plate_Carrier: PlateCarrierVest_Green
	{
		scope = 2;
		displayName = "KiwiCamo Plate Carrier";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Plate_Carrier_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Plate_Carrier_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Plate_Carrier_co.paa"
		};
	};
	class KiwiCamo_Pouches: PlateCarrierPouches_Winter
	{
		scope = 2;
		displayName = "KiwiCamo Pouches";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Pouches_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Pouches_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Pouches_co.paa"
		};
	};
	class KiwiCamo_Tactical_Shirt: TacticalShirt_Olive
	{
		scope = 2;
		displayName = "KiwiCamo Tactical Shirt";
		hiddenSelectionsTextures[] =
		{
			"\dz\characters\tops\data\PCU5Jacket_ground_Olive_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Tactical_Shirt_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Tactical_Shirt_co.paa"
		};
	};
	class KiwiCamo_T_Shirt: TShirt_Black
	{
		scope = 2;
		displayName = "KiwiCamo TShirt";
		hiddenSelectionsTextures[] =
		{
			"\DZ\characters\tops\Data\tshirt_ground_black_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_T_Shirt_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_T_Shirt_co.paa"
		};
	};
	class KiwiCamo_Hoodie: Hoodie_Brown
	{
		scope = 2;
		displayName = "KiwiCamo Hoodie";
		hiddenSelectionsTextures[] =
		{
			"\dz\characters\tops\data\hoodie_m_grd_brown_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Hoodie_co.paa",
			"\dz\characters\tops\data\hoodie_f_brown_co.paa"
		};
	};
	class KiwiCamo_NBC_Jacket: NBCJacketWhite
	{
		scope = 2;
		displayName = "KiwiCamo NBC Jacket";
		hiddenSelectionsTextures[] =
		{
			"\dz\characters\tops\Data\NBC_Jacket_g_white_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Jacket_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Jacket_co.paa"
		};
	};
	class KiwiCamo_NBC_Pants: NBCPantsWhite
	{
		scope = 2;
		displayName = "KiwiCamo NBC Pants";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Pants_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Pants_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Pants_co.paa"
		};
	};
	class KiwiCamo_NBC_Gloves: NBCGlovesGray
	{
		scope = 2;
		displayName = "KiwiCamo NBC Gloves";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Gloves_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Gloves_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Gloves_co.paa"
		};
	};
	class KiwiCamo_NBC_Boots: NBCBootsWhite
	{
		scope = 2;
		displayName = "KiwCamo NBC Boots";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Boots_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Boots_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Boots_co.paa"
		};
	};
	class KiwiCamo_NBC_Hood: NBCHoodWhite
	{
		scope = 2;
		displayName = "KiwiCamo NBC Hood";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Hood_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Hood_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_NBC_Hood_co.paa"
		};
	};
	class KiwiCamo_Gas_Mask: GP5GasMask
	{
		scope = 2;
		displayName = "KiwiCamo Gas Mask";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Gas_Mask_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Gas_Mask_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Gas_Mask_co.paa"
		};
	};
	class KiwiCamo_Ghillie_Wrap: GhillieAtt_Tan
	{
		scope = 2;
		displayName = "KiwiCamo Ghillie Wrap";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Ghillie_Wrap_co.paa"
		};
	};
	class KiwiCamo_Tactical_Gloves: TacticalGloves_Black
	{
		scope = 2;
		displayName = "KiwiCamo Tactical Gloves";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Tactical_Gloves_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Tactical_Gloves_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Tactical_Gloves_co.paa"
		};
	};
};

class CfgWeapons
{
	class M4A1;
	class KiwiCamo_M4A1: M4A1
	{
		scope = 2;
		displayName = "KiwiCamo M4A1";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_M4A1_co.paa"
		};
	};
};
