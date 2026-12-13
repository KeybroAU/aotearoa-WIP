// KeybrosKiwiKai. The .paa files live in data\. The .png files beside this config are not packed.
// Soda cans, chip bags, cracker packs, zagorky and tins use camoGround. Rice, milk powder, honey and cereal use zbytek.
// Ready Salted, Munchos, and Anchor milk keep a double underscore in the PAA filename (chips__/powdered_milk__…).
// Smirnof class stays Keybro_SodaCan_Smirnof; its PAA file is SodaCan_Smirrnof.paa (triple r, Harri upload name).
// Full PAA set: every texture in Harri's data folder maps to a Keybro_ class below.
// Lolly packs + salted_* snack packs use Crackers (salted-cracker UV), not CandyBox.
// TangyFruits.paa / zagorky_Spaceman.paa: convert from Library media/food-drink/food/lollies/ if missing.

class CfgPatches
{
	class KeybrosKiwiKai_Food
	{
		units[] =
		{
			"Keybro_SodaCan_LiftPlus",
			"Keybro_SodaCan_LnP",
			"Keybro_SodaCan_FreshUpApple",
			"Keybro_SodaCan_FoxtonCreamingSoda",
			"Keybro_SodaCan_4x",
			"Keybro_SodaCan_BillyMavBlack",
			"Keybro_SodaCan_BillyMavBlue",
			"Keybro_SodaCan_Codys",
			"Keybro_SodaCan_ExportGold",
			"Keybro_SodaCan_GreatNorthern",
			"Keybro_SodaCan_Speights",
			"Keybro_SodaCan_Steinlager",
			"Keybro_SodaCan_Taranaki",
			"Keybro_SodaCan_Tooheys",
			"Keybro_SodaCan_Tui",
			"Keybro_SodaCan_WhiteMonster",
			"Keybro_SodaCan_Bundy",
			"Keybro_SodaCan_CarltonDry",
			"Keybro_SodaCan_HR",
			"Keybro_SodaCan_Smirnof",
			"Keybro_SodaCan_196",
			"Keybro_SodaCan_JD",
			"Keybro_SodaCan_V",
			"Keybro_SodaCan_JimBeam",
			"Keybro_SodaCan_CCDry",
			"Keybro_Chips_BluebirdReadySalted",
			"Keybro_Chips_BluebirdSaltVinegar",
			"Keybro_Chips_BluebirdChicken",
			"Keybro_Chips_MunchosTomato",
			"Keybro_Chips_GrainWaves",
			"Keybro_Chips_Rashuns",
			"Keybro_Chips_BurgerRings",
			"Keybro_Crackers_Shrewsbury",
			"Keybro_Crackers_SaltedThins",
			"Keybro_Crackers_Shapes",
			"Keybro_Crackers_CookieTime",
			"Keybro_Crackers_BurgerRings",
			"Keybro_Crackers_GrainWaves",
			"Keybro_Crackers_Rashuns",
			"Keybro_Crackers_ChickenCrimpy",
			"Keybro_Crackers_CheeseBacon",
			"Keybro_Crackers_Pizza",
			"Keybro_Crackers_ToffeePops",
			"Keybro_Crackers_Jetplanes",
			"Keybro_Crackers_Minties",
			"Keybro_Crackers_WineGums",
			"Keybro_Crackers_FruitBurst",
			"Keybro_Crackers_LollyScramble",
			"Keybro_Crackers_PineappleLumps",
			"Keybro_Crackers_HokeyPokey",
			"Keybro_Crackers_MilkBottles",
			"Keybro_Crackers_Milkshakes",
			"Keybro_Crackers_TangyFruits",
			"Keybro_Crackers_Spaceman",
			"Keybro_Cereal_HoneyPuffs",
			"Keybro_Cereal_Milo",
			"Keybro_Cereal_NutriGrain",
			"Keybro_Cereal_RiceCrispies",
			"Keybro_Zagorky_CherryRipe",
			"Keybro_Can_Tux",
			"Keybro_Can_Tux_Opened",
			"Keybro_Rice_Risotto",
			"Keybro_PowderedMilk_Anchor",
			"Keybro_Honey_Manuka",
			"Keybro_Cereal_Weetbix",
			"Keybro_Zagorky_CM",
			"Keybro_Zagorky_DarkW",
			"Keybro_Zagorky_PS",
			"Keybro_Zagorky_TimTam",
			"Keybro_Can_Whiskers",
			"Keybro_Can_Whiskers_Opened",
			"Keybro_Can_HellersBacon",
			"Keybro_Can_HellersBacon_Opened",
			"Keybro_Can_SealordTuna",
			"Keybro_Can_SealordTuna_Opened",
			"Keybro_Can_PamsSardines",
			"Keybro_Can_PamsSardines_Opened",
			"Keybro_Can_WattiesPeaches",
			"Keybro_Can_WattiesPeaches_Opened",
			"Keybro_Can_WattiesBeans",
			"Keybro_Can_WattiesBeans_Opened",
			"Keybro_Can_WattiesSpaghetti",
			"Keybro_Can_WattiesSpaghetti_Opened",
			"Keybro_Can_PamsFruitSalad",
			"Keybro_Can_PamsFruitSalad_Opened",
			"Keybro_Can_PB",
			"Keybro_Can_PB_Opened"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data", "DZ_Gear_Food", "DZ_Gear_Drinks"};
	};
};

class CfgMods
{
	class KeybrosKiwiKai
	{
		dir = "KeybrosKiwiKai";
		name = "Keybros Kiwi Kai";
		author = "KeybroAU";
		type = "mod";
		dependencies[] = {"Game", "World", "Mission"};
		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"KeybrosKiwiKai/scripts/4_World"};
			};
		};
	};
};

class CfgVehicles
{
	class SodaCan_Cola;
	class SodaCan_Fronta;
	class SodaCan_Kvass;
	class Chips;
	class Crackers;
	class Rice;
	class PowderedMilk;
	class Honey;
	class BoxCerealCrunchin;
	class Zagorky;
	class ZagorkyChocolate;
	class ZagorkyPeanuts;
	class CatFoodCan;
	class CatFoodCan_Opened;
	class TacticalBaconCan;
	class TacticalBaconCan_Opened;
	class TunaCan;
	class TunaCan_Opened;
	class SardinesCan;
	class SardinesCan_Opened;
	class PeachesCan;
	class PeachesCan_Opened;
	class BakedBeansCan;
	class BakedBeansCan_Opened;
	class SpaghettiCan;
	class SpaghettiCan_Opened;
	class DogFoodCan;
	class DogFoodCan_Opened;
	class UnknownFoodCan;
	class UnknownFoodCan_Opened;

	// --- Sodas / RTDs / energy ---

	class Keybro_SodaCan_LiftPlus: SodaCan_Kvass
	{
		scope = 2;
		displayName = "Lift Plus";
		descriptionShort = "Sharp citrus energy drink.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\sodacan_liftplus_co.paa"};
	};
	class Keybro_SodaCan_LnP: SodaCan_Cola
	{
		scope = 2;
		displayName = "L&P";
		descriptionShort = "Lemon & Paeroa.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_LNP_co.paa"};
	};
	class Keybro_SodaCan_FreshUpApple: SodaCan_Fronta
	{
		scope = 2;
		displayName = "Fresh Up Apple";
		descriptionShort = "Sparkling apple juice drink.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_freshup_apple_co.paa"};
	};
	class Keybro_SodaCan_FoxtonCreamingSoda: SodaCan_Kvass
	{
		scope = 2;
		displayName = "Foxton Fizz Creaming Soda";
		descriptionShort = "Creaming soda from Foxton.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_rasputin_kvass_foxtoncs_co.paa"};
	};
	class Keybro_SodaCan_4x: SodaCan_Kvass
	{
		scope = 2;
		displayName = "XXXX (4x)";
		descriptionShort = "Cats Piss in a Can";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_4x.paa"};
	};
	class Keybro_SodaCan_BillyMavBlack: SodaCan_Cola
	{
		scope = 2;
		displayName = "Billy Maverick black";
		descriptionShort = "Billy Maverick black can.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_billymavblack.paa"};
	};
	class Keybro_SodaCan_BillyMavBlue: SodaCan_Cola
	{
		scope = 2;
		displayName = "Billy Maverick blue";
		descriptionShort = "Billy Maverick blue can.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_billymavblue.paa"};
	};
	class Keybro_SodaCan_Codys: SodaCan_Cola
	{
		scope = 2;
		displayName = "Cody's";
		descriptionShort = "Court case in a can";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_codys.paa"};
	};
	class Keybro_SodaCan_ExportGold: SodaCan_Cola
	{
		scope = 2;
		displayName = "Export Gold";
		descriptionShort = "Export Gold lager.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_exportgold.paa"};
	};
	class Keybro_SodaCan_GreatNorthern: SodaCan_Cola
	{
		scope = 2;
		displayName = "Great Northern";
		descriptionShort = "Great Northern lager.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_greatnorthern.paa"};
	};
	class Keybro_SodaCan_Speights: SodaCan_Cola
	{
		scope = 2;
		displayName = "Speight's";
		descriptionShort = "Pride of the South.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_speights.paa"};
	};
	class Keybro_SodaCan_Steinlager: SodaCan_Cola
	{
		scope = 2;
		displayName = "Steinlager";
		descriptionShort = "Steinlager beer.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_steinlager.paa"};
	};
	class Keybro_SodaCan_Taranaki: SodaCan_Cola
	{
		scope = 2;
		displayName = "Taranaki Draught";
		descriptionShort = "Taranaki Hardore.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_tarinaki.paa"};
	};
	class Keybro_SodaCan_Tooheys: SodaCan_Cola
	{
		scope = 2;
		displayName = "Tooheys";
		descriptionShort = "Tooheys beer.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_tooheys.paa"};
	};
	class Keybro_SodaCan_Tui: SodaCan_Cola
	{
		scope = 2;
		displayName = "Tui";
		descriptionShort = "Yeah Right";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_tui.paa"};
	};
	class Keybro_SodaCan_WhiteMonster: SodaCan_Kvass
	{
		scope = 2;
		displayName = "White Monster";
		descriptionShort = "White Monster energy drink.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_wmonster.paa"};
	};
	class Keybro_SodaCan_Bundy: SodaCan_Cola
	{
		scope = 2;
		displayName = "Bundy Rum";
		descriptionShort = "Sugar Cane Champange.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_Bundy.paa"};
	};
	class Keybro_SodaCan_CarltonDry: SodaCan_Cola
	{
		scope = 2;
		displayName = "Carlton Dry";
		descriptionShort = "Carlton Dry lager.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_CarltonDry.paa"};
	};
	class Keybro_SodaCan_HR: SodaCan_Cola
	{
		scope = 2;
		displayName = "Hard Rated";
		descriptionShort = "Hard Rated alcoholic lemon.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_HR.paa"};
	};
	class Keybro_SodaCan_Smirnof: SodaCan_Cola
	{
		scope = 2;
		displayName = "Smirnoff Ice";
		descriptionShort = "Smirnoff Ice Double Black.";
		hiddenSelections[] = {"camoGround"};
		// PAA stem is Smirrnof (triple r) — matches Harri’s upload filename. Class stays Smirnof.
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_Smirrnof.paa"};
	};
	class Keybro_SodaCan_196: SodaCan_Cola
	{
		scope = 2;
		displayName = "196 Double Lemon";
		descriptionShort = "Suntory -196 double lemon.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_196.paa"};
	};
	class Keybro_SodaCan_JD: SodaCan_Cola
	{
		scope = 2;
		displayName = "Jack Daniel's & Cola";
		descriptionShort = "JD and cola in a can.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_JD.paa"};
	};
	// Scope-0 script/config parent: any future V skin (Guarana, sugarfree, …) should
	// inherit this so OnConsume applies the 5-minute stamina boost.
	class Keybro_SodaCan_VEnergyBase: SodaCan_Kvass
	{
		scope = 0;
	};
	class Keybro_SodaCan_V: Keybro_SodaCan_VEnergyBase
	{
		scope = 2;
		displayName = "V";
		descriptionShort = "V energy drink. Guarana hit. Grants a short stamina boost.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_v.paa"};
	};
	class Keybro_SodaCan_JimBeam: SodaCan_Cola
	{
		scope = 2;
		displayName = "Jim Beam & Cola";
		descriptionShort = "Jim Beam bourbon and cola.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_JimBeam.paa"};
	};
	class Keybro_SodaCan_CCDry: SodaCan_Cola
	{
		scope = 2;
		displayName = "Canadian Club & Dry";
		descriptionShort = "CC and dry ginger ale.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_CCDRY.paa"};
	};

	// --- Chips ---

	class Keybro_Chips_BluebirdReadySalted: Chips
	{
		scope = 2;
		displayName = "Bluebird Ready Salted Chips";
		descriptionShort = "Original Kiwi ready salted potato chips.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips__bluebird_salted_co.paa"};
	};
	class Keybro_Chips_BluebirdSaltVinegar: Chips
	{
		scope = 2;
		displayName = "Bluebird Salt & Vinegar Chips";
		descriptionShort = "Tangy salt and vinegar potato chips.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_bluebird_vinegar_co.paa"};
	};
	class Keybro_Chips_BluebirdChicken: Chips
	{
		scope = 2;
		displayName = "Bluebird Chicken Chips";
		descriptionShort = "Roast chicken flavoured potato chips.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_bluebird_chicken_co.paa"};
	};
	class Keybro_Chips_MunchosTomato: Chips
	{
		scope = 2;
		displayName = "Munchos Tomato";
		descriptionShort = "Munchos tomato flavoured potato crisps.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_munchos__tomato_co.paa"};
	};
	class Keybro_Chips_GrainWaves: Chips
	{
		scope = 2;
		displayName = "Grain Waves";
		descriptionShort = "Wholegrain sour cream and chives snacks.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_grain_waves_co.paa"};
	};
	class Keybro_Chips_Rashuns: Chips
	{
		scope = 2;
		displayName = "Rashuns";
		descriptionShort = "Cheese and bacon flavoured corn snacks.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_rashuns_co.paa"};
	};
	class Keybro_Chips_BurgerRings: Chips
	{
		scope = 2;
		displayName = "Burger Rings";
		descriptionShort = "Burger flavoured ring snacks.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_burger_rings_co.paa"};
	};

	// --- Crackers / biscuits ---

	class Keybro_Crackers_Shrewsbury: Crackers
	{
		scope = 2;
		displayName = "Shrewsbury cookies";
		descriptionShort = "A packet of Shrewsbury biscuits.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\crackers_shrewsbury_co.paa"};
	};
	class Keybro_Crackers_SaltedThins: Crackers
	{
		scope = 2;
		displayName = "Chocolate Thins";
		descriptionShort = "A packet of thins biscuts.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_crackers_thins_co.paa"};
	};
	class Keybro_Crackers_Shapes: Crackers
	{
		scope = 2;
		displayName = "Shapes BBQ";
		descriptionShort = "BBQ flavoured savoury crackers.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\crackers_shapes_co.paa"};
	};
	class Keybro_Crackers_CookieTime: Crackers
	{
		scope = 2;
		displayName = "Cookie Time";
		descriptionShort = "A pack of giant chocolate chip cookies.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\crackers_cookie_time_co.paa"};
	};
	class Keybro_Crackers_BurgerRings: Crackers
	{
		scope = 2;
		displayName = "Burger Rings";
		descriptionShort = "Burger flavoured ring snacks.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_BurgerRings.paa"};
	};
	class Keybro_Crackers_GrainWaves: Crackers
	{
		scope = 2;
		displayName = "Grain Waves";
		descriptionShort = "Wholegrain sour cream and chives snacks.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_GrainWaves.paa"};
	};
	class Keybro_Crackers_Rashuns: Crackers
	{
		scope = 2;
		displayName = "Rashuns";
		descriptionShort = "Cheese and bacon flavoured corn snacks.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_Rashuns.paa"};
	};
	class Keybro_Crackers_ChickenCrimpy: Crackers
	{
		scope = 2;
		displayName = "Shapes Chicken Crimpy";
		descriptionShort = "Chicken Crimpy flavoured savoury crackers.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_ChickenCrimpy.paa"};
	};
	class Keybro_Crackers_CheeseBacon: Crackers
	{
		scope = 2;
		displayName = "Shapes Cheese & Bacon";
		descriptionShort = "Cheese and bacon flavoured savoury crackers.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_Cheese&Bacon.paa"};
	};
	class Keybro_Crackers_Pizza: Crackers
	{
		scope = 2;
		displayName = "Shapes Pizza";
		descriptionShort = "Pizza flavoured savoury crackers.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_pizza.paa"};
	};
	class Keybro_Crackers_ToffeePops: Crackers
	{
		scope = 2;
		displayName = "Toffee Pops";
		descriptionShort = "A pack of Toffee Pops biscuits.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_ToffeePops.paa"};
	};

	// --- Lollies (Crackers / salted-cracker UV — not CandyBox) ---

	class Keybro_Crackers_Jetplanes: Crackers
	{
		scope = 2;
		displayName = "Pascall Jet Planes";
		descriptionShort = "A pack of Pascall Jet Planes.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Jetplanes.paa"};
	};
	class Keybro_Crackers_Minties: Crackers
	{
		scope = 2;
		displayName = "Pascall Minties";
		descriptionShort = "A pack of Pascall Minties.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Minties.paa"};
	};
	class Keybro_Crackers_WineGums: Crackers
	{
		scope = 2;
		displayName = "Pascall Wine Gums";
		descriptionShort = "A pack of Pascall Wine Gums.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\WineGums.paa"};
	};
	class Keybro_Crackers_FruitBurst: Crackers
	{
		scope = 2;
		displayName = "Pascall Fruit Burst";
		descriptionShort = "A pack of Pascall Fruit Burst.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FruitBurst.paa"};
	};
	class Keybro_Crackers_LollyScramble: Crackers
	{
		scope = 2;
		displayName = "Pascall Lolly Scramble";
		descriptionShort = "A pack of Pascall Lolly Scramble.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\LollyScramble.paa"};
	};
	class Keybro_Crackers_PineappleLumps: Crackers
	{
		scope = 2;
		displayName = "Pascall Pineapple Lumps";
		descriptionShort = "A pack of Pascall Pineapple Lumps.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\PineappleLumps.paa"};
	};
	class Keybro_Crackers_HokeyPokey: Crackers
	{
		scope = 2;
		displayName = "Hokey Pokey";
		descriptionShort = "A pack of Hokey Pokey sweets.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\HokeyPokey.paa"};
	};
	class Keybro_Crackers_MilkBottles: Crackers
	{
		scope = 2;
		displayName = "Rainbow Milk Bottles";
		descriptionShort = "A pack of Rainbow Milk Bottles.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\MilkBottles.paa"};
	};
	class Keybro_Crackers_Milkshakes: Crackers
	{
		scope = 2;
		displayName = "Pascall Milk Shakes";
		descriptionShort = "A pack of Pascall Milk Shakes.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Milkshakes.paa"};
	};
	class Keybro_Crackers_TangyFruits: Crackers
	{
		scope = 2;
		displayName = "Pascall Tangy Fruits";
		descriptionShort = "A pack of Pascall Tangy Fruits. Library source: media/food-drink/food/lollies/tangy-fruits/.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\TangyFruits.paa"};
	};
	class Keybro_Crackers_Spaceman: Crackers
	{
		scope = 2;
		displayName = "Spaceman Candy Sticks";
		descriptionShort = "A pack of Spaceman candy sticks. Library source: media/food-drink/food/lollies/spaceman/.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_Spaceman.paa"};
	};

	// --- Staples ---

	class Keybro_Rice_Risotto: Rice
	{
		scope = 2;
		displayName = "Rice Risotto";
		descriptionShort = "Arborio rice for a creamy risotto. Cook it in a pot with water.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\rice_risotto_co.paa"};
	};
	class Keybro_PowderedMilk_Anchor: PowderedMilk
	{
		scope = 2;
		displayName = "Anchor Milk Powder";
		descriptionShort = "Anchor whole milk powder. Mix it with water.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\powdered_milk__anchor_co.paa"};
	};
	class Keybro_Honey_Manuka: Honey
	{
		scope = 2;
		displayName = "Mānuka Honey";
		descriptionShort = "A jar of mānuka honey.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\honey_manuka_ca.paa"};
	};
	class Keybro_Cereal_Weetbix: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Weet-Bix";
		descriptionShort = "A box of Weet-Bix. Breakfast of champions, or whatever's left.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\weetbix.paa"};
	};
	class Keybro_Cereal_HoneyPuffs: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Honey Puffs";
		descriptionShort = "A box of Honey Puffs cereal.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_HoneyPuff.paa"};
	};
	class Keybro_Cereal_Milo: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Milo Cereal";
		descriptionShort = "A box of Milo cereal.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_Milo.paa"};
	};
	class Keybro_Cereal_NutriGrain: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Nutri-Grain";
		descriptionShort = "A box of Nutri-Grain cereal.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_NUTRIGRAIN.paa"};
	};
	class Keybro_Cereal_RiceCrispies: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Rice Bubbles";
		descriptionShort = "A box of Rice Bubbles cereal.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\RiceCrispies.paa"};
	};

	// --- Zagorky ---

	class Keybro_Zagorky_CM: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Creamy Milk";
		descriptionShort = "There's a reason we call it creamy. Experience our 33% cocoa Creamy Milk chocolate crafted from Ghana's finest cocoa and refined 5 times for utter smoothness.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_cm.paa"};
	};
	class Keybro_Zagorky_DarkW: Zagorky
	{
		scope = 2;
		displayName = "Dark Ghana";
		descriptionShort = "Our dark family secret. The finest Ghanaian cocoa beans, batch-roasted to create a beautifully bitter 72% dark chocolate.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_DarkW.paa"};
	};
	class Keybro_Zagorky_PS: ZagorkyPeanuts
	{
		scope = 2;
		displayName = "Peanut Slab";
		descriptionShort = "Take a walk down memory lane with our iconic, original Peanut Slab recipe! Crunchy roasted peanuts surrounded by our smooth 33% cocoa milk chocolate.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_PS.paa"};
	};
	class Keybro_Zagorky_TimTam: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Tim Tam";
		descriptionShort = "A pack of Tim Tams. Don't do the Tim Tam Slam with muddy water.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\timtam.paa"};
	};
	class Keybro_Zagorky_CherryRipe: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Cherry Ripe";
		descriptionShort = "Cherry Ripe. Coconut, cherry and dark chocolate.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_CherryRipe.paa"};
	};

	// --- Tins (closed + opened keep the same label) ---

	class Keybro_Can_Whiskers: CatFoodCan
	{
		scope = 2;
		displayName = "Whiskers";
		descriptionShort = "Whiskers cat food. 250 g.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FoodCan_250g_whiskers_cat_CO.paa"};
	};
	class Keybro_Can_Whiskers_Opened: CatFoodCan_Opened
	{
		scope = 2;
		displayName = "Whiskers";
		descriptionShort = "Whiskers cat food. 250 g.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FoodCan_250g_whiskers_cat_CO.paa"};
	};
	class Keybro_Can_HellersBacon: TacticalBaconCan
	{
		scope = 2;
		displayName = "Hellers Bacon";
		descriptionShort = "Hellers streaky bacon in a tin.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tactical_bacon_hellers_co.paa"};
	};
	class Keybro_Can_HellersBacon_Opened: TacticalBaconCan_Opened
	{
		scope = 2;
		displayName = "Hellers Bacon";
		descriptionShort = "Hellers streaky bacon in a tin.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tactical_bacon_hellers_co.paa"};
	};
	class Keybro_Can_SealordTuna: TunaCan
	{
		scope = 2;
		displayName = "Sealord Tuna";
		descriptionShort = "Sealord tuna chunks in spring water.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tuna_sealord_co.paa"};
	};
	class Keybro_Can_SealordTuna_Opened: TunaCan_Opened
	{
		scope = 2;
		displayName = "Sealord Tuna";
		descriptionShort = "Sealord tuna chunks in spring water.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tuna_sealord_co.paa"};
	};
	class Keybro_Can_PamsSardines: SardinesCan
	{
		scope = 2;
		displayName = "Pams Sardines";
		descriptionShort = "Pams sardines in soybean oil.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\sardines_pams_co.paa"};
	};
	class Keybro_Can_PamsSardines_Opened: SardinesCan_Opened
	{
		scope = 2;
		displayName = "Pams Sardines";
		descriptionShort = "Pams sardines in soybean oil.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\sardines_pams_co.paa"};
	};
	class Keybro_Can_WattiesPeaches: PeachesCan
	{
		scope = 2;
		displayName = "Wattie's Peaches";
		descriptionShort = "Wattie's peaches in syrup.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_peaches_watties.paa"};
	};
	class Keybro_Can_WattiesPeaches_Opened: PeachesCan_Opened
	{
		scope = 2;
		displayName = "Wattie's Peaches";
		descriptionShort = "Wattie's peaches in syrup.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_peaches_watties.paa"};
	};
	class Keybro_Can_PamsFruitSalad: PeachesCan
	{
		scope = 2;
		displayName = "Pam's Fruit Salad";
		descriptionShort = "Pam's fruit salad in syrup.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_Fruitsalad.paa"};
	};
	class Keybro_Can_PamsFruitSalad_Opened: PeachesCan_Opened
	{
		scope = 2;
		displayName = "Pam's Fruit Salad";
		descriptionShort = "Pam's fruit salad in syrup.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_Fruitsalad.paa"};
	};
	class Keybro_Can_WattiesBeans: BakedBeansCan
	{
		scope = 2;
		displayName = "Wattie's Baked Beans";
		descriptionShort = "Wattie's baked beans in tomato sauce.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\watties_beans.paa"};
	};
	class Keybro_Can_WattiesBeans_Opened: BakedBeansCan_Opened
	{
		scope = 2;
		displayName = "Wattie's Baked Beans";
		descriptionShort = "Wattie's baked beans in tomato sauce.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\watties_beans.paa"};
	};
	class Keybro_Can_WattiesSpaghetti: SpaghettiCan
	{
		scope = 2;
		displayName = "Wattie's Spaghetti";
		descriptionShort = "Wattie's spaghetti in tomato sauce.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_wattiesspag.paa"};
	};
	class Keybro_Can_WattiesSpaghetti_Opened: SpaghettiCan_Opened
	{
		scope = 2;
		displayName = "Wattie's Spaghetti";
		descriptionShort = "Wattie's spaghetti in tomato sauce.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_wattiesspag.paa"};
	};
	class Keybro_Can_PB: UnknownFoodCan
	{
		scope = 2;
		displayName = "Peanut Butter";
		descriptionShort = "A tin of peanut butter. Spread it on something.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_PB.paa"};
	};
	class Keybro_Can_PB_Opened: UnknownFoodCan_Opened
	{
		scope = 2;
		displayName = "Peanut Butter";
		descriptionShort = "A tin of peanut butter. Spread it on something.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_PB.paa"};
	};
	class Keybro_Can_Tux: DogFoodCan
	{
		scope = 2;
		displayName = "Tux Dog Food";
		descriptionShort = "Tux dog food. 250 g.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FoodCan_250g_TUX_CO.paa"};
	};
	class Keybro_Can_Tux_Opened: DogFoodCan_Opened
	{
		scope = 2;
		displayName = "Tux Dog Food";
		descriptionShort = "Tux dog food. 250 g.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FoodCan_250g_TUX_CO.paa"};
	};
};
