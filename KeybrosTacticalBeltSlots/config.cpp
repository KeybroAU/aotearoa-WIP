// =============================================================================
// KeybrosTacticalBeltSlots — standalone addon (own PBO, edit freely)
//
// Goal: First Aid Kit can attach onto a Tactical Belt in EITHER:
//   - knife sheath spot  → slot name "Belt_Back"  (ghost icon: knifeholster)
//   - canteen spot       → slot name "Belt_Left"  (ghost icon: canteen)
//
// Vanilla facts (Harri — change names here if your pack differs):
//   Tactical Belt classname = MilitaryBelt   (DZ_Characters_Belts)
//   First Aid Kit classname = FirstAidKit    (DZ_Gear_Containers)
//   Sheath items use inventorySlot "Belt_Back"; Canteen uses "Belt_Left".
//   MilitaryBelt already declares attachments Belt_Back / Belt_Right / Belt_Left
//   and existing proxies (belt_back_proxy / belt_left_proxy). We reuse those —
//   no new CfgSlots. Only FirstAidKit needs inventorySlot[] +=.
//
// Sibling plate-carrier pouch work stays in its own addon. Do not fold this
// into KeybrosKiwiClothing.
// =============================================================================

class CfgPatches
{
	class KeybrosTacticalBeltSlots
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		// Load AFTER vanilla belt + container definitions.
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Characters",
			"DZ_Characters_Belts",
			"DZ_Gear_Containers"
		};
	};
};

class CfgVehicles
{
	// --- forward-declare parents (empty; parents first) ---
	class Clothing_Base;
	class Clothing: Clothing_Base {};
	class Container_Base;

	// -------------------------------------------------------------------------
	// HOST: Tactical Belt (vanilla classname MilitaryBelt)
	// Vanilla already has Belt_Back + Belt_Left — do not += them again (duplicate
	// ghost icons). Uncomment the attachments[] block ONLY if your belt class
	// is missing those slots, or change the class name for a Keybro retexture.
	// Always use += , never =  ( = wipes holster / other vanilla slots ).
	// -------------------------------------------------------------------------
	class MilitaryBelt: Clothing
	{
		// attachments[] +=
		// {
		// 	"Belt_Back",	// knife sheath / "KnifeHolster" ghost
		// 	"Belt_Left"		// canteen
		// };
	};

	// -------------------------------------------------------------------------
	// ATTACHABLE: First Aid Kit — may sit in sheath OR canteen slot
	// Edit inventorySlot names if you rename slots, or add more kit classes.
	// -------------------------------------------------------------------------
	class FirstAidKit: Container_Base
	{
		inventorySlot[] +=
		{
			"Belt_Back",	// sheath spot
			"Belt_Left"		// canteen spot
		};
	};
};
