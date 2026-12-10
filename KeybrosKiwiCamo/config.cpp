// Made with DevilZ DayZ Retexture Tool - The Devils Wish
// Mod pack: 19 retextured DayZ items
//
// Keybro edits on top of Harri's DevilZ export:
// - itemsCargoSize[] bumped on every class that already has cargo (see comments).
// - KiwiCamo_Pouches can attach into VestHolster (second pouch set), same pattern
//   as KeybrosPlateCarrierSlots — so this pack does not need that separate PBO.
// - Tortilla bag: pouches OR First Aid Kit on vanilla Tool slot "Backpack_1"
//   (bag already has that proxy — no new CfgSlots).
//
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
	class Clothing;
	class Container_Base;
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
	// PlateCarrierPouches + FirstAidKit redefined with bodies further down (Backpack_1).

	// Helmet / mask / gloves / boots / hood / gas mask / ghillie: vanilla has no
	// itemsCargoSize (attachments only or none) — left alone so we don't invent cargo.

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
		// Vanilla TortillaBag ~7x8 (56). Bump ~1.6x — Harri: tune freely.
		itemsCargoSize[] = {9, 10};
		// Attachments (vanilla Tortilla already has these proxies — do not wipe with =):
		//   Chemlight, WalkieTalkie, Backpack_1 (Tool), NBCBag
		// Pouches + FirstAidKit reuse "Backpack_1" (see PlateCarrierPouches / FirstAidKit
		// below). Trade-off: Tool slot holds ONE of tool / pouches / First Aid Kit.
		// Harri: to use a different existing slot, change Backpack_1 there (e.g. NBCBag).
		// No attachments[] change needed — Backpack_1 is already on the parent.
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
		// Vanilla CargoPants ~5x4 (20). Bump ~2x — Harri: tune freely.
		itemsCargoSize[] = {7, 6};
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
		// Vanilla HuntingJacket ~6x4 (24). Bump 2x — Harri: tune freely.
		itemsCargoSize[] = {8, 6};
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
		// Vanilla plate carrier has no own cargo (storage is on pouches).
		// VestPouch + VestHolster already inherited from PlateCarrierVest —
		// second pouch set works once KiwiCamo_Pouches lists VestHolster below.
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiCamo\data\KiwiCamo_Plate_Carrier_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Plate_Carrier_co.paa",
			"KeybrosKiwiCamo\data\KiwiCamo_Plate_Carrier_co.paa"
		};
	};
	// -------------------------------------------------------------------------
	// TORTILLA TOOL SLOT — pouches OR First Aid Kit (reuse Backpack_1 proxy)
	// Applies to all PlateCarrierPouches colour variants + vanilla FirstAidKit.
	// Side effect: those items can also sit in Backpack_1 on other bags that
	// already have that slot. Harri: drop Backpack_1 from either block to undo.
	// -------------------------------------------------------------------------
	class PlateCarrierPouches: Clothing
	{
		inventorySlot[] +=
		{
			"Backpack_1"		// Tortilla / backpack Tool slot (ghost: tools)
		};
	};
	class FirstAidKit: Container_Base
	{
		inventorySlot[] +=
		{
			"Backpack_1"		// same Tool slot — alternate to pouches
		};
	};

	class KiwiCamo_Pouches: PlateCarrierPouches_Winter
	{
		scope = 2;
		displayName = "KiwiCamo Pouches";
		// Vanilla pouches ~5x3 (15). Bump ~2.3x per pouch set — Harri: tune freely.
		itemsCargoSize[] = {7, 5};
		// VestHolster = second set on plate carrier (see KeybrosPlateCarrierSlots).
		// Backpack_1 also listed here so this camo class stays clear if the parent
		// override above is removed. Inherited VestPouch stays via +=.
		inventorySlot[] +=
		{
			"VestHolster",
			"Backpack_1"
		};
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
		// Vanilla TacticalShirt ~6x4 (24). Bump 2x — Harri: tune freely.
		itemsCargoSize[] = {8, 6};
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
		// Vanilla TShirt ~3x3 (9). Bump ~2.2x — Harri: tune (KeybroGaming tee uses 8x10).
		itemsCargoSize[] = {5, 4};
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
		// Vanilla Hoodie ~5x3 (15). Bump ~2.3x — Harri: tune freely.
		itemsCargoSize[] = {7, 5};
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
		// Vanilla NBC jacket ~4x3 (12). Bump 2.5x — Harri: tune freely.
		itemsCargoSize[] = {6, 5};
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
		// Vanilla NBC pants ~4x3 (12). Bump 2.5x — Harri: tune freely.
		itemsCargoSize[] = {6, 5};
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
