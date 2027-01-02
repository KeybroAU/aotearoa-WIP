// KeybrosKiwiQOL -- Deployable Kiwi & Aussie Camp, Tradie & Rural 3D QOL Mod
// Pure ASCII, zero duplicate classes/slots/proxies.

class CfgPatches
{
	class KeybrosKiwiQOL_Gear
	{
		units[] =
		{
			"Keybro_BushBilly",
			"Keybro_ChillyBin_Blue",
			"Keybro_ChillyBin_Red",
			"Keybro_ChillyBin_Olive",
			"Keybro_HardwareCrate_Green",
			"Keybro_HardwareCrate_Orange",
			"Keybro_HardwareCrate_Steel",
			"Keybro_ServoPieWarmer",
			"Keybro_GasBBQ_Black",
			"Keybro_GasBBQ_Red",
			"Keybro_RainwaterTank_Galv",
			"Keybro_RainwaterTank_HeritageGreen",
			"Keybro_RainwaterTank_Kit_Galv",
			"Keybro_RainwaterTank_Kit_HeritageGreen",
			"Keybro_SolarCharger",
			"Keybro_SiteWorklight_Keybrobi",
			"Keybro_LithiumBattery9V",
			"Keybro_CarFridge",
			"Keybro_JumpLeads",
			"Keybro_FuelSiphon",
			"Keybro_SpareWheel",
			"Keybro_WaterFilter",
			"Keybro_Wheelbarrow",
			"Keybro_TackleBox",
			"Keybro_CrayPot",
			"Keybro_GameBag",
			"Keybro_MeatSmoker",
			"Keybro_GunRodRack",
			"Keybro_GambrelRail",
			"Keybro_JaffleIron",
			"Keybro_MilkCrate_Blue",
			"Keybro_MilkCrate_Red",
			"Keybro_MilkCrate_Green",
			"Keybro_UtilityBucket_Green",
			"Keybro_UtilityBucket_Keybrobi",
			"Keybro_CampOven",
			"Keybro_TradieDrybox_Yellow",
			"Keybro_TradieDrybox_Olive",
			"Keybro_CampChair_Bush",
			"Keybro_CampChair_Tradie",
			"Keybro_BushSwag_Khaki",
			"Keybro_BushSwag_Forest",
			"Keybro_BushSwag_Kit_Khaki",
			"Keybro_BushSwag_Kit_Forest",
			"Keybro_SwappaCrate",
			"Keybro_WaterJug_Red",
			"Keybro_WaterJug_Keybrobi",
			"Keybro_JobsiteRadio_Keybrobi",
			"Keybro_JobsiteRadio_TradieRed",
			"Keybro_TradieToolbox_HammerSnag",
			"Keybro_TradieToolbox_SouthernIron",
			"Keybro_CampTable",
			"Keybro_CampTable_Kit"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Scripts",
			"DZ_Radio",
			"DZ_Gear_Cooking",
			"DZ_Gear_Camping",
			"DZ_Gear_Containers",
			"DZ_Gear_Consumables",
			"DZ_Gear_Tools",
			"DZ_Gear_Food",
			"DZ_Weapons_Firearms",
			"DZ_Gear_Drinks",
			"DZ_Vehicles_Parts",
			"DZ_Weapons_Melee_Blade",
			"KeybrosKiwiKai_Food",
			"KeybrosCore"
		};
	};
};

class CfgMods
{
	class KeybrosKiwiQOL
	{
		dir = "KeybrosKiwiQOL";
		name = "Keybros Kiwi QOL";
		author = "KeybroAU";
		type = "mod";
		dependencies[] = {"Game", "World", "Mission"};
		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"KeybrosKiwiQOL/scripts/4_World"};
			};
		};
	};
};

class CfgSlots
{
	class Slot_Keybro_WrappingPaper
	{
		name="Keybro_WrappingPaper";
		displayName="Wrapping Paper";
		ghostIcon="set:dayz_inventory image:paper";
	};
	class Slot_Keybro_Tool_Hammer
	{
		name = "Keybro_Tool_Hammer";
		displayName = "Hammer";
		ghostIcon = "set:dayz_inventory image:missing";
	};
	class Slot_Keybro_Tool_Hatchet
	{
		name = "Keybro_Tool_Hatchet";
		displayName = "Hatchet";
		ghostIcon = "set:dayz_inventory image:missing";
	};
	class Slot_Keybro_Tool_Crowbar
	{
		name = "Keybro_Tool_Crowbar";
		displayName = "Crowbar";
		ghostIcon = "set:dayz_inventory image:missing";
	};
	class Slot_Keybro_Tool_HandSaw
	{
		name = "Keybro_Tool_HandSaw";
		displayName = "Hand Saw";
		ghostIcon = "set:dayz_inventory image:missing";
	};
	class Slot_Keybro_Tool_Pliers
	{
		name = "Keybro_Tool_Pliers";
		displayName = "Pliers";
		ghostIcon = "set:dayz_inventory image:missing";
	};
	class Slot_Keybro_Tool_DuctTape
	{
		name = "Keybro_Tool_DuctTape";
		displayName = "Duct Tape";
		ghostIcon = "set:dayz_inventory image:missing";
	};
	class Slot_Keybro_Tool_Nails
	{
		name = "Keybro_Tool_Nails";
		displayName = "Nails";
		ghostIcon = "set:dayz_inventory image:nails";
	};
	class Slot_Keybro_PieSlot_1
	{
		name = "Keybro_PieSlot_1";
		displayName = "Pie Shelf 1";
		ghostIcon = "set:dayz_inventory image:food";
	};
	class Slot_Keybro_PieSlot_2
	{
		name = "Keybro_PieSlot_2";
		displayName = "Pie Shelf 2";
		ghostIcon = "set:dayz_inventory image:food";
	};
	class Slot_Keybro_PieSlot_3
	{
		name = "Keybro_PieSlot_3";
		displayName = "Pie Shelf 3";
		ghostIcon = "set:dayz_inventory image:food";
	};
	class Slot_Keybro_PieSlot_4
	{
		name = "Keybro_PieSlot_4";
		displayName = "Pie Shelf 4";
		ghostIcon = "set:dayz_inventory image:food";
	};
	class Slot_Keybro_PieSlot_5
	{
		name = "Keybro_PieSlot_5";
		displayName = "Pie Shelf 5";
		ghostIcon = "set:dayz_inventory image:food";
	};
	class Slot_Keybro_PieSlot_6
	{
		name = "Keybro_PieSlot_6";
		displayName = "Pie Shelf 6";
		ghostIcon = "set:dayz_inventory image:food";
	};
	class Slot_DirectCookingD
	{
		name = "DirectCookingD";
		displayName = "$STR_CfgDirectCooking0";
		ghostIcon = "set:dayz_inventory image:directcooking";
	};
	class Slot_Keybro_CupholderCan
	{
		name = "Keybro_CupholderCan";
		displayName = "Cupholder";
		ghostIcon = "set:dayz_inventory image:missing";
	};
	class Slot_Keybro_CrateBottle_01
	{
		name = "Keybro_CrateBottle_01";
		displayName = "Swappa Bottle 1";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_02
	{
		name = "Keybro_CrateBottle_02";
		displayName = "Swappa Bottle 2";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_03
	{
		name = "Keybro_CrateBottle_03";
		displayName = "Swappa Bottle 3";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_04
	{
		name = "Keybro_CrateBottle_04";
		displayName = "Swappa Bottle 4";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_05
	{
		name = "Keybro_CrateBottle_05";
		displayName = "Swappa Bottle 5";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_06
	{
		name = "Keybro_CrateBottle_06";
		displayName = "Swappa Bottle 6";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_07
	{
		name = "Keybro_CrateBottle_07";
		displayName = "Swappa Bottle 7";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_08
	{
		name = "Keybro_CrateBottle_08";
		displayName = "Swappa Bottle 8";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_09
	{
		name = "Keybro_CrateBottle_09";
		displayName = "Swappa Bottle 9";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_10
	{
		name = "Keybro_CrateBottle_10";
		displayName = "Swappa Bottle 10";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_11
	{
		name = "Keybro_CrateBottle_11";
		displayName = "Swappa Bottle 11";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_CrateBottle_12
	{
		name = "Keybro_CrateBottle_12";
		displayName = "Swappa Bottle 12";
		ghostIcon = "set:dayz_inventory image:canteen";
	};
	class Slot_Keybro_TackleHook1 { name = "Keybro_TackleHook1"; displayName = "Hook"; ghostIcon = "set:dayz_inventory image:hook"; };
	class Slot_Keybro_TackleHook2 { name = "Keybro_TackleHook2"; displayName = "Hook"; ghostIcon = "set:dayz_inventory image:hook"; };
	class Slot_Keybro_TackleHook3 { name = "Keybro_TackleHook3"; displayName = "Hook"; ghostIcon = "set:dayz_inventory image:hook"; };
	class Slot_Keybro_TackleHook4 { name = "Keybro_TackleHook4"; displayName = "Hook"; ghostIcon = "set:dayz_inventory image:hook"; };
	class Slot_Keybro_TackleLine1 { name = "Keybro_TackleLine1"; displayName = "Line"; ghostIcon = "set:dayz_inventory image:rope"; };
	class Slot_Keybro_TackleLine2 { name = "Keybro_TackleLine2"; displayName = "Line"; ghostIcon = "set:dayz_inventory image:rope"; };
	class Slot_Keybro_TackleBait1 { name = "Keybro_TackleBait1"; displayName = "Bait"; ghostIcon = "set:dayz_inventory image:bait"; };
	class Slot_Keybro_TackleBait2 { name = "Keybro_TackleBait2"; displayName = "Bait"; ghostIcon = "set:dayz_inventory image:bait"; };
	class Slot_Keybro_RackRifle1 { name = "Keybro_RackRifle1"; displayName = "Rifle"; ghostIcon = "set:dayz_inventory image:shoulderleft"; };
	class Slot_Keybro_RackRifle2 { name = "Keybro_RackRifle2"; displayName = "Rifle"; ghostIcon = "set:dayz_inventory image:shoulderleft"; };
	class Slot_Keybro_RackRifle3 { name = "Keybro_RackRifle3"; displayName = "Rifle"; ghostIcon = "set:dayz_inventory image:shoulderleft"; };
	class Slot_Keybro_RackShotgun { name = "Keybro_RackShotgun"; displayName = "Shotgun"; ghostIcon = "set:dayz_inventory image:shoulderleft"; };
	class Slot_Keybro_RackRod1 { name = "Keybro_RackRod1"; displayName = "Fishing Rod"; ghostIcon = "set:dayz_inventory image:missing"; };
	class Slot_Keybro_RackRod2 { name = "Keybro_RackRod2"; displayName = "Fishing Rod"; ghostIcon = "set:dayz_inventory image:missing"; };
};

class CfgNonAIVehicles
{
	class ProxyAttachment;

	class Proxykeybro_pieslot_1: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_PieSlot_1";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_pieslot_1.p3d";
	};
	class Proxykeybro_pieslot_2: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_PieSlot_2";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_pieslot_2.p3d";
	};
	class Proxykeybro_pieslot_3: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_PieSlot_3";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_pieslot_3.p3d";
	};
	class Proxykeybro_pieslot_4: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_PieSlot_4";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_pieslot_4.p3d";
	};
	class Proxykeybro_pieslot_5: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_PieSlot_5";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_pieslot_5.p3d";
	};
	class Proxykeybro_pieslot_6: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_PieSlot_6";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_pieslot_6.p3d";
	};
	class Proxykeybro_bbqgrill_1: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "DirectCookingA";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_bbqgrill_1.p3d";
	};
	class Proxykeybro_bbqgrill_2: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "DirectCookingB";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_bbqgrill_2.p3d";
	};
	class Proxykeybro_bbqgrill_3: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "DirectCookingC";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_bbqgrill_3.p3d";
	};
	class Proxykeybro_bbqgrill_4: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "DirectCookingD";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_bbqgrill_4.p3d";
	};
	class Proxykeybro_bbqgascanister: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "GasCanister";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_bbqgascanister.p3d";
	};
	class Proxykeybro_cupholdercan: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CupholderCan";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cupholdercan.p3d";
	};
	class Proxykeybro_cratebottle_01: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_01";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_01.p3d";
	};
	class Proxykeybro_cratebottle_02: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_02";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_02.p3d";
	};
	class Proxykeybro_cratebottle_03: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_03";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_03.p3d";
	};
	class Proxykeybro_cratebottle_04: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_04";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_04.p3d";
	};
	class Proxykeybro_cratebottle_05: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_05";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_05.p3d";
	};
	class Proxykeybro_cratebottle_06: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_06";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_06.p3d";
	};
	class Proxykeybro_cratebottle_07: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_07";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_07.p3d";
	};
	class Proxykeybro_cratebottle_08: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_08";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_08.p3d";
	};
	class Proxykeybro_cratebottle_09: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_09";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_09.p3d";
	};
	class Proxykeybro_cratebottle_10: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_10";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_10.p3d";
	};
	class Proxykeybro_cratebottle_11: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_11";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_11.p3d";
	};
	class Proxykeybro_cratebottle_12: ProxyAttachment
	{
		scope = 2;
		inventorySlot = "Keybro_CrateBottle_12";
		model = "\KeybrosKiwiQOL\data\proxies\keybro_cratebottle_12.p3d";
	};
};

class CfgVehicles
{
	class Inventory_Base;
	class Battery9V;
	class Pot;
	class Container_Base;
	class Box_Base;
	class Edible_Base;
	class Bottle_Base;
	class BaseRadio;

	class Paper: Inventory_Base
	{
		inventorySlot[]+=
		{
			"Keybro_WrappingPaper"
		};
	};
	class Keybro_BushBilly: Pot
	{
		scope=2;
		displayName="Bush Billy";
		descriptionShort="A classic 2-litre stainless steel Kiwi bush billy with a rolled rim, snug domed lid, and riveted wire bail handle. Hang it over a campfire tripod or camp stove to boil water, brew billy tea, or craft beer-battered fish and chips.";
		model="KeybrosKiwiQOL\data\bush_billy.p3d";
		weight=520;
		itemSize[]={3,3};
		itemsCargoSize[]={5,4};
		attachments[]=
		{
			"Keybro_WrappingPaper"
		};
		canBeDigged=0;
		allowOwnedCargoManipulation=1;
		varLiquidTypeInit=512;
		liquidContainerType="1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256 + 512 + 1024 + 2048 + 4096 + 8192 + 16384 + 32768 + 65536 - (1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256) - 32768";
		destroyOnEmpty=0;
		varQuantityDestroyOnMin=0;
		varQuantityInit=0;
		varQuantityMin=0;
		varQuantityMax=2000;
		varTemperatureMax=200;
		temperaturePerQuantityWeight=6;
		inventorySlot[]=
		{
			"CookingEquipment",
			"DirectCookingA",
			"DirectCookingB",
			"DirectCookingC"
		};
		hiddenSelections[]={"zbytek"};
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiQOL\data\bush_billy_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiQOL\data\bush_billy.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=240;
					healthLevels[]=
					{
						{1.0,{"KeybrosKiwiQOL\data\bush_billy.rvmat"}},
						{0.7,{"KeybrosKiwiQOL\data\bush_billy.rvmat"}},
						{0.5,{"KeybrosKiwiQOL\data\bush_billy_damage.rvmat"}},
						{0.3,{"KeybrosKiwiQOL\data\bush_billy_damage.rvmat"}},
						{0.0,{"KeybrosKiwiQOL\data\bush_billy_destruct.rvmat"}}
					};
				};
			};
		};
		soundImpactType="metal";
	};
	class Keybro_ChillyBin_Base: Container_Base
	{
		scope = 0;
		displayName = "Chilly Bin (30L)";
		descriptionShort = "Rugged rotomoulded 30L insulated chilly bin with rubber T-latches and hinged lid. Slows food decay 5x when closed.";
		model = "KeybrosKiwiQOL\data\chilly_bin_30l.p3d";
		weight = 4200;
		itemSize[] = {5, 4};
		itemsCargoSize[] = {6, 5};
		itemBehaviour = 2;
		canBeDigged = 0;
		allowOwnedCargoManipulation = 1;
		heavyItem = 0;
		physLayer = "item_large";
		rotationFlags = 2;
		absorbency = 0.0;
		varWetMax = 0.249;
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\chilly_bin.rvmat"
		};
		class Cargo
		{
			itemsCargoSize[] = {6, 5};
			openable = 1;
			allowOwnedCargoManipulation = 1;
		};
		class AnimationSources
		{
			class LidOpen
			{
				source = "user";
				animPeriod = 0.6;
				initPhase = 0;
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 350;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\chilly_bin.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\chilly_bin.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\chilly_bin_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\chilly_bin_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\chilly_bin_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.4; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.35; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.6; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
		soundImpactType = "plastic";
	};
	class Keybro_ChillyBin_Blue: Keybro_ChillyBin_Base
	{
		scope = 2;
		displayName = "Southern Chill 30L Chilly Bin (Blue)";
		descriptionShort = "Classic coastal blue 30L rotomoulded chilly bin with ribbed off-white lid, rubber T-latches, and drain plug. Keeps meat, fish, and kai fresh 5x longer when closed.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\chilly_bin_blue_co.paa"
		};
	};
	class Keybro_ChillyBin_Red: Keybro_ChillyBin_Base
	{
		scope = 2;
		displayName = "Kiwi Chilly 30L Camp Cooler (Red)";
		descriptionShort = "Retro crimson red 30L camp chilly bin built for bach weekends and backcountry trips. Keeps perishable food fresh 5x longer with the lid latched.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\chilly_bin_red_co.paa"
		};
	};
	class Keybro_ChillyBin_Olive: Keybro_ChillyBin_Base
	{
		scope = 2;
		displayName = "Bush Box 30L Chilly Bin (Olive)";
		descriptionShort = "Weathered bush-olive and tan 30L hunting chilly bin. Fits in a ute trunk and slows meat and fish spoilage 5x when latched.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\chilly_bin_olive_co.paa"
		};
	};
	class Keybro_HardwareCrate_Base: Container_Base
	{
		scope = 0;
		displayName = "Heavy-Duty Hardware Crate";
		descriptionShort = "Stackable heavy-duty site crate with reinforced ribs, steel corner brackets, 100-slot cargo bay, and dedicated base-building tool slots.";
		model = "KeybrosKiwiQOL\data\hardware_crate.p3d";
		weight = 8500;
		itemSize[] = {6, 5};
		itemsCargoSize[] = {10, 10};
		itemBehaviour = 2;
		canBeDigged = 0;
		allowOwnedCargoManipulation = 1;
		heavyItem = 1;
		physLayer = "item_large";
		rotationFlags = 2;
		absorbency = 0.0;
		varWetMax = 0.249;
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\hardware_crate.rvmat"
		};
		attachments[] =
		{
			"Keybro_Tool_Hammer",
			"Keybro_Tool_Hatchet",
			"Keybro_Tool_Crowbar",
			"Keybro_Tool_HandSaw",
			"Keybro_Tool_Pliers",
			"Keybro_Tool_DuctTape",
			"Keybro_Tool_Nails"
		};
		class GUIInventoryAttachmentsProps
		{
			class Keybro_BaseTools
			{
				name = "Base Building Tools";
				description = "Dedicated quick-access tool slots for base construction and repairs.";
				attachmentSlots[] =
				{
					"Keybro_Tool_Hammer",
					"Keybro_Tool_Hatchet",
					"Keybro_Tool_Crowbar",
					"Keybro_Tool_HandSaw",
					"Keybro_Tool_Pliers",
					"Keybro_Tool_DuctTape",
					"Keybro_Tool_Nails"
				};
				icon = "set:dayz_inventory image:cat_common_cargo";
			};
		};
		class Cargo
		{
			itemsCargoSize[] = {10, 10};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 650;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\hardware_crate.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\hardware_crate.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\hardware_crate_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\hardware_crate_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\hardware_crate_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.25; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.20; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.45; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
		soundImpactType = "metal";
	};
	class Keybro_HardwareCrate_Green: Keybro_HardwareCrate_Base
	{
		scope = 2;
		displayName = "Hammer & Snag Heavy-Duty Crate (Green)";
		descriptionShort = "Dark hardware-green tradie site crate with steel corner guards, 10x10 cargo bay, and dedicated slots for base-building tools and nails.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\hardware_crate_green_co.paa"
		};
	};
	class Keybro_HardwareCrate_Orange: Keybro_HardwareCrate_Base
	{
		scope = 2;
		displayName = "Mighty Shed Site Crate (Orange)";
		descriptionShort = "High-visibility site-orange and matte-black stackable crate with steel corner reinforcements, 10x10 storage, and organised tool slots.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\hardware_crate_orange_co.paa"
		};
	};
	class Keybro_HardwareCrate_Steel: Keybro_HardwareCrate_Base
	{
		scope = 2;
		displayName = "Rural Supplies Galvanised Tool Box (Steel)";
		descriptionShort = "Weathered galvanised farm-shed steel tool chest with heavy snap latches, 10x10 cargo capacity, and dedicated base-building tool slots.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\hardware_crate_steel_co.paa"
		};
	};
	class Hammer: Inventory_Base
	{
		inventorySlot[] += {"Keybro_Tool_Hammer"};
	};
	class Hatchet: Inventory_Base
	{
		inventorySlot[] += {"Keybro_Tool_Hatchet"};
	};
	class Crowbar: Inventory_Base
	{
		inventorySlot[] += {"Keybro_Tool_Crowbar"};
	};
	class HandSaw: Inventory_Base
	{
		inventorySlot[] += {"Keybro_Tool_HandSaw"};
	};
	class Pliers: Inventory_Base
	{
		inventorySlot[] += {"Keybro_Tool_Pliers"};
	};
	class DuctTape: Inventory_Base
	{
		inventorySlot[] += {"Keybro_Tool_DuctTape"};
	};
	class NailBox: Box_Base
	{
		inventorySlot[] += {"Keybro_Tool_Nails"};
	};
	class Nail: Inventory_Base
	{
		inventorySlot[] += {"Keybro_Tool_Nails"};
	};
	class Keybro_WrappedFood_Base: Edible_Base
	{
		inventorySlot[] +=
		{
			"Keybro_PieSlot_1",
			"Keybro_PieSlot_2",
			"Keybro_PieSlot_3",
			"Keybro_PieSlot_4",
			"Keybro_PieSlot_5",
			"Keybro_PieSlot_6",
			"DirectCookingD"
		};
	};
	class Keybro_UnwrappedPastry_Base: Edible_Base
	{
		inventorySlot[] +=
		{
			"Keybro_PieSlot_1",
			"Keybro_PieSlot_2",
			"Keybro_PieSlot_3",
			"Keybro_PieSlot_4",
			"Keybro_PieSlot_5",
			"Keybro_PieSlot_6",
			"DirectCookingD"
		};
	};
	class SteakMeat: Edible_Base
	{
		inventorySlot[] += {"DirectCookingD"};
	};
	class Keybro_ServoPieWarmer: Inventory_Base
	{
		scope = 2;
		displayName = "Servo Pie Warmer";
		descriptionShort = "Classic stainless-steel dairy and servo countertop pie warmer with backlit marquee and sliding glass doors. Plugs into a generator, cable reel, or 12V car battery to bake pies and hold them piping hot at 65 C without burning.";
		model = "\KeybrosKiwiQOL\data\servo_pie_warmer.p3d";
		rotationFlags = 2;
		weight = 14000;
		itemSize[] = {6, 5};
		itemBehaviour = 0;
		physLayer = "item_large";
		heavyItem = 1;
		slopeTolerance = 0.25;
		yawPitchRollLimit[] = {15, 15, 15};
		hiddenSelections[] = {"camoGround", "glass"};
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\textures\servo_pie_warmer_co.paa",
			"KeybrosKiwiQOL\data\textures\servo_pie_warmer_glass_ca.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\servo_pie_warmer.rvmat",
			"KeybrosKiwiQOL\data\servo_pie_warmer_glass.rvmat"
		};
		attachments[] =
		{
			"CarBattery",
			"Keybro_PieSlot_1",
			"Keybro_PieSlot_2",
			"Keybro_PieSlot_3",
			"Keybro_PieSlot_4",
			"Keybro_PieSlot_5",
			"Keybro_PieSlot_6"
		};
		class GUIInventoryAttachmentsProps
		{
			class PowerSupply
			{
				name = "12V Power Supply";
				description = "Attach a Car Battery or plug into a Power Generator / Cable Reel.";
				attachmentSlots[] = {"CarBattery"};
				icon = "set:dayz_inventory image:carbattery";
			};
			class PieRacks
			{
				name = "Warming Racks";
				description = "Holds up to 6 pies or sausage rolls warm at 65 C without burning.";
				attachmentSlots[] =
				{
					"Keybro_PieSlot_1",
					"Keybro_PieSlot_2",
					"Keybro_PieSlot_3",
					"Keybro_PieSlot_4",
					"Keybro_PieSlot_5",
					"Keybro_PieSlot_6"
				};
				icon = "set:dayz_inventory image:food";
			};
		};
		class EnergyManager
		{
			hasIcon = 1;
			autoSwitchOffWhenInCargo = 1;
			energyUsagePerSecond = 0.015;
			plugType = 2;
			attachmentAction = 1;
			cordTextureFile = "DZ\gear\camping\Data\plug_black_CO.paa";
			cordLength = 6;
			compatiblePlugTypes[] = {2, 6};
			updateInterval = 5;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 250;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\servo_pie_warmer.rvmat", "KeybrosKiwiQOL\data\servo_pie_warmer_glass.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\servo_pie_warmer.rvmat", "KeybrosKiwiQOL\data\servo_pie_warmer_glass.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\servo_pie_warmer.rvmat", "KeybrosKiwiQOL\data\servo_pie_warmer_glass.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\servo_pie_warmer.rvmat", "KeybrosKiwiQOL\data\servo_pie_warmer_glass.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\servo_pie_warmer.rvmat", "KeybrosKiwiQOL\data\servo_pie_warmer_glass.rvmat"}}
					};
				};
			};
		};
		class AnimEvents
		{
			class SoundWeapon
			{
				class pickUpItem
				{
					soundSet = "pickUpPot_SoundSet";
					id = 797;
				};
				class drop
				{
					soundset = "drop_pot_SoundSet";
					id = 898;
				};
			};
		};
	};
	class Keybro_GasBBQ_ColorBase: Inventory_Base
	{
		scope = 0;
		displayName = "Portable Gas BBQ";
		descriptionShort = "Hooded 2-burner portable cast-aluminium camp BBQ with slotted cast-iron grill grates and fold-out prep trays. Runs off a Large or Small Gas Canister to cook up to 4 meats, snags, or pies cleanly without a campfire smoke column.";
		model = "\KeybrosKiwiQOL\data\portable_gas_bbq.p3d";
		rotationFlags = 2;
		weight = 11500;
		itemSize[] = {6, 4};
		itemBehaviour = 0;
		physLayer = "item_large";
		heavyItem = 1;
		slopeTolerance = 0.25;
		yawPitchRollLimit[] = {15, 15, 15};
		hiddenSelections[] = {"camoGround", "lid"};
		attachments[] =
		{
			"GasCanister",
			"DirectCookingA",
			"DirectCookingB",
			"DirectCookingC",
			"DirectCookingD"
		};
		class GUIInventoryAttachmentsProps
		{
			class Fuel
			{
				name = "Gas Fuel";
				description = "Attach a Large or Small Gas Canister.";
				attachmentSlots[] = {"GasCanister"};
				icon = "set:dayz_inventory image:gascanister";
			};
			class GrillGrate
			{
				name = "Cast-Iron Grill";
				description = "Cooks up to 4 cuts of meat, snags, or pies at once.";
				attachmentSlots[] =
				{
					"DirectCookingA",
					"DirectCookingB",
					"DirectCookingC",
					"DirectCookingD"
				};
				icon = "set:dayz_inventory image:directcooking";
			};
		};
		class EnergyManager
		{
			hasIcon = 1;
			switchOnAtSpawn = 0;
			autoSwitchOff = 1;
			autoSwitchOffWhenInCargo = 1;
			energyStorageID = 0;
			energyUsagePerSecond = 0.012;
			energyAtSpawn = 0;
			powerSocketsCount = 0;
			plugType = 7;
			attachmentAction = 1;
			updateInterval = 3;
		};
		class AnimationSources
		{
			class LidOpen
			{
				source = "user";
				animPeriod = 0.65;
				initPhase = 0;
			};
		};
		class AnimEvents
		{
			class SoundWeapon
			{
				class pickUpItem
				{
					soundSet = "pickUpPot_SoundSet";
					id = 797;
				};
				class drop
				{
					soundset = "drop_pot_SoundSet";
					id = 898;
				};
			};
		};
	};
	class Keybro_GasBBQ_Black: Keybro_GasBBQ_ColorBase
	{
		scope = 2;
		displayName = "Portable Gas BBQ (Sizzler 200 Black)";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\textures\portable_gas_bbq_black_co.paa",
			"KeybrosKiwiQOL\data\textures\portable_gas_bbq_black_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat",
			"KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 280;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_black.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_GasBBQ_Red: Keybro_GasBBQ_ColorBase
	{
		scope = 2;
		displayName = "Portable Gas BBQ (Barbie Mate Red)";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\textures\portable_gas_bbq_red_co.paa",
			"KeybrosKiwiQOL\data\textures\portable_gas_bbq_red_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat",
			"KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 280;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat", "KeybrosKiwiQOL\data\portable_gas_bbq_red.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_RainwaterTank: Container_Base
	{
		scope = 0;
		displayName = "Corrugated Rainwater Tank";
		descriptionShort = "A rural corrugated-iron farm rainwater tank on a weathered timber stand. Collects clean potable rainwater outdoors during rain (50L capacity).";
		model = "KeybrosKiwiQOL\data\rainwater_tank.p3d";
		rotationFlags = 2;
		overrideDrawArea = "8.0";
		forceFarBubble = "true";
		slopeTolerance = 0.25;
		yawPitchRollLimit[] = {12, 12, 12};
		destroyOnEmpty = 0;
		varQuantityDestroyOnMin = 0;
		quantityBar = 1;
		varQuantityInit = 0;
		varQuantityMin = 0;
		varQuantityMax = 50000;
		varLiquidTypeInit = 512; // LIQUID_WATER
		liquidContainerType = "1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256 + 512 + 1024 + 2048 + 4096 + 8192 + 16384 + 32768 + 65536 - (1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256) - 32768";
		weight = 65000;
		itemSize[] = {10, 15};
		itemBehaviour = 0;
		physLayer = "item_large";
		allowOwnedCargoManipulation = 0;
		canBeDigged = 0;
		heavyItem = 1;
		soundImpactType = "metal";
		hiddenSelections[] = {"zbytek"};
		itemsCargoSize[] = {0, 0};
		class Cargo
		{
			itemsCargoSize[] = {0, 0};
			openable = 0;
			allowOwnedCargoManipulation = 0;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 1200;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\rainwater_tank_galv.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\rainwater_tank_galv.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\rainwater_tank_galv_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\rainwater_tank_galv_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\rainwater_tank_galv_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.25; };
				};
				class Melee
				{
					class Health { damage = 0.20; };
				};
				class FragGrenade
				{
					class Health { damage = 1.5; };
					class Blood { damage = 0; };
					class Shock { damage = 0; };
				};
			};
		};
	};
	class Keybro_RainwaterTank_Galv: Keybro_RainwaterTank
	{
		scope = 2;
		displayName = "Galvanised Rainwater Tank";
		descriptionShort = "Classic rural NZ/AU corrugated galvanised-iron rainwater tank on a weathered timber stand. Collects up to 50L of clean potable rainwater when placed outdoors.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\rainwater_tank_galv_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\rainwater_tank_galv.rvmat"
		};
	};
	class Keybro_RainwaterTank_HeritageGreen: Keybro_RainwaterTank
	{
		scope = 2;
		displayName = "Heritage Green Rainwater Tank";
		descriptionShort = "Weathered bush-green corrugated steel rainwater tank on a sturdy timber stand. Collects up to 50L of clean potable rainwater when placed outdoors.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\rainwater_tank_green_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\rainwater_tank_green.rvmat"
		};
		class DamageSystem: DamageSystem
		{
			class GlobalHealth: GlobalHealth
			{
				class Health: Health
				{
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\rainwater_tank_green.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\rainwater_tank_green.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\rainwater_tank_green_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\rainwater_tank_green_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\rainwater_tank_green_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_RainwaterTank_Kit: Inventory_Base
	{
		scope = 0;
		displayName = "Rainwater Tank Kit";
		descriptionShort = "Strapped bundle of corrugated iron sheets, timber stand slats, and a brass bib-cock tap. Deploy outdoors to build a 50L rainwater collector.";
		model = "KeybrosKiwiQOL\data\rainwater_tank_kit.p3d";
		rotationFlags = 2;
		weight = 12000;
		itemSize[] = {6, 4};
		itemBehaviour = 2;
		physLayer = "item_small";
		soundImpactType = "metal";
		hiddenSelections[] = {"zbytek"};
		hologramMaterial = "rainwater_tank_galv";
		hologramMaterialPath = "KeybrosKiwiQOL\data";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 300;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\rainwater_tank_galv.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\rainwater_tank_galv.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\rainwater_tank_galv_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\rainwater_tank_galv_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\rainwater_tank_galv_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_RainwaterTank_Kit_Galv: Keybro_RainwaterTank_Kit
	{
		scope = 2;
		displayName = "Galvanised Rainwater Tank Kit";
		descriptionShort = "Folded corrugated galvanised-iron sheets, timber stand slats, and a brass tap bundled for carry. Deploy outdoors to collect clean rainwater (50L).";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\rainwater_tank_galv_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\rainwater_tank_galv.rvmat"
		};
	};
	class Keybro_RainwaterTank_Kit_HeritageGreen: Keybro_RainwaterTank_Kit
	{
		scope = 2;
		displayName = "Heritage Green Rainwater Tank Kit";
		descriptionShort = "Folded heritage bush-green corrugated sheets, timber stand slats, and a brass tap bundled for carry. Deploy outdoors to collect clean rainwater (50L).";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\rainwater_tank_green_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\rainwater_tank_green.rvmat"
		};
		class DamageSystem: DamageSystem
		{
			class GlobalHealth: GlobalHealth
			{
				class Health: Health
				{
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\rainwater_tank_green.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\rainwater_tank_green.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\rainwater_tank_green_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\rainwater_tank_green_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\rainwater_tank_green_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_SolarCharger: Inventory_Base
	{
		scope = 2;
		displayName = "Keybrobi 12V Solar Battery Charger";
		descriptionShort = "Rugged lime-green tradie 4WD solar battery charger box with a fold-out monocrystalline panel lid, digital voltmeter, and jumper leads. Place outdoors in daylight to recharge attached Car, Truck, and 9V batteries.";
		model = "KeybrosKiwiQOL\data\solar_charger_box.p3d";
		rotationFlags = 2;
		weight = 7500;
		itemSize[] = {4, 3};
		itemBehaviour = 2;
		slopeTolerance = 0.35;
		yawPitchRollLimit[] = {25, 25, 25};
		physLayer = "item_small";
		soundImpactType = "plastic";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\solar_charger_box_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\solar_charger_box.rvmat"
		};
		attachments[] =
		{
			"CarBattery",
			"TruckBattery",
			"BatteryD"
		};
		class GUIInventoryAttachmentsProps
		{
			class ChargingBays
			{
				name = "Solar Charging Bays";
				description = "";
				attachmentSlots[] =
				{
					"CarBattery",
					"TruckBattery",
					"BatteryD"
				};
				icon = "set:dayz_inventory image:electricity";
			};
		};
		class AnimationSources
		{
			class solar_lid
			{
				source = "user";
				animPeriod = 0.8;
				initPhase = 0;
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 250;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\solar_charger_box.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\solar_charger_box.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\solar_charger_box_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\solar_charger_box_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\solar_charger_box_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.5; };
				};
				class Melee
				{
					class Health { damage = 0.4; };
				};
			};
		};
	};
	class Keybro_SiteWorklight_Base: Inventory_Base
	{
		scope = 0;
		displayName = "18V LED Site Worklight";
		descriptionShort = "Rugged jobsite LED floodlight with tubular roll-cage stand, protective wire lens guard, and rear cooling fins. Runs off an attached 9V Battery, Car Battery, or plugged into a Power Generator / Cable Reel.";
		model = "KeybrosKiwiQOL\data\site_worklight.p3d";
		rotationFlags = 2;
		weight = 3800;
		itemSize[] = {3, 4};
		itemBehaviour = 2;
		slopeTolerance = 0.35;
		yawPitchRollLimit[] = {25, 25, 25};
		physLayer = "item_small";
		soundImpactType = "plastic";
		hiddenSelections[] =
		{
			"camoGround",
			"glass"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\site_worklight_co.paa",
			"KeybrosKiwiQOL\data\site_worklight_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\site_worklight.rvmat",
			"KeybrosKiwiQOL\data\site_worklight_glass_off.rvmat"
		};
		attachments[] =
		{
			"BatteryD",
			"CarBattery"
		};
		class GUIInventoryAttachmentsProps
		{
			class PowerSupply
			{
				name = "Battery Bay";
				description = "Insert a 9V Battery or Car Battery for cordless site lighting, or plug directly into a Power Generator / Cable Reel.";
				attachmentSlots[] =
				{
					"BatteryD",
					"CarBattery"
				};
				icon = "set:dayz_inventory image:electricity";
			};
		};
		class EnergyManager
		{
			hasIcon = 1;
			autoSwitchOffWhenInCargo = 1;
			energyUsagePerSecond = 0.015;
			// Generator and cable reel sockets accept plug type 2. Script switches to the battery plug while a 9V or car battery is attached.
			plugType = 2;
			attachmentAction = 1;
			updateInterval = 25;
			wetnessExposure = 0.1;
			cordLength = 15;
			cordTextureFile = "DZ\gear\camping\Data\plug_black_CO.paa";
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 220;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\site_worklight.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\site_worklight.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\site_worklight_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\site_worklight_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\site_worklight_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.55; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.45; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.85; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
	};
	class Keybro_SiteWorklight_Keybrobi: Keybro_SiteWorklight_Base
	{
		scope = 2;
		displayName = "Keybrobi 18V LED Site Worklight";
		descriptionShort = "Weathered hyper-lime Keybrobi 18V+ hybrid LED worklight on a black tubular roll-cage stand. Casts a crisp wide-angle cool-white floodlight without flicker using a 9V Battery, Car Battery, or generator power.";
	};
	class Keybro_LithiumBattery9V: Battery9V
	{
		scope = 2;
		displayName = "Lithium 9V Battery";
		descriptionShort = "Rechargeable lithium 9V cell with four times the charge of a standard 9V battery. Fits any device that takes a 9V, and recharges in the Keybrobi solar charger.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\lithium_9v_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\lithium_9v.rvmat"
		};
		varQuantityInit = 200;
		varQuantityMin = 0;
		varQuantityMax = 200;
		varQuantityDestroyOnMin = 0;
		class EnergyManager
		{
			hasIcon = 1;
			switchOnAtSpawn = 1;
			isPassiveDevice = 1;
			energyStorageMax = 200;
			energyAtSpawn = 200;
			convertEnergyToQuantity = 1;
			reduceMaxEnergyByDamageCoef = 0;
			powerSocketsCount = 1;
			compatiblePlugTypes[] = {1};
		};
	};
	class Keybro_MilkCrate_ColorBase: Container_Base
	{
		scope = 0;
		displayName = "NZ Dairy Milk Crate";
		descriptionShort = "Heavy-duty injection-molded plastic dairy milk crate with perforated diamond walls and side carry handles. Classic Kiwi quick-grab stash crate (6x4 cargo).";
		model = "KeybrosKiwiQOL\data\milk_crate.p3d";
		rotationFlags = 2;
		weight = 1800;
		itemSize[] = {4, 4};
		itemsCargoSize[] = {6, 4};
		itemBehaviour = 2;
		canBeDigged = 0;
		allowOwnedCargoManipulation = 1;
		heavyItem = 0;
		slopeTolerance = 0.35;
		yawPitchRollLimit[] = {25, 25, 25};
		physLayer = "item_small";
		absorbency = 0.0;
		varWetMax = 0.249;
		soundImpactType = "plastic";
		hiddenSelections[] =
		{
			"camoGround"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\milk_crate.rvmat"
		};
		class Cargo
		{
			itemsCargoSize[] = {6, 4};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 260;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\milk_crate.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\milk_crate.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\milk_crate_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\milk_crate_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\milk_crate_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.45; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.35; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.70; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
	};
	class Keybro_MilkCrate_Blue: Keybro_MilkCrate_ColorBase
	{
		scope = 2;
		displayName = "Aotearoa Dairy Milk Crate (Blue)";
		descriptionShort = "Weathered cobalt-blue Aotearoa Dairy milk crate liberated from behind a country dairy. Holds 6x4 slots of loose tools, tinned kai, or ammo.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\milk_crate_blue_co.paa"
		};
	};
	class Keybro_MilkCrate_Red: Keybro_MilkCrate_ColorBase
	{
		scope = 2;
		displayName = "Southern Farms Milk Crate (Red)";
		descriptionShort = "Scuffed crimson-red Southern Farms dairy crate with embossed side branding and perforated diamond walls. Great for quick-grab 6x4 camp storage.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\milk_crate_red_co.paa"
		};
	};
	class Keybro_MilkCrate_Green: Keybro_MilkCrate_ColorBase
	{
		scope = 2;
		displayName = "Green Pastures Milk Crate (Green)";
		descriptionShort = "Farm-worn meadow-green Green Pastures dairy crate with recessed carry handles and 6x4 stash cargo capacity.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\milk_crate_green_co.paa"
		};
	};
	class Keybro_UtilityBucket_ColorBase: Bottle_Base
	{
		scope = 0;
		displayName = "20L Utility Bucket";
		descriptionShort = "Heavy-duty 20L ribbed-rim tradie and farm utility bucket with galvanised wire bail handle, grip roller, and metric litre scale. Fill from wells, rivers, or rainwater tanks.";
		model = "KeybrosKiwiQOL\data\utility_bucket.p3d";
		rotationFlags = 2;
		weight = 1200;
		itemSize[] = {4, 4};
		itemBehaviour = 2;
		slopeTolerance = 0.35;
		yawPitchRollLimit[] = {25, 25, 25};
		physLayer = "item_small";
		destroyOnEmpty = 0;
		varQuantityDestroyOnMin = 0;
		quantityBar = 1;
		varQuantityInit = 0;
		varQuantityMin = 0;
		varQuantityMax = 20000;
		varLiquidTypeInit = 512;
		liquidContainerType = "1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256 + 512 + 1024 + 2048 + 4096 + 8192 + 16384 + 32768 + 65536 - (1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256) - 32768";
		isMeleeWeapon = 0;
		soundImpactType = "plastic";
		hiddenSelections[] =
		{
			"camoGround"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\utility_bucket.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 200;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\utility_bucket.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\utility_bucket.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\utility_bucket_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\utility_bucket_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\utility_bucket_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.55; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.40; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.75; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
	};
	class Keybro_UtilityBucket_Green: Keybro_UtilityBucket_ColorBase
	{
		scope = 2;
		displayName = "Hammer & Snag 20L Utility Bucket";
		descriptionShort = "Classic dark hardware-green 20L Hammer & Snag tradie bucket with reinforced collar ribs, pour lip, and galvanised wire handle. Holds 20L of water for garden plots, cooking pots, and canteens.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\utility_bucket_green_co.paa"
		};
	};
	class Keybro_UtilityBucket_Keybrobi: Keybro_UtilityBucket_ColorBase
	{
		scope = 2;
		displayName = "Keybrobi 20L Utility Bucket";
		descriptionShort = "High-visibility hyper-lime Keybrobi 20L jobsite bucket with embossed litre graduations and galvanised steel bail handle. Holds 20L of water from wells, streams, or rainwater tanks.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\utility_bucket_keybrobi_co.paa"
		};
	};
	class Keybro_CampOven: Pot
	{
		scope = 2;
		displayName = "Cast-Iron Camp Oven (12 inch)";
		descriptionShort = "Heavy seasoned Southern Iron 12-inch cast-iron camp oven with three stubby legs, flanged coal-holding lid, and galvanized spiral-grip wire bail handle. Mounts on campfire tripods, stone ovens, and cooking stands with a generous 6x4 cooking chamber for water, stews, roasts, and snags.";
		model = "KeybrosKiwiQOL\data\camp_oven.p3d";
		weight = 6200;
		itemSize[] = {4, 4};
		itemsCargoSize[] = {6, 4};
		canBeDigged = 0;
		allowOwnedCargoManipulation = 1;
		varLiquidTypeInit = 512;
		liquidContainerType = "1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256 + 512 + 1024 + 2048 + 4096 + 8192 + 16384 + 32768 + 65536 - (1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256) - 32768";
		destroyOnEmpty = 0;
		varQuantityDestroyOnMin = 0;
		varQuantityInit = 0;
		varQuantityMin = 0;
		varQuantityMax = 3000;
		varTemperatureMax = 220;
		temperaturePerQuantityWeight = 6;
		inventorySlot[] =
		{
			"CookingEquipment",
			"DirectCookingA",
			"DirectCookingB",
			"DirectCookingC"
		};
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\camp_oven_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\camp_oven.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 450;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\camp_oven.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\camp_oven.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\camp_oven_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\camp_oven_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\camp_oven_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.25; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.20; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.40; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
		soundImpactType = "metal";
	};
	class Keybro_TradieDrybox_ColorBase: Container_Base
	{
		scope = 0;
		displayName = "Waterproof Tradie Drybox";
		descriptionShort = "Rugged ribbed injection-molded IP67 waterproof protective case with twin flip-latches, padlock hasps, pressure-equalization valve, fold-down carry handle, and EPDM gasket seal. Keeps matches, paper, batteries, and electronics bone-dry in torrential Aotearoa rain.";
		model = "KeybrosKiwiQOL\data\tradie_drybox.p3d";
		weight = 1850;
		itemSize[] = {4, 3};
		itemsCargoSize[] = {6, 4};
		itemBehaviour = 1;
		canBeDigged = 0;
		allowOwnedCargoManipulation = 1;
		heavyItem = 0;
		physLayer = "item_small";
		rotationFlags = 2;
		absorbency = 0.0;
		varWetMax = 0.0;
		heatIsolation = 0.8;
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\tradie_drybox.rvmat"
		};
		class Cargo
		{
			itemsCargoSize[] = {6, 4};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 360;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\tradie_drybox.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\tradie_drybox.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\tradie_drybox_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\tradie_drybox_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\tradie_drybox_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.30; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.25; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.50; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
		soundImpactType = "plastic";
	};
	class Keybro_TradieDrybox_Yellow: Keybro_TradieDrybox_ColorBase
	{
		scope = 2;
		displayName = "Southern Cross IP67 Tradie Drybox (Yellow)";
		descriptionShort = "High-visibility safety yellow Southern Cross IP67 waterproof protective case with twin flip-latches, padlock hasps, and purge valve. 6x4 dry cargo keeps matches, paper, batteries, and radios safe in pouring rain.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\tradie_drybox_yellow_co.paa"
		};
	};
	class Keybro_TradieDrybox_Olive: Keybro_TradieDrybox_ColorBase
	{
		scope = 2;
		displayName = "Bushmaster IP67 Field Drybox (Olive)";
		descriptionShort = "Weathered olive drab Bushmaster IP67 waterproof field case built for wet backcountry bush missions. 6x4 sealed cargo keeps tinder, batteries, and sensitive electronics completely dry.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\tradie_drybox_olive_co.paa"
		};
	};
	class SodaCan_ColorBase: Edible_Base
	{
		inventorySlot[] += {"Keybro_CupholderCan"};
	};
	class Keybro_CampChair_ColorBase: Inventory_Base
	{
		scope = 0;
		displayName = "Folding Camp Chair";
		descriptionShort = "Sturdy tubular steel X-frame folding camp chair with heavy weathered canvas, moulded foot pads, and a right-armrest mesh cupholder built for a cold tinny or soda can.";
		model = "KeybrosKiwiQOL\data\camp_chair.p3d";
		weight = 4200;
		itemSize[] = {3, 6};
		itemBehaviour = 2;
		physLayer = "item_large";
		rotationFlags = 2;
		slopeTolerance = 0.30;
		yawPitchRollLimit[] = {20, 20, 20};
		canBeDigged = 0;
		heavyItem = 0;
		absorbency = 0.15;
		varWetMax = 0.49;
		soundImpactType = "metal";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\camp_chair.rvmat"
		};
		attachments[] =
		{
			"Keybro_CupholderCan"
		};
		class GUIInventoryAttachmentsProps
		{
			class Cupholder
			{
				name = "Armrest Cupholder";
				description = "Slot any beer, RTD, or soda can visibly into the right armrest mesh pocket.";
				attachmentSlots[] = {"Keybro_CupholderCan"};
				icon = "set:dayz_inventory image:missing";
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 220;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\camp_chair.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\camp_chair.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\camp_chair_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\camp_chair_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\camp_chair_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.55; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.45; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.85; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
	};
	class Keybro_CampChair_Bush: Keybro_CampChair_ColorBase
	{
		scope = 2;
		displayName = "Southern Bush Folding Camp Chair";
		descriptionShort = "Weathered olive-tan canvas Southern Bush folding camp chair on a dark gunmetal X-frame. Features a right-armrest mesh cupholder ready for a cold stubby or soda can.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\camp_chair_bush_co.paa"
		};
	};
	class Keybro_CampChair_Tradie: Keybro_CampChair_ColorBase
	{
		scope = 2;
		displayName = "Tradie Blue Folding Camp Chair";
		descriptionShort = "Royal blue and charcoal Tradie Blue Smoko Series camp chair on a matte black tubular frame. Built tough with contrast gold stitching and an armrest mesh cupholder for your tinny.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\camp_chair_tradie_co.paa"
		};
	};
	class Keybro_BushSwag_Base: Container_Base
	{
		scope = 0;
		displayName = "Canvas Bush Swag";
		descriptionShort = "Single-person arched hoop-pole 420gsm ripstop canvas bush swag with a heavy waterproof PVC tub floor, quilted sleeping mat, and 30-slot weatherproof stash compartment. Pack back into a bedroll when empty.";
		model = "KeybrosKiwiQOL\data\bush_swag.p3d";
		rotationFlags = 2;
		overrideDrawArea = "8.0";
		forceFarBubble = "true";
		slopeTolerance = 0.25;
		yawPitchRollLimit[] = {15, 15, 15};
		weight = 9500;
		itemSize[] = {10, 10};
		itemsCargoSize[] = {5, 6};
		itemBehaviour = 0;
		physLayer = "item_large";
		canBeDigged = 0;
		heavyItem = 1;
		allowOwnedCargoManipulation = 1;
		absorbency = 0.0;
		varWetMax = 0.249;
		soundImpactType = "textile";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\bush_swag.rvmat"
		};
		class Cargo
		{
			itemsCargoSize[] = {5, 6};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 400;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\bush_swag.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\bush_swag.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\bush_swag_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\bush_swag_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\bush_swag_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.65; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.55; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.90; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
	};
	class Keybro_BushSwag_Khaki: Keybro_BushSwag_Base
	{
		scope = 2;
		displayName = "Outback Canvas Bush Swag (Khaki)";
		descriptionShort = "Classic Aussie/Kiwi Outback Canvas single dome swag in weathered khaki ripstop with bronze alloy hoops, rolled storm flap, quilted flannel mat, PVC tub floor, and 5x6 weatherproof stash.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\bush_swag_khaki_co.paa"
		};
	};
	class Keybro_BushSwag_Forest: Keybro_BushSwag_Base
	{
		scope = 2;
		displayName = "High Country Bush Swag (Forest)";
		descriptionShort = "High Country alpine-green 420gsm ripstop single dome swag with dark gunmetal alloy hoops, slate PVC tub floor, quilted camp mat, and 5x6 weatherproof dry stash.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\bush_swag_forest_co.paa"
		};
	};
	class Keybro_BushSwag_Kit_Base: Inventory_Base
	{
		scope = 0;
		displayName = "Rolled Canvas Bush Swag";
		descriptionShort = "Heavy rolled 420gsm canvas bush swag cinched with twin buckled straps and a carry handle. Deploy outdoors or under cover to pitch your swag and dry gear stash.";
		model = "KeybrosKiwiQOL\data\bush_swag_rolled.p3d";
		rotationFlags = 2;
		weight = 9500;
		itemSize[] = {6, 3};
		itemBehaviour = 2;
		physLayer = "item_small";
		absorbency = 0.10;
		varWetMax = 0.35;
		soundImpactType = "textile";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\bush_swag_rolled.rvmat"
		};
		hologramMaterial = "bush_swag";
		hologramMaterialPath = "KeybrosKiwiQOL\data";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 350;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\bush_swag_rolled.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\bush_swag_rolled.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\bush_swag_rolled_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\bush_swag_rolled_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\bush_swag_rolled_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_BushSwag_Kit_Khaki: Keybro_BushSwag_Kit_Base
	{
		scope = 2;
		displayName = "Outback Canvas Rolled Swag (Khaki)";
		descriptionShort = "Weathered khaki Outback Canvas bush swag rolled tight with stitched leather cinch straps, brass buckles, and carry handle. Pitch on flat ground to deploy.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\bush_swag_rolled_khaki_co.paa"
		};
	};
	class Keybro_BushSwag_Kit_Forest: Keybro_BushSwag_Kit_Base
	{
		scope = 2;
		displayName = "High Country Rolled Swag (Forest)";
		descriptionShort = "Forest green High Country alpine bush swag rolled tight with dark webbing straps, blackened steel buckles, and carry handle. Pitch on flat ground to deploy.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\bush_swag_rolled_forest_co.paa"
		};
	};
	class Keybro_SwappaCrate: Container_Base
	{
		scope = 2;
		displayName = "NZ Wooden Swappa Crate";
		descriptionShort = "Authentic weathered NZ radiata pine Swappa Crate sized for a full dozen 745ml brown glass quart beer bottles. Features a 4x3 wooden divider grid, oval hand-grip cutouts, galvanised corner strapping, 12 visible bottle slots, and 6x4 utility cargo.";
		model = "KeybrosKiwiQOL\data\swappa_crate.p3d";
		weight = 2800;
		itemSize[] = {5, 4};
		itemsCargoSize[] = {6, 4};
		itemBehaviour = 2;
		canBeDigged = 0;
		allowOwnedCargoManipulation = 1;
		heavyItem = 0;
		physLayer = "item_large";
		rotationFlags = 2;
		absorbency = 0.35;
		varWetMax = 0.49;
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\swappa_crate_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\swappa_crate.rvmat"
		};
		attachments[] =
		{
			"Keybro_CrateBottle_01",
			"Keybro_CrateBottle_02",
			"Keybro_CrateBottle_03",
			"Keybro_CrateBottle_04",
			"Keybro_CrateBottle_05",
			"Keybro_CrateBottle_06",
			"Keybro_CrateBottle_07",
			"Keybro_CrateBottle_08",
			"Keybro_CrateBottle_09",
			"Keybro_CrateBottle_10",
			"Keybro_CrateBottle_11",
			"Keybro_CrateBottle_12"
		};
		class GUIInventoryAttachmentsProps
		{
			class Keybro_SwappaBottles
			{
				name = "Dozen 745ml Bottle Rack (12)";
				description = "Slot up to 12 NZ 745ml brown glass quart beer bottles upright inside the 4x3 wooden dividers.";
				attachmentSlots[] =
				{
					"Keybro_CrateBottle_01",
					"Keybro_CrateBottle_02",
					"Keybro_CrateBottle_03",
					"Keybro_CrateBottle_04",
					"Keybro_CrateBottle_05",
					"Keybro_CrateBottle_06",
					"Keybro_CrateBottle_07",
					"Keybro_CrateBottle_08",
					"Keybro_CrateBottle_09",
					"Keybro_CrateBottle_10",
					"Keybro_CrateBottle_11",
					"Keybro_CrateBottle_12"
				};
				icon = "set:dayz_inventory image:canteen";
			};
		};
		class Cargo
		{
			itemsCargoSize[] = {6, 4};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 280;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\swappa_crate.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\swappa_crate.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\swappa_crate_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\swappa_crate_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\swappa_crate_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.55; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.45; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.75; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
		soundImpactType = "wood";
	};
	class Keybro_WaterJug_ColorBase: Bottle_Base
	{
		scope = 0;
		displayName = "10L Insulated Water Cooler Jug";
		descriptionShort = "Heavy-duty 10-litre insulated tradie and camp water cooler jug with heavy ribbed screw-top lid, lower push-button pour spigot, and swing-over carry bail. Fill at wells, streams, or rainwater tanks.";
		model = "KeybrosKiwiQOL\data\water_cooler_jug.p3d";
		weight = 1400;
		weightPerQuantityUnit = 1.0;
		itemSize[] = {3, 4};
		itemBehaviour = 2;
		destroyOnEmpty = 0;
		varQuantityDestroyOnMin = 0;
		quantityBar = 1;
		varQuantityInit = 10000;
		varQuantityMin = 0;
		varQuantityMax = 10000;
		varLiquidTypeInit = 512; // LIQUID_WATER
		liquidContainerType = "1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256 + 512 + 1024 + 2048 + 4096 + 8192 + 16384 + 32768 + 65536 - (1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256) - 32768";
		isMeleeWeapon = 1;
		physLayer = "item_small";
		rotationFlags = 2;
		absorbency = 0.0;
		varWetMax = 0.249;
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\water_cooler_jug.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 250;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\water_cooler_jug.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\water_cooler_jug.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\water_cooler_jug_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\water_cooler_jug_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\water_cooler_jug_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.45; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.35; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.65; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
		soundImpactType = "plastic";
	};
	class Keybro_WaterJug_Red: Keybro_WaterJug_ColorBase
	{
		scope = 2;
		displayName = "Southern Chill 10L Water Cooler Jug";
		descriptionShort = "Classic red-and-white 10L insulated beverage cooler jug with ribbed screw-top lid, recessed push-button spigot, and swing-over carry bail. Holds 10 litres of potable water for camp or ute runs.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\water_cooler_jug_red_co.paa"
		};
	};
	class Keybro_WaterJug_Keybrobi: Keybro_WaterJug_ColorBase
	{
		scope = 2;
		displayName = "Keybrobi 10L Tradie Water Cooler Jug";
		descriptionShort = "Hyper-lime green and charcoal 10L insulated worksite water cooler jug with heavy ribbed screw lid, hi-vis push-button spigot, and ergonomic bail grip. Holds 10 litres of clean drinking water.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\water_cooler_jug_keybrobi_co.paa"
		};
	};
	class Keybro_JobsiteRadio_ColorBase: BaseRadio
	{
		scope = 0;
		displayName = "18V+ Jobsite Radio";
		descriptionShort = "Rugged IP54 roll-cage jobsite transceiver with twin perforated speakers, backlit LCD frequency display, and flexible whip antenna. Runs off a 9V Battery, Car Battery, or Power Generator.";
		model = "KeybrosKiwiQOL\data\jobsite_radio.p3d";
		rotationFlags = 2;
		weight = 4200;
		itemSize[] = {4, 3};
		itemBehaviour = 2;
		slopeTolerance = 0.35;
		yawPitchRollLimit[] = {25, 25, 25};
		physLayer = "item_small";
		soundImpactType = "plastic";
		hiddenSelections[] =
		{
			"camoGround",
			"screen"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\jobsite_radio.rvmat",
			"KeybrosKiwiQOL\data\jobsite_radio_screen_off.rvmat"
		};
		attachments[] =
		{
			"BatteryD",
			"CarBattery"
		};
		class GUIInventoryAttachmentsProps
		{
			class PowerSupply
			{
				name = "18V+ Battery Bay";
				description = "Insert a 9V Battery or Car Battery for cordless radio operation, or plug directly into a Power Generator / Cable Reel.";
				attachmentSlots[] =
				{
					"BatteryD",
					"CarBattery"
				};
				icon = "set:dayz_inventory image:electricity";
			};
		};
		class EnergyManager
		{
			hasIcon = 1;
			autoSwitchOff = 1;
			autoSwitchOffWhenInCargo = 0;
			energyUsagePerSecond = 0.01;
			plugType = 2;
			attachmentAction = 1;
			updateInterval = 25;
			wetnessExposure = 0.1;
			cordLength = 15;
			cordTextureFile = "DZ\gear\camping\Data\plug_black_CO.paa";
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 260;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\jobsite_radio.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\jobsite_radio.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\jobsite_radio_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\jobsite_radio_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\jobsite_radio_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.45; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.35; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.75; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
	};
	class Keybro_JobsiteRadio_Keybrobi: Keybro_JobsiteRadio_ColorBase
	{
		scope = 2;
		displayName = "Keybrobi 18V+ Jobsite Radio";
		descriptionShort = "Weathered hyper-lime and charcoal Keybrobi 18V+ jobsite transceiver locked on Aotearoa Rock. Protective roll-cage, perforated speakers, backlit LCD, and 9V / Car Battery / generator power.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\jobsite_radio_keybrobi_co.paa",
			"KeybrosKiwiQOL\data\jobsite_radio_keybrobi_co.paa"
		};
	};
	class Keybro_JobsiteRadio_TradieRed: Keybro_JobsiteRadio_ColorBase
	{
		scope = 2;
		displayName = "Southern Iron 18V Jobsite Radio";
		descriptionShort = "Heavy-duty crimson and charcoal Southern Iron 18V worksite radio transceiver with backlit amber LCD, protective roll-cage bumpers, and 9V / Car Battery / generator power.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\jobsite_radio_tradiered_co.paa",
			"KeybrosKiwiQOL\data\jobsite_radio_tradiered_co.paa"
		};
	};
	class Keybro_TradieToolbox_Base: Container_Base
	{
		scope = 0;
		displayName = "Cantilever Metal Tradie Toolbox";
		descriptionShort = "Classic 3-tier pressed-steel cantilever tradie toolbox with tubular carry handles, front clasps, 8x5 cargo bay, and quick-access Hammer, Pliers, and Nails slots.";
		model = "KeybrosKiwiQOL\data\tradie_toolbox.p3d";
		weight = 5800;
		itemSize[] = {5, 3};
		itemsCargoSize[] = {8, 5};
		itemBehaviour = 2;
		canBeDigged = 0;
		allowOwnedCargoManipulation = 1;
		heavyItem = 0;
		physLayer = "item_small";
		rotationFlags = 2;
		slopeTolerance = 0.35;
		yawPitchRollLimit[] = {25, 25, 25};
		absorbency = 0.0;
		varWetMax = 0.249;
		soundImpactType = "metal";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\tradie_toolbox.rvmat"
		};
		attachments[] =
		{
			"Keybro_Tool_Hammer",
			"Keybro_Tool_Pliers",
			"Keybro_Tool_Nails"
		};
		class GUIInventoryAttachmentsProps
		{
			class Keybro_TradieTools
			{
				name = "Quick-Access Tools";
				description = "Dedicated tray slots for Hammer, Pliers, and Nails.";
				attachmentSlots[] =
				{
					"Keybro_Tool_Hammer",
					"Keybro_Tool_Pliers",
					"Keybro_Tool_Nails"
				};
				icon = "set:dayz_inventory image:cat_common_cargo";
			};
		};
		class Cargo
		{
			itemsCargoSize[] = {8, 5};
			openable = 1;
			allowOwnedCargoManipulation = 1;
		};
		class AnimationSources
		{
			class LidOpen
			{
				source = "user";
				animPeriod = 0.55;
				initPhase = 0;
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 450;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\tradie_toolbox.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\tradie_toolbox.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\tradie_toolbox_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\tradie_toolbox_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\tradie_toolbox_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.30; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.25; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.55; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
	};
	class Keybro_TradieToolbox_HammerSnag: Keybro_TradieToolbox_Base
	{
		scope = 2;
		displayName = "Hammer & Snag Cantilever Toolbox (Green)";
		descriptionShort = "Weathered dark hardware-green 3-tier pressed-steel Hammer & Snag cantilever toolbox with galvanised linkage arms, twin clasps, 8x5 storage, and Hammer, Pliers, and Nails slots.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\tradie_toolbox_hammersnag_co.paa"
		};
	};
	class Keybro_TradieToolbox_SouthernIron: Keybro_TradieToolbox_Base
	{
		scope = 2;
		displayName = "Southern Iron Cantilever Toolbox (Red)";
		descriptionShort = "Classic workshop-red 3-tier pressed-steel Southern Iron cantilever toolbox with tubular steel handles, 8x5 cargo capacity, and dedicated Hammer, Pliers, and Nails slots.";
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\tradie_toolbox_southerniron_co.paa"
		};
	};
	class Keybro_CampTable: Inventory_Base
	{
		scope = 2;
		displayName = "Folding Camp Trestle Table (1.8m)";
		descriptionShort = "Iconic 1.8m blow-moulded HDPE sausage-sizzle and camp trestle table on powder-coated folding steel legs. Flat tabletop ideal for setting up a Gas BBQ, Servo Pie Warmer, Swappa Crate, or Chilly Bin.";
		model = "KeybrosKiwiQOL\data\camp_table.p3d";
		rotationFlags = 2;
		overrideDrawArea = "8.0";
		forceFarBubble = "true";
		slopeTolerance = 0.25;
		yawPitchRollLimit[] = {15, 15, 15};
		weight = 11500;
		itemSize[] = {10, 10};
		itemBehaviour = 0;
		physLayer = "item_large";
		canBeDigged = 0;
		heavyItem = 1;
		absorbency = 0.0;
		varWetMax = 0.249;
		soundImpactType = "plastic";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\camp_table_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\camp_table.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 400;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\camp_table.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\camp_table.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\camp_table_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\camp_table_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\camp_table_destruct.rvmat"}}
					};
				};
			};
			class GlobalArmor
			{
				class Projectile
				{
					class Health { damage = 0.40; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class Melee
				{
					class Health { damage = 0.35; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
				class FragGrenade
				{
					class Health { damage = 0.70; };
					class Blood  { damage = 0; };
					class Shock  { damage = 0; };
				};
			};
		};
	};
	class Keybro_CampTable_Kit: Inventory_Base
	{
		scope = 2;
		displayName = "Folded Camp Trestle Table (1.8m Kit)";
		descriptionShort = "Folded briefcase-style 1.8m HDPE trestle table with side carry handle. Unfold on flat ground to deploy a sturdy camp or sausage-sizzle table.";
		model = "KeybrosKiwiQOL\data\camp_table_folded.p3d";
		rotationFlags = 2;
		weight = 11500;
		itemSize[] = {6, 4};
		itemBehaviour = 2;
		physLayer = "item_small";
		absorbency = 0.0;
		varWetMax = 0.249;
		soundImpactType = "plastic";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] =
		{
			"KeybrosKiwiQOL\data\camp_table_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosKiwiQOL\data\camp_table.rvmat"
		};
		hologramMaterial = "camp_table";
		hologramMaterialPath = "KeybrosKiwiQOL\data";
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 360;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\camp_table.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\camp_table.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\camp_table_damage.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\camp_table_damage.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\camp_table_destruct.rvmat"}}
					};
				};
			};
		};
	};

	class Keybro_CarFridge: Container_Base
	{
		scope = 2;
		displayName = "12V Car Fridge";
		descriptionShort = "Powered fridge. Attach a car battery. While the battery has charge, food inside does not decay. A flat battery leaves food to rot normally.";
		model = "KeybrosKiwiQOL\data\car_fridge.p3d";
		rotationFlags = 2;
		weight = 8500;
		itemSize[] = {5, 5};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\car_fridge_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\car_fridge.rvmat"};
		itemsCargoSize[] = {6, 5};
		itemBehaviour = 2;
		attachments[] = {"CarBattery"};
		class GUIInventoryAttachmentsProps
		{
			class PowerSupply
			{
				name = "Car Battery";
				description = "Insert a car battery. The fridge only holds food while that battery has charge.";
				attachmentSlots[] = {"CarBattery"};
				icon = "set:dayz_inventory image:electricity";
			};
		};
		class Cargo
		{
			itemsCargoSize[] = {6, 5};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\car_fridge.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\car_fridge.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\car_fridge.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\car_fridge.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\car_fridge.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_JumpLeads: Inventory_Base
	{
		scope = 2;
		displayName = "Jump Leads";
		descriptionShort = "Handheld leads. Move charge from a charged car or truck battery in your gear into a flat battery, including a battery still in a vehicle.";
		model = "KeybrosKiwiQOL\data\jump_leads.p3d";
		rotationFlags = 2;
		weight = 1800;
		itemSize[] = {3, 2};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\jump_leads_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\jump_leads.rvmat"};

		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\jump_leads.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\jump_leads.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\jump_leads.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\jump_leads.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\jump_leads.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_FuelSiphon: Inventory_Base
	{
		scope = 2;
		displayName = "Fuel Siphon";
		descriptionShort = "Handheld siphon. Pull petrol from a vehicle tank into a fuel can that still has room.";
		model = "KeybrosKiwiQOL\data\fuel_siphon.p3d";
		rotationFlags = 2;
		weight = 600;
		itemSize[] = {3, 2};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\fuel_siphon_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\fuel_siphon.rvmat"};

		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\fuel_siphon.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\fuel_siphon.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\fuel_siphon.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\fuel_siphon.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\fuel_siphon.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_SpareWheel: Inventory_Base
	{
		scope = 2;
		displayName = "Spare Wheel";
		descriptionShort = "Repair spare. With a lug wrench, fit it in place of one ruined wheel on a vehicle.";
		model = "KeybrosKiwiQOL\data\spare_wheel.p3d";
		rotationFlags = 2;
		weight = 12000;
		itemSize[] = {4, 4};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\spare_wheel_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\spare_wheel.rvmat"};
		itemBehaviour = 2;
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\spare_wheel.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\spare_wheel.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\spare_wheel.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\spare_wheel.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\spare_wheel.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_WaterFilter: Inventory_Base
	{
		scope = 2;
		displayName = "Water Filter";
		descriptionShort = "Pour dirty river, pond, or sea water through the cartridge to get clean water. The cartridge wears out.";
		model = "KeybrosKiwiQOL\data\water_filter.p3d";
		rotationFlags = 2;
		weight = 450;
		itemSize[] = {1, 3};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\water_filter_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\water_filter.rvmat"};
		quantityBar = 1;
		varQuantityInit = 100;
		varQuantityMin = 0;
		varQuantityMax = 100;
		varQuantityDestroyOnMin = 0;
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\water_filter.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\water_filter.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\water_filter.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\water_filter.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\water_filter.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_Wheelbarrow: Container_Base
	{
		scope = 2;
		displayName = "Wheelbarrow";
		descriptionShort = "Carryable barrow. Cargo takes building materials only: logs, planks, metal sheets, stones, and nails.";
		model = "KeybrosKiwiQOL\data\wheelbarrow.p3d";
		rotationFlags = 2;
		weight = 9000;
		itemSize[] = {6, 4};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\wheelbarrow_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\wheelbarrow.rvmat"};
		itemsCargoSize[] = {8, 6};
		itemBehaviour = 2;
		heavyItem = 1;
		class Cargo
		{
			itemsCargoSize[] = {8, 6};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\wheelbarrow.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\wheelbarrow.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\wheelbarrow.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\wheelbarrow.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\wheelbarrow.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_TackleBox: Container_Base
	{
		scope = 2;
		displayName = "Tackle Box";
		descriptionShort = "Fishing box with slots for hooks, rope line, and worms, plus a small cargo grid.";
		model = "KeybrosKiwiQOL\data\tackle_box.p3d";
		rotationFlags = 2;
		weight = 900;
		itemSize[] = {3, 3};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\tackle_box_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\tackle_box.rvmat"};
		itemsCargoSize[] = {4, 3};
		attachments[] = {"Keybro_TackleHook1","Keybro_TackleHook2","Keybro_TackleHook3","Keybro_TackleHook4","Keybro_TackleLine1","Keybro_TackleLine2","Keybro_TackleBait1","Keybro_TackleBait2"};
		class GUIInventoryAttachmentsProps
		{
			class Tackle
			{
				name = "Tackle";
				description = "Hooks, rope line, and worms.";
				attachmentSlots[] = {"Keybro_TackleHook1","Keybro_TackleHook2","Keybro_TackleHook3","Keybro_TackleHook4","Keybro_TackleLine1","Keybro_TackleLine2","Keybro_TackleBait1","Keybro_TackleBait2"};
				icon = "set:dayz_inventory image:hook";
			};
		};
		class Cargo
		{
			itemsCargoSize[] = {4, 3};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\tackle_box.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\tackle_box.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\tackle_box.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\tackle_box.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\tackle_box.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_CrayPot: Container_Base
	{
		scope = 2;
		displayName = "Cray Pot";
		descriptionShort = "Water trap. Bait it with a worm, set it in the sea or a pond, and come back for the catch.";
		model = "KeybrosKiwiQOL\data\cray_pot.p3d";
		rotationFlags = 2;
		weight = 2200;
		itemSize[] = {4, 4};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\cray_pot_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\cray_pot.rvmat"};
		itemsCargoSize[] = {4, 3};
		attachments[] = {"Trap_Bait"};
		class Cargo
		{
			itemsCargoSize[] = {4, 3};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\cray_pot.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\cray_pot.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\cray_pot.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\cray_pot.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\cray_pot.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_GameBag: Container_Base
	{
		scope = 2;
		displayName = "Game Bag";
		descriptionShort = "Hunting bag. Cargo takes meat, fat, guts, and pelts only. Meat decays slower than in a backpack.";
		model = "KeybrosKiwiQOL\data\game_bag.p3d";
		rotationFlags = 2;
		weight = 700;
		itemSize[] = {4, 4};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\game_bag_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\game_bag.rvmat"};
		itemsCargoSize[] = {6, 4};
		class Cargo
		{
			itemsCargoSize[] = {6, 4};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\game_bag.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\game_bag.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\game_bag.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\game_bag.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\game_bag.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_MeatSmoker: Container_Base
	{
		scope = 2;
		displayName = "Meat Smoker";
		descriptionShort = "Placeable smoker. Load firewood and meat or fish, light it, and the food dries so it keeps longer than a fresh cook.";
		model = "KeybrosKiwiQOL\data\meat_smoker.p3d";
		rotationFlags = 2;
		weight = 14000;
		itemSize[] = {5, 6};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\meat_smoker_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\meat_smoker.rvmat"};
		itemsCargoSize[] = {6, 4};
		itemBehaviour = 2;
		heavyItem = 1;
		attachments[] = {"Firewood"};
		class Cargo
		{
			itemsCargoSize[] = {6, 4};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\meat_smoker.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\meat_smoker.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\meat_smoker.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\meat_smoker.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\meat_smoker.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_GunRodRack: Inventory_Base
	{
		scope = 2;
		displayName = "Wall Gun and Rod Rack";
		descriptionShort = "Placeable rack with slots for three rifles, one shotgun, and two fishing rods.";
		model = "KeybrosKiwiQOL\data\gun_rod_rack.p3d";
		rotationFlags = 2;
		weight = 6000;
		itemSize[] = {5, 6};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\gun_rod_rack_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\gun_rod_rack.rvmat"};
		itemBehaviour = 2;
		heavyItem = 1;
		attachments[] = {"Keybro_RackRifle1","Keybro_RackRifle2","Keybro_RackRifle3","Keybro_RackShotgun","Keybro_RackRod1","Keybro_RackRod2"};
		class GUIInventoryAttachmentsProps
		{
			class Rack
			{
				name = "Rack";
				description = "Rifles, a shotgun, and fishing rods.";
				attachmentSlots[] = {"Keybro_RackRifle1","Keybro_RackRifle2","Keybro_RackRifle3","Keybro_RackShotgun","Keybro_RackRod1","Keybro_RackRod2"};
				icon = "set:dayz_inventory image:shoulderleft";
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\gun_rod_rack.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\gun_rod_rack.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\gun_rod_rack.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\gun_rod_rack.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\gun_rod_rack.rvmat"}}
					};
				};
			};
		};
	};

	class Keybro_GambrelRail: Inventory_Base
	{
		scope = 2;
		displayName = "Gambrel and Hanging Rail";
		descriptionShort = "Placeable hunting station. Hang a nearby carcass so it keeps longer than on the ground, then skin it on the rail.";
		model = "KeybrosKiwiQOL\data\gambrel_rail.p3d";
		rotationFlags = 2;
		weight = 4500;
		itemSize[] = {5, 8};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\gambrel_rail_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\gambrel_rail.rvmat"};
		itemBehaviour = 2;
		heavyItem = 1;
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\gambrel_rail.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\gambrel_rail.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\gambrel_rail.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\gambrel_rail.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\gambrel_rail.rvmat"}}
					};
				};
			};
		};
	};
	class Keybro_JaffleIron: Inventory_Base
	{
		scope = 2;
		displayName = "Jaffle Iron";
		descriptionShort = "Handheld iron. Hold it at a lit fireplace, gas stove, or BBQ with bread and a filling to cook a jaffle.";
		model = "KeybrosKiwiQOL\data\jaffle_iron.p3d";
		rotationFlags = 2;
		weight = 900;
		itemSize[] = {3, 2};
		physLayer = "item_small";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiQOL\data\jaffle_iron_co.paa"};
		hiddenSelectionsMaterials[] = {"KeybrosKiwiQOL\data\jaffle_iron.rvmat"};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 120;
					healthLevels[] =
					{
						{1.0, {"KeybrosKiwiQOL\data\jaffle_iron.rvmat"}},
						{0.7, {"KeybrosKiwiQOL\data\jaffle_iron.rvmat"}},
						{0.5, {"KeybrosKiwiQOL\data\jaffle_iron.rvmat"}},
						{0.3, {"KeybrosKiwiQOL\data\jaffle_iron.rvmat"}},
						{0.0, {"KeybrosKiwiQOL\data\jaffle_iron.rvmat"}}
					};
				};
			};
		};
	};

	class Hook: Inventory_Base
	{
		inventorySlot[] += {"Keybro_TackleHook1","Keybro_TackleHook2","Keybro_TackleHook3","Keybro_TackleHook4"};
	};
	class Rope: Inventory_Base
	{
		inventorySlot[] += {"Keybro_TackleLine1","Keybro_TackleLine2"};
	};
	class Worm: Edible_Base
	{
		inventorySlot[] += {"Keybro_TackleBait1","Keybro_TackleBait2"};
	};
	class FishingRod_Base;
	class FishingRod_Base_New: FishingRod_Base
	{
	};
	class FishingRod: FishingRod_Base_New
	{
		inventorySlot[] += {"Keybro_RackRod1","Keybro_RackRod2"};
	};
	class ImprovisedFishingRod: FishingRod_Base_New
	{
		inventorySlot[] += {"Keybro_RackRod1","Keybro_RackRod2"};
	};
	class ObsoleteFishingRod: FishingRod_Base_New
	{
		inventorySlot[] += {"Keybro_RackRod1","Keybro_RackRod2"};
	};
};

class CfgWeapons
{
	class RifleCore;
	class Rifle_Base: RifleCore
	{
		inventorySlot[] += {"Keybro_RackRifle1","Keybro_RackRifle2","Keybro_RackRifle3","Keybro_RackShotgun"};
	};
};
