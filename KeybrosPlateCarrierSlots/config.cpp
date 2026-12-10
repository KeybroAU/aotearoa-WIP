// =============================================================================
// KeybrosPlateCarrierSlots — second pouch set on plate carriers (Holster slot)
// =============================================================================
// Standalone addon. Pack as its own PBO (@KeybrosPlateCarrierSlots). Do NOT fold
// this into KeybrosKiwiClothing / kiwide — Harri edits this file freely.
//
// What it does
// ------------
// Vanilla plate carriers already expose:
//   VestPouch   → PlateCarrierPouches (first pouch set)
//   VestHolster → PlateCarrierHolster (pistol holster)
//
// This mod lets PlateCarrierPouches ALSO attach into VestHolster, so a second
// pouch set can use the Holster slot / proxy. No P3D work required.
// Trade-off: VestHolster can hold either a holster OR a second pouch set.
//
// Inheritance
// -----------
// Overriding the vanilla bases is enough. Keybro reskins that only set textures
// inherit the slots:
//   PlateCarrierVest_kiwicamo  (KeybrosKiwiClothing)
//   PlateCarrierVest_kiwide    (kiwide)
// Same for PlateCarrierPouches colour variants (Black / Camo / Green / …).
//
// Edit tips (Harri)
// -----------------
// - Slot name strings must match everywhere (attachments / inventorySlot /
//   CfgSlots name=). Vanilla Holster slot string is "VestHolster".
// - Always use += so other mods can still append slots. Never = on attachments.
// - Optional dedicated extra slot (keep Holster free for pistols): see the
//   commented VestPouch2 block near the bottom.
// =============================================================================

class CfgPatches
{
	class KeybrosPlateCarrierSlots
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		// Load after vanilla vest configs. No hard dependency on Keybros clothing
		// packs — those children inherit from PlateCarrierVest / PlateCarrierPouches.
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Vests"
		};
	};
};

class CfgVehicles
{
	// Parents first (empty forward declarations), then the class we override.
	class Clothing;
	class PlateCarrierVest;		// host already has VestHolster — no attachments[] change

	// -------------------------------------------------------------------------
	// ATTACHABLE — pouches may go into VestHolster (second pouch set)
	// -------------------------------------------------------------------------
	class PlateCarrierPouches: Clothing
	{
		inventorySlot[] +=
		{
			"VestHolster"		// Harri: change/add slot names here if needed
		};
	};

	// Optional — if you add VestPouch2 (see CfgSlots below), also append it on
	// the host vest. Do NOT += "VestHolster" on the vest (already present).
	// class PlateCarrierVest: Clothing
	// {
	// 	attachments[] +=
	// 	{
	// 		"VestPouch2"
	// 	};
	// };

	// Optional — only if a Keybro pack ever REDFINES attachments[] with =
	// (wiping Holster). Current kiwicamo / kiwide packs only set textures.
	// class PlateCarrierVest_kiwicamo: PlateCarrierVest
	// {
	// 	attachments[] += { "VestHolster" };
	// };
	// class PlateCarrierVest_kiwide: PlateCarrierVest
	// {
	// 	attachments[] += { "VestHolster" };
	// };
};

// =============================================================================
// OPTIONAL — dedicated second pouch slot (keep VestHolster for pistol holster)
// Uncomment this block, uncomment PlateCarrierVest attachments[] += above, and
// add "VestPouch2" to PlateCarrierPouches inventorySlot[] (alongside or instead
// of VestHolster). Rename VestPouch2 everywhere if you want a different slot id.
// 3D on-character look for a brand-new slot needs a proxy in the vest P3D;
// Holster reuse above does not.
// =============================================================================
// class CfgSlots
// {
// 	class Slot_VestPouch2
// 	{
// 		name = "VestPouch2";
// 		displayName = "Extra Pouches";
// 		ghostIcon = "set:dayz_inventory image:vestpouches";
// 	};
// };
