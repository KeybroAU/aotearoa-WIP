// KeybrosKiwiKai. The .paa files live in data\. The .png files beside this config are not packed.
// Soda cans, chip bags, cracker packs, zagorky and tins use camoGround. Rice, milk powder, honey and cereal use zbytek.
// Ready Salted, Munchos, and Anchor milk keep a double underscore in the PAA filename (chips__/powdered_milk__…).
// Smirnof class stays Keybro_SodaCan_Smirnof; its PAA file is SodaCan_Smirrnof.paa (triple r, Harri upload name).
// Full PAA set: every texture in Harri's data folder maps to a Keybro_ class below.
// Lolly packs + salted_* snack packs use Crackers (salted-cracker UV), not CandyBox.
// TangyFruits.paa: convert from Library media/food-drink/food/lollies/ if missing.
// zagorky_Spaceman.paa (Keybro_Zagorky_Spaceman): convert from Library media/food-drink/food/lollies/spaceman/ if missing.
// KEY-89: P0+P1 shortlist classes added; PAAs often Desktop-dropped (see data/README.md). No & in new PAA names.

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
			"Keybro_Cereal_HoneyPuffs",
			"Keybro_Cereal_Milo",
			"Keybro_Cereal_NutriGrain",
			"Keybro_Cereal_RiceCrispies",
			"Keybro_Zagorky_CherryRipe",
			"Keybro_Zagorky_Spaceman",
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
			"Keybro_Can_PB_Opened",
			"Keybro_Marmalade_Vegemite",
			"Keybro_Marmalade_MarmiteNZ",
			"Keybro_SodaCan_BundabergGingerBeer",
			"Keybro_SodaCan_VB",
			"Keybro_SodaCan_JamesonDryLime",
			"Keybro_SodaCan_VGuarana",
			"Keybro_SodaCan_CoronaExtra",
			"Keybro_SodaCan_TooheysNew",
			"Keybro_Honey_ChelseaGoldenSyrup",
			"Keybro_Marmalade_Promite",
			"Keybro_Marmalade_Bonox",
			"Keybro_Chips_Cheezels",
			"Keybro_Chips_TwistiesCheese",
			"Keybro_Chips_ThinsLightTangy",
			"Keybro_Chips_DoritosCheeseSupreme",
			"Keybro_Chips_CCsDutchCheese",
			"Keybro_Crackers_Gingernuts",
			"Keybro_Crackers_SuperWine",
			"Keybro_Crackers_ScotchFinger",
			"Keybro_Crackers_IcedVoVo",
			"Keybro_Crackers_CabinBread",
			"Keybro_Crackers_VitaWeat",
			"Keybro_Zagorky_Crunchie",
			"Keybro_Zagorky_Flake",
			"Keybro_Zagorky_Picnic",
			"Keybro_Zagorky_VioletCrumble",
			"Keybro_Zagorky_AeroMint",
			"Keybro_Zagorky_CaramelloKoala",
			"Keybro_Zagorky_Hazella",
			"Keybro_Cereal_CocoPops",
			"Keybro_Cereal_CornFlakes",
			"Keybro_Cereal_SkippyCornflakes",
			"Keybro_Cereal_SultanaBran",
			"Keybro_SodaCan_Mother",
			"Keybro_SodaCan_Solo",
			"Keybro_SodaCan_Passiona",
			"Keybro_SodaCan_SchweppesLemonade",
			"Keybro_SodaCan_PoweradeMountainBlast",
			"Keybro_SodaCan_LionRed",
			"Keybro_SodaCan_MonteithsOriginal",
			"Keybro_SodaCan_Woodstock",
			"Keybro_SodaCan_UDLVodkaRush",
			"Keybro_SodaCan_HahnSuperDry",
			"Keybro_Can_WattiesCreamedCorn",
			"Keybro_Can_WattiesCreamedCorn_Opened",
			"Keybro_Can_WattiesTomatoes",
			"Keybro_Can_WattiesTomatoes_Opened",
			"Keybro_Can_WattiesCreamedRice",
			"Keybro_Can_WattiesCreamedRice_Opened",
			"Keybro_Can_JohnWestTuna",
			"Keybro_Can_JohnWestTuna_Opened",
			"Keybro_Can_PalmCornedBeef",
			"Keybro_Can_PalmCornedBeef_Opened",
			"Keybro_Can_Spam",
			"Keybro_Can_Spam_Opened",
			"Keybro_PowderedMilk_Carnation",
			"Keybro_Rice_SunRice",
			"Keybro_Crackers_Jaffas",
			"Keybro_Crackers_AllensPartyMix",
			"Keybro_Crackers_Chicos",
			"Keybro_Crackers_SpearmintLeaves",
			"Keybro_Crackers_Fantales",
			"Keybro_Crackers_Clinkers"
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
	class Marmalade;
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
		descriptionShort = "Citrus energy drink for when flat whites stop working. Sharp enough to wake the dead - or you.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\sodacan_liftplus_co.paa"};
	};
	class Keybro_SodaCan_LnP: SodaCan_Cola
	{
		scope = 2;
		displayName = "L&P";
		descriptionShort = "World Famous in New Zealand lemon soft drink. Great with fish and chips. Yeah, that slogan still works.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_LNP_co.paa"};
	};
	class Keybro_SodaCan_FreshUpApple: SodaCan_Fronta
	{
		scope = 2;
		displayName = "Fresh Up Apple";
		descriptionShort = "Crisp apple juice drink with no-nonsense thirst quenching. Basically an orchard in a can.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_freshup_apple_co.paa"};
	};
	class Keybro_SodaCan_FoxtonCreamingSoda: SodaCan_Kvass
	{
		scope = 2;
		displayName = "Foxton Fizz Creaming Soda";
		descriptionShort = "Foxton Fizz creaming soda - locally bottled since 1918. Vanilla-sweet, small-town famous.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_rasputin_kvass_foxtoncs_co.paa"};
	};
	class Keybro_SodaCan_4x: SodaCan_Kvass
	{
		scope = 2;
		displayName = "XXXX";
		descriptionShort = "XXXX lager from Queensland. Affectionately known as cats piss in a can - still goes down.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_4x.paa"};
	};
	class Keybro_SodaCan_BillyMavBlack: SodaCan_Cola
	{
		scope = 2;
		displayName = "Billy Maverick Black";
		descriptionShort = "Billy Maverick 7% bourbon and cola. No-nonsense Kentucky bourbon blended just right for the fridge.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_billymavblack.paa"};
	};
	class Keybro_SodaCan_BillyMavBlue: SodaCan_Cola
	{
		scope = 2;
		displayName = "Billy Maverick Blue";
		descriptionShort = "Billy Maverick bourbon and cola in the blue can. Same no-nonsense hit, different paint job.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_billymavblue.paa"};
	};
	class Keybro_SodaCan_Codys: SodaCan_Cola
	{
		scope = 2;
		displayName = "Cody's";
		descriptionShort = "Cody's 7% bourbon and cola. Court case in a can - plea bargain optional.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_codys.paa"};
	};
	class Keybro_SodaCan_ExportGold: SodaCan_Cola
	{
		scope = 2;
		displayName = "Export Gold";
		descriptionShort = "DB Export Gold - crisp, sessionable NZ lager. Barbecue fuel since the 80s.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_exportgold.paa"};
	};
	class Keybro_SodaCan_GreatNorthern: SodaCan_Cola
	{
		scope = 2;
		displayName = "Great Northern";
		descriptionShort = "Great Northern Super Crisp lager. Mid-strength, midweek, mid-conversation.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_greatnorthern.paa"};
	};
	class Keybro_SodaCan_Speights: SodaCan_Cola
	{
		scope = 2;
		displayName = "Speight's";
		descriptionShort = "Speight's Gold Medal Ale - Pride of the South. One in five beers sold, zero chill about Dunedin.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_speights.paa"};
	};
	class Keybro_SodaCan_Steinlager: SodaCan_Cola
	{
		scope = 2;
		displayName = "Steinlager";
		descriptionShort = "Steinlager Classic - NZ's export lager and All Blacks sponsor juice. Ice cold or don't bother.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_steinlager.paa"};
	};
	class Keybro_SodaCan_Taranaki: SodaCan_Cola
	{
		scope = 2;
		displayName = "Taranaki Draught";
		descriptionShort = "Taranaki Draught for hardcore locals. Mountain views optional; can required.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_tarinaki.paa"};
	};
	class Keybro_SodaCan_Tooheys: SodaCan_Cola
	{
		scope = 2;
		displayName = "Tooheys Extra Dry";
		descriptionShort = "Tooheys Extra Dry - crisp Aussie lager. Dry enough to pretend you're sophisticated.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_tooheys.paa"};
	};
	class Keybro_SodaCan_Tui: SodaCan_Cola
	{
		scope = 2;
		displayName = "Tui";
		descriptionShort = "Tui East India Pale Ale (it's a lager - Yeah Right.). Pub classic from Mangatainoka.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_tui.paa"};
	};
	class Keybro_SodaCan_WhiteMonster: SodaCan_Kvass
	{
		scope = 2;
		displayName = "Monster Energy Ultra White";
		descriptionShort = "Monster Energy Ultra White - zero sugar, maximum buzz. Your teeth will thank you later. Maybe.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_wmonster.paa"};
	};
	class Keybro_SodaCan_Bundy: SodaCan_Cola
	{
		scope = 2;
		displayName = "Bundaberg Rum & Cola";
		descriptionShort = "Bundaberg Rum & Cola. Sugar cane champagne for when the night's already a write-off.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_Bundy.paa"};
	};
	class Keybro_SodaCan_CarltonDry: SodaCan_Cola
	{
		scope = 2;
		displayName = "Carlton Dry";
		descriptionShort = "Carlton Dry - crisp Aussie lager. Dry by name, dryer by the third one.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_CarltonDry.paa"};
	};
	class Keybro_SodaCan_HR: SodaCan_Cola
	{
		scope = 2;
		displayName = "Hard Rated";
		descriptionShort = "Hard Rated alcoholic lemon. 6% citrus RTD that tastes like summer and poor decisions.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_HR.paa"};
	};
	class Keybro_SodaCan_Smirnof: SodaCan_Cola
	{
		scope = 2;
		displayName = "Smirnoff Ice";
		descriptionShort = "Smirnoff Ice Double Black - vodka soda RTD at 7%. Double black, zero subtlety.";
		hiddenSelections[] = {"camoGround"};
		// PAA stem is Smirrnof (triple r) — matches Harri’s upload filename. Class stays Smirnof.
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_Smirrnof.paa"};
	};
	class Keybro_SodaCan_196: SodaCan_Cola
	{
		scope = 2;
		displayName = "196 Double Lemon";
		descriptionShort = "Suntory -196 Double Lemon. Vodka, shochu and soda with a frozen lemon punch.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_196.paa"};
	};
	class Keybro_SodaCan_JD: SodaCan_Cola
	{
		scope = 2;
		displayName = "Jack Daniel's & Cola";
		descriptionShort = "Jack Daniel's & Cola in a can. Tennessee whiskey, cola, and fewer glasses to wash.";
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
		descriptionShort = "NZ's favourite guarana energy drink - mid-afternoon wake-up call. Grants a short stamina boost. Hydrate or die trying.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_v.paa"};
	};
	class Keybro_SodaCan_JimBeam: SodaCan_Cola
	{
		scope = 2;
		displayName = "Jim Beam & Cola";
		descriptionShort = "Jim Beam Bourbon & Cola. Kentucky bourbon meets cola - barbecue in liquid form.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_JimBeam.paa"};
	};
	class Keybro_SodaCan_CCDry: SodaCan_Cola
	{
		scope = 2;
		displayName = "Canadian Club & Dry";
		descriptionShort = "Canadian Club & Dry ginger ale. Smooth whisky RTD for when bourbon feels too loud.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_CCDRY.paa"};
	};

	// --- Chips ---

	class Keybro_Chips_BluebirdReadySalted: Chips
	{
		scope = 2;
		displayName = "Bluebird Ready Salted Chips";
		descriptionShort = "Bluebird Originals Ready Salted - 100% NZ potatoes, big crispy crunch. Free the Bird.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips__bluebird_salted_co.paa"};
	};
	class Keybro_Chips_BluebirdSaltVinegar: Chips
	{
		scope = 2;
		displayName = "Bluebird Salt & Vinegar Chips";
		descriptionShort = "Bluebird Salt & Vinegar - tangy enough to make your face do that thing. Worth it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_bluebird_vinegar_co.paa"};
	};
	class Keybro_Chips_BluebirdChicken: Chips
	{
		scope = 2;
		displayName = "Bluebird Chicken Chips";
		descriptionShort = "Bluebird Chicken - roast-chicken flavoured chips. Tastes like Sunday lunch without the dishes.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_bluebird_chicken_co.paa"};
	};
	class Keybro_Chips_MunchosTomato: Chips
	{
		scope = 2;
		displayName = "Munchos Tomato";
		descriptionShort = "Munchos Tomato - light crisps with a tomato punch. Bag empties suspiciously fast.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_munchos__tomato_co.paa"};
	};
	class Keybro_Chips_GrainWaves: Chips
	{
		scope = 2;
		displayName = "Grain Waves";
		descriptionShort = "Grain Waves Sour Cream & Chives - wholegrain waves for when you want chips but also dignity.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_grain_waves_co.paa"};
	};
	class Keybro_Chips_Rashuns: Chips
	{
		scope = 2;
		displayName = "Rashuns";
		descriptionShort = "Rashuns - cheese and bacon corn snacks. Finger-dust gold; dignity optional.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_rashuns_co.paa"};
	};
	class Keybro_Chips_BurgerRings: Chips
	{
		scope = 2;
		displayName = "Burger Rings";
		descriptionShort = "Burger Rings - crunchy corn rings with full-on burger flavour. No bun, no problem.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_burger_rings_co.paa"};
	};

	// --- Crackers / biscuits ---

	class Keybro_Crackers_Shrewsbury: Crackers
	{
		scope = 2;
		displayName = "Griffin's Shrewsbury";
		descriptionShort = "Griffin's Shrewsbury biscuits - classic shortbread-style treat. Nana would approve.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\crackers_shrewsbury_co.paa"};
	};
	class Keybro_Crackers_SaltedThins: Crackers
	{
		scope = 2;
		displayName = "Griffin's Chocolate Thins";
		descriptionShort = "Griffin's Chocolate Thins - thin chocolate biscuits. Crisp, sweet, dangerously moreish.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_crackers_thins_co.paa"};
	};
	class Keybro_Crackers_Shapes: Crackers
	{
		scope = 2;
		displayName = "Shapes BBQ";
		descriptionShort = "Arnott's Shapes BBQ - thicker-than-chips savoury crackers. BBQ flavour, zero grill required.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\crackers_shapes_co.paa"};
	};
	class Keybro_Crackers_CookieTime: Crackers
	{
		scope = 2;
		displayName = "Cookie Time";
		descriptionShort = "Cookie Time giant chocolate chunk cookies. NZ's favourite cookie - basically a meal.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\crackers_cookie_time_co.paa"};
	};
	class Keybro_Crackers_BurgerRings: Crackers
	{
		scope = 2;
		displayName = "Burger Rings";
		descriptionShort = "Burger Rings - crunchy corn rings with full-on burger flavour. No bun, no problem.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_BurgerRings.paa"};
	};
	class Keybro_Crackers_GrainWaves: Crackers
	{
		scope = 2;
		displayName = "Grain Waves";
		descriptionShort = "Grain Waves Sour Cream & Chives - wholegrain waves for when you want chips but also dignity.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_GrainWaves.paa"};
	};
	class Keybro_Crackers_Rashuns: Crackers
	{
		scope = 2;
		displayName = "Rashuns";
		descriptionShort = "Rashuns - cheese and bacon corn snacks. Finger-dust gold; dignity optional.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_Rashuns.paa"};
	};
	class Keybro_Crackers_ChickenCrimpy: Crackers
	{
		scope = 2;
		displayName = "Shapes Chicken Crimpy";
		descriptionShort = "Arnott's Shapes Chicken Crimpy - savoury crackers with chicken seasoning. Lunchbox legend.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_ChickenCrimpy.paa"};
	};
	class Keybro_Crackers_CheeseBacon: Crackers
	{
		scope = 2;
		displayName = "Shapes Cheese & Bacon";
		descriptionShort = "Arnott's Shapes Cheese & Bacon - savoury crackers that taste like a fry-up in a box.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_CheeseBacon.paa"};
	};
	class Keybro_Crackers_Pizza: Crackers
	{
		scope = 2;
		displayName = "Shapes Pizza";
		descriptionShort = "Arnott's Shapes Pizza - pizza-flavoured savoury crackers. Delivery fees: zero.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_pizza.paa"};
	};
	class Keybro_Crackers_ToffeePops: Crackers
	{
		scope = 2;
		displayName = "Toffee Pops";
		descriptionShort = "Griffin's Toffee Pops - biscuit base, toffee, chocolate. One is never enough. Proven science.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_ToffeePops.paa"};
	};

	// --- Lollies (Crackers / salted-cracker UV — not CandyBox) ---

	class Keybro_Crackers_Jetplanes: Crackers
	{
		scope = 2;
		displayName = "Pascall Jet Planes";
		descriptionShort = "Pascall Jet Planes - firm fruit gummies shaped like fighter jets. Takeoff optional.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Jetplanes.paa"};
	};
	class Keybro_Crackers_Minties: Crackers
	{
		scope = 2;
		displayName = "Pascall Minties";
		descriptionShort = "Pascall Minties - stretchy mint chews that freshen breath and ruin dental work. Worth it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Minties.paa"};
	};
	class Keybro_Crackers_WineGums: Crackers
	{
		scope = 2;
		displayName = "Pascall Wine Gums";
		descriptionShort = "Pascall Wine Gums with real fruit juice. Zero wine, maximum chew. Adults-only vibes for kids.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\WineGums.paa"};
	};
	class Keybro_Crackers_FruitBurst: Crackers
	{
		scope = 2;
		displayName = "Pascall Fruit Burst";
		descriptionShort = "Pascall Fruit Burst - soft fruit jellies that explode with juice. Sticky fingers guaranteed.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FruitBurst.paa"};
	};
	class Keybro_Crackers_LollyScramble: Crackers
	{
		scope = 2;
		displayName = "Pascall Lolly Scramble";
		descriptionShort = "Pascall Lolly Scramble - mixed bag chaos. Birthday party fuel for survivors of all ages.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\LollyScramble.paa"};
	};
	class Keybro_Crackers_PineappleLumps: Crackers
	{
		scope = 2;
		displayName = "Pascall Pineapple Lumps";
		descriptionShort = "Pascall Pineapple Lumps - chewy pineapple centres in chocolate. Kiwi icon. Controversially delicious.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\PineappleLumps.paa"};
	};
	class Keybro_Crackers_HokeyPokey: Crackers
	{
		scope = 2;
		displayName = "Hokey Pokey";
		descriptionShort = "Hokey Pokey sweets - honeycomb crunch in chocolate. Like the ice cream, but pocketable.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\HokeyPokey.paa"};
	};
	class Keybro_Crackers_MilkBottles: Crackers
	{
		scope = 2;
		displayName = "Rainbow Milk Bottles";
		descriptionShort = "Rainbow Milk Bottles - soft milk-flavoured bottles. Creamy dairy nostalgia, zero fridge needed.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\MilkBottles.paa"};
	};
	class Keybro_Crackers_Milkshakes: Crackers
	{
		scope = 2;
		displayName = "Pascall Milk Shakes";
		descriptionShort = "Pascall Milk Shakes - vanilla milk toffees with real milk. Shake optional; chew mandatory.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Milkshakes.paa"};
	};
	class Keybro_Crackers_TangyFruits: Crackers
	{
		scope = 2;
		displayName = "Pascall Tangy Fruits";
		descriptionShort = "Pascall Tangy Fruits - bright fruit-flavoured rounds with a sharp kick. Dairy classic, still cheeky.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\TangyFruits.paa"};
	};

	// --- Staples ---

	class Keybro_Rice_Risotto: Rice
	{
		scope = 2;
		displayName = "Rice Risotto";
		descriptionShort = "Arborio rice for creamy risotto. Cook it in a pot with water - fancy camping, unlocked.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\rice_risotto_co.paa"};
	};
	class Keybro_PowderedMilk_Anchor: PowderedMilk
	{
		scope = 2;
		displayName = "Anchor Milk Powder";
		descriptionShort = "Anchor whole milk powder. Mix with water for instant dairy. Cows not included.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\powdered_milk__anchor_co.paa"};
	};
	class Keybro_Honey_Manuka: Honey
	{
		scope = 2;
		displayName = "Manuka Honey";
		descriptionShort = "Manuka honey - NZ bush gold in a jar. Expensive enough that zombies respect it.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\honey_manuka_ca.paa"};
	};
	class Keybro_Cereal_Weetbix: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Weet-Bix";
		descriptionShort = "Weet-Bix - breakfast of champions, or whatever's left. Add milk. Or don't. Survive either way.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\weetbix.paa"};
	};
	class Keybro_Cereal_HoneyPuffs: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Honey Puffs";
		descriptionShort = "Honey Puffs - puffed wheat coated in honey. Sweet enough to bribe a hungover morning.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_HoneyPuff.paa"};
	};
	class Keybro_Cereal_Milo: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Milo Cereal";
		descriptionShort = "Milo cereal - malted chocolate crunch. Breakfast that tastes like after-school.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_Milo.paa"};
	};
	class Keybro_Cereal_NutriGrain: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Nutri-Grain";
		descriptionShort = "Nutri-Grain - iron man cereal. Feels athletic until you eat the whole box.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_NUTRIGRAIN.paa"};
	};
	class Keybro_Cereal_RiceCrispies: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Rice Bubbles";
		descriptionShort = "Rice Bubbles - puffed rice that snaps, crackles and pops. Soundtrack sold separately.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\RiceCrispies.paa"};
	};

	// --- Zagorky ---

	class Keybro_Zagorky_CM: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Whittaker's Creamy Milk";
		descriptionShort = "Whittaker's Creamy Milk - 33% cocoa, refined five times. There's a reason they call it creamy.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_cm.paa"};
	};
	class Keybro_Zagorky_DarkW: Zagorky
	{
		scope = 2;
		displayName = "Whittaker's Dark Ghana";
		descriptionShort = "Whittaker's Dark Ghana - 72% cocoa, beautifully bitter. For when milk chocolate feels too soft.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_DarkW.paa"};
	};
	class Keybro_Zagorky_PS: ZagorkyPeanuts
	{
		scope = 2;
		displayName = "Whittaker's Peanut Slab";
		descriptionShort = "Whittaker's Peanut Slab - crunchy roasted peanuts in creamy milk chocolate. Memory lane, edible.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_PS.paa"};
	};
	class Keybro_Zagorky_TimTam: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Tim Tam";
		descriptionShort = "Arnott's Tim Tams - chocolate biscuit, cream filling. Don't Tim Tam Slam with muddy water.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\timtam.paa"};
	};
	class Keybro_Zagorky_CherryRipe: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Cherry Ripe";
		descriptionShort = "Cherry Ripe - cherry and coconut wrapped in dark chocolate. Divisive. Delicious. Defend it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_CherryRipe.paa"};
	};
	class Keybro_Zagorky_Spaceman: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Spaceman Candy Sticks";
		descriptionShort = "Spaceman candy sticks - original-flavour sticks in a novelty box. Funky little dude still on watch.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_Spaceman.paa"};
	};

	// --- Tins (closed + opened keep the same label) ---

	class Keybro_Can_Whiskers: CatFoodCan
	{
		scope = 2;
		displayName = "Whiskers";
		descriptionShort = "Whiskers cat food, 250 g. The cat will judge you if you eat it. The cat is right.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FoodCan_250g_whiskers_cat_CO.paa"};
	};
	class Keybro_Can_Whiskers_Opened: CatFoodCan_Opened
	{
		scope = 2;
		displayName = "Whiskers";
		descriptionShort = "Whiskers cat food, 250 g. The cat will judge you if you eat it. The cat is right.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FoodCan_250g_whiskers_cat_CO.paa"};
	};
	class Keybro_Can_HellersBacon: TacticalBaconCan
	{
		scope = 2;
		displayName = "Hellers Bacon";
		descriptionShort = "Hellers streaky bacon in a tin. Breakfast of champions who don't own a fridge.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tactical_bacon_hellers_co.paa"};
	};
	class Keybro_Can_HellersBacon_Opened: TacticalBaconCan_Opened
	{
		scope = 2;
		displayName = "Hellers Bacon";
		descriptionShort = "Hellers streaky bacon in a tin. Breakfast of champions who don't own a fridge.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tactical_bacon_hellers_co.paa"};
	};
	class Keybro_Can_SealordTuna: TunaCan
	{
		scope = 2;
		displayName = "Sealord Tuna";
		descriptionShort = "Sealord tuna chunks in spring water. NZ caught, pantry ready, sandwich destiny.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tuna_sealord_co.paa"};
	};
	class Keybro_Can_SealordTuna_Opened: TunaCan_Opened
	{
		scope = 2;
		displayName = "Sealord Tuna";
		descriptionShort = "Sealord tuna chunks in spring water. NZ caught, pantry ready, sandwich destiny.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tuna_sealord_co.paa"};
	};
	class Keybro_Can_PamsSardines: SardinesCan
	{
		scope = 2;
		displayName = "Pams Sardines";
		descriptionShort = "Pam's sardines in soybean oil. Budget coastal protein. Breath mints sold separately.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\sardines_pams_co.paa"};
	};
	class Keybro_Can_PamsSardines_Opened: SardinesCan_Opened
	{
		scope = 2;
		displayName = "Pams Sardines";
		descriptionShort = "Pam's sardines in soybean oil. Budget coastal protein. Breath mints sold separately.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\sardines_pams_co.paa"};
	};
	class Keybro_Can_WattiesPeaches: PeachesCan
	{
		scope = 2;
		displayName = "Wattie's Peaches";
		descriptionShort = "Wattie's peaches in syrup - sweet Hawke's Bay fruit. Dessert without the baking.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_peaches_watties.paa"};
	};
	class Keybro_Can_WattiesPeaches_Opened: PeachesCan_Opened
	{
		scope = 2;
		displayName = "Wattie's Peaches";
		descriptionShort = "Wattie's peaches in syrup - sweet Hawke's Bay fruit. Dessert without the baking.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_peaches_watties.paa"};
	};
	class Keybro_Can_PamsFruitSalad: PeachesCan
	{
		scope = 2;
		displayName = "Pam's Fruit Salad";
		descriptionShort = "Pam's fruit salad in syrup - peaches, pears and mates in a tin. Ice cream optional.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_Fruitsalad.paa"};
	};
	class Keybro_Can_PamsFruitSalad_Opened: PeachesCan_Opened
	{
		scope = 2;
		displayName = "Pam's Fruit Salad";
		descriptionShort = "Pam's fruit salad in syrup - peaches, pears and mates in a tin. Ice cream optional.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_Fruitsalad.paa"};
	};
	class Keybro_Can_WattiesBeans: BakedBeansCan
	{
		scope = 2;
		displayName = "Wattie's Baked Beans";
		descriptionShort = "Wattie's baked beans in tomato sauce. Cheese toastie fuel. National treasure status pending.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\watties_beans.paa"};
	};
	class Keybro_Can_WattiesBeans_Opened: BakedBeansCan_Opened
	{
		scope = 2;
		displayName = "Wattie's Baked Beans";
		descriptionShort = "Wattie's baked beans in tomato sauce. Cheese toastie fuel. National treasure status pending.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\watties_beans.paa"};
	};
	class Keybro_Can_WattiesSpaghetti: SpaghettiCan
	{
		scope = 2;
		displayName = "Wattie's Spaghetti";
		descriptionShort = "Wattie's spaghetti in tomato sauce. Kids' meal, adults' comfort, survivors' gold.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_wattiesspag.paa"};
	};
	class Keybro_Can_WattiesSpaghetti_Opened: SpaghettiCan_Opened
	{
		scope = 2;
		displayName = "Wattie's Spaghetti";
		descriptionShort = "Wattie's spaghetti in tomato sauce. Kids' meal, adults' comfort, survivors' gold.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_wattiesspag.paa"};
	};
	class Keybro_Can_PB: UnknownFoodCan
	{
		scope = 2;
		displayName = "Peanut Butter";
		descriptionShort = "Peanut butter in a tin. Spread it on something. Or just a spoon. We get it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_PB.paa"};
	};
	class Keybro_Can_PB_Opened: UnknownFoodCan_Opened
	{
		scope = 2;
		displayName = "Peanut Butter";
		descriptionShort = "Peanut butter in a tin. Spread it on something. Or just a spoon. We get it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_PB.paa"};
	};
	class Keybro_Can_Tux: DogFoodCan
	{
		scope = 2;
		displayName = "Tux Dog Food";
		descriptionShort = "Tux dog food, 250 g. Good boy rations. You are not the good boy. Probably.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FoodCan_250g_TUX_CO.paa"};
	};
	class Keybro_Can_Tux_Opened: DogFoodCan_Opened
	{
		scope = 2;
		displayName = "Tux Dog Food";
		descriptionShort = "Tux dog food, 250 g. Good boy rations. You are not the good boy. Probably.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\FoodCan_250g_TUX_CO.paa"};
	};

	// --- KEY-89 P0+P1 shortlist (real pack art / agreed PAA names) ---

	// --- P0 spreads (Marmalade) ---
	class Keybro_Marmalade_Vegemite: Marmalade
	{
		scope = 2;
		displayName = "Vegemite";
		descriptionShort = "Vegemite - Australian yeast extract. Toast's best mate, or worst enemy. No middle ground.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\marmalade_vegemite_co.paa"};
	};
	class Keybro_Marmalade_MarmiteNZ: Marmalade
	{
		scope = 2;
		displayName = "Sanitarium Marmite";
		descriptionShort = "Sanitarium Marmite - NZ's darker, saltier cousin of the Aussie jar. Spread thin. Or thick. Commit.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\marmalade_marmite_nz_co.paa"};
	};

	// --- P0 cans / RTD / energy ---
	class Keybro_SodaCan_BundabergGingerBeer: SodaCan_Kvass
	{
		scope = 2;
		displayName = "Bundaberg Ginger Beer";
		descriptionShort = "Bundaberg Ginger Beer - Australian family-owned brew with a ginger kick. Invert bottle optional; quench mandatory.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_BundabergGingerBeer.paa"};
	};
	class Keybro_SodaCan_VB: SodaCan_Cola
	{
		scope = 2;
		displayName = "Victoria Bitter";
		descriptionShort = "Victoria Bitter - a hard-earned thirst needs a big cold VB. Still true after the apocalypse.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_VB.paa"};
	};
	class Keybro_SodaCan_JamesonDryLime: SodaCan_Cola
	{
		scope = 2;
		displayName = "Jameson Irish Whiskey Dry & Lime";
		descriptionShort = "Jameson Irish Whiskey Dry & Lime RTD. Smooth whiskey, dry ginger, lime. Premium strength for ordinary days.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_JamesonDryLime.paa"};
	};
	class Keybro_SodaCan_VGuarana: Keybro_SodaCan_VEnergyBase
	{
		scope = 2;
		displayName = "V Guarana";
		descriptionShort = "V Guarana - the other V. Guarana punch with the same mid-arvo stamina kick. Hydrate or die trying.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_VGuarana.paa"};
	};
	class Keybro_SodaCan_CoronaExtra: SodaCan_Cola
	{
		scope = 2;
		displayName = "Corona Extra";
		descriptionShort = "Corona Extra - Mexican lager that somehow tastes better with a lime wedge you definitely don't have.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_CoronaExtra.paa"};
	};
	class Keybro_SodaCan_TooheysNew: SodaCan_Cola
	{
		scope = 2;
		displayName = "Tooheys New";
		descriptionShort = "Tooheys New - legendary refreshment since 1869. Distinct from Extra Dry. Stag approved.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_TooheysNew.paa"};
	};

	// --- P1 spreads / syrup ---
	class Keybro_Honey_ChelseaGoldenSyrup: Honey
	{
		scope = 2;
		displayName = "Chelsea Golden Syrup";
		descriptionShort = "Chelsea Golden Syrup - NZ pantry gold in a tin. Pour it on pancakes, porridge, or dignity.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\honey_chelsea_golden_syrup_co.paa"};
	};
	class Keybro_Marmalade_Promite: Marmalade
	{
		scope = 2;
		displayName = "Promite";
		descriptionShort = "Promite - the third yeast-spread fighter. Less famous, still punches toast.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\marmalade_promite_co.paa"};
	};
	class Keybro_Marmalade_Bonox: Marmalade
	{
		scope = 2;
		displayName = "Bonox";
		descriptionShort = "Bonox - Aussie beef-extract jar nostalgia. Hot drink, toast topping, or emergency morale.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\marmalade_bonox_co.paa"};
	};

	// --- P1 chips ---
	class Keybro_Chips_Cheezels: Chips
	{
		scope = 2;
		displayName = "Cheezels";
		descriptionShort = "Cheezels - cheese rings with a finger-sized hole. Finger-licious fun until the dust hits your keyboard.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_cheezels_co.paa"};
	};
	class Keybro_Chips_TwistiesCheese: Chips
	{
		scope = 2;
		displayName = "Twisties Cheese";
		descriptionShort = "Twisties Cheese - life's pretty straight without them. Expect the unexpected crunch.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_twisties_cheese_co.paa"};
	};
	class Keybro_Chips_ThinsLightTangy: Chips
	{
		scope = 2;
		displayName = "Thins Light & Tangy";
		descriptionShort = "Thins Light & Tangy - thin-cut chips with a citrusy zing. Not Griffin's Thins. Different aisle, same danger.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_thins_light_tangy_co.paa"};
	};
	class Keybro_Chips_DoritosCheeseSupreme: Chips
	{
		scope = 2;
		displayName = "Doritos Cheese Supreme";
		descriptionShort = "Doritos Cheese Supreme - bold cheese triangles. The only love triangle you wanted.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_doritos_cheese_supreme_co.paa"};
	};
	class Keybro_Chips_CCsDutchCheese: Chips
	{
		scope = 2;
		displayName = "CC's Dutch Cheese";
		descriptionShort = "CC's Dutch Cheese - NZ party-bag staple. Corn chips that mean business.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_ccs_dutch_cheese_co.paa"};
	};

	// --- P1 crackers / biscuits / lollies ---
	class Keybro_Crackers_Gingernuts: Crackers
	{
		scope = 2;
		displayName = "Griffin's Gingernuts";
		descriptionShort = "Griffin's Gingernuts - hard enough to dunk forever. Nana's biscuit tin MVP.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_Gingernuts.paa"};
	};
	class Keybro_Crackers_SuperWine: Crackers
	{
		scope = 2;
		displayName = "Griffin's Super Wine";
		descriptionShort = "Griffin's Super Wine - soft plain biscuits. Everyday NZ. Pair with tea or chaos.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_SuperWine.paa"};
	};
	class Keybro_Crackers_ScotchFinger: Crackers
	{
		scope = 2;
		displayName = "Arnott's Scotch Finger";
		descriptionShort = "Arnott's Scotch Finger - buttery shortbread fingers. Snap one. Regret sharing.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_ScotchFinger.paa"};
	};
	class Keybro_Crackers_IcedVoVo: Crackers
	{
		scope = 2;
		displayName = "Arnott's Iced VoVo";
		descriptionShort = "Arnott's Iced VoVo - marshmallow, jam, coconut. Peak Aussie biscuit energy.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_IcedVoVo.paa"};
	};
	class Keybro_Crackers_CabinBread: Crackers
	{
		scope = 2;
		displayName = "Cabin Crackers";
		descriptionShort = "Cabin Crackers - NZ savoury staple. Cheese, butter, or just vibes.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_CabinBread.paa"};
	};
	class Keybro_Crackers_VitaWeat: Crackers
	{
		scope = 2;
		displayName = "Vita-Weat";
		descriptionShort = "Vita-Weat - crispbread that pretends it's healthy. Still disappears in one sitting.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_VitaWeat.paa"};
	};
	class Keybro_Crackers_Jaffas: Crackers
	{
		scope = 2;
		displayName = "Jaffas";
		descriptionShort = "Jaffas - NZ cinema classic. Orange shell, chocolate centre, rolling-down-aisles energy.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Jaffas.paa"};
	};
	class Keybro_Crackers_AllensPartyMix: Crackers
	{
		scope = 2;
		displayName = "Allen's Party Mix";
		descriptionShort = "Allen's Party Mix - Aussie lolly bag chaos. Snakes, milk bottles, diplomacy failures.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\AllensPartyMix.paa"};
	};
	class Keybro_Crackers_Chicos: Crackers
	{
		scope = 2;
		displayName = "Chicos";
		descriptionShort = "Chicos - Aussie chocolate-coated chews. Small, sticky, dangerously moreish.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Chicos.paa"};
	};
	class Keybro_Crackers_SpearmintLeaves: Crackers
	{
		scope = 2;
		displayName = "Spearmint Leaves";
		descriptionShort = "Spearmint Leaves - Aussie leaf sweets. Green, minty, suspiciously soft.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SpearmintLeaves.paa"};
	};
	class Keybro_Crackers_Fantales: Crackers
	{
		scope = 2;
		displayName = "Fantales";
		descriptionShort = "Fantales - caramel chocolate with a movie star wrapper. Read the bio. Eat the evidence.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Fantales.paa"};
	};
	class Keybro_Crackers_Clinkers: Crackers
	{
		scope = 2;
		displayName = "Clinkers";
		descriptionShort = "Clinkers - colourful candy rocks in chocolate. Dental bill pending.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\Clinkers.paa"};
	};

	// --- P1 chocolate ---
	class Keybro_Zagorky_Crunchie: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Cadbury Crunchie";
		descriptionShort = "Cadbury Crunchie - honeycomb submerged in chocolate. Crumbles in the best way.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_Crunchie.paa"};
	};
	class Keybro_Zagorky_Flake: Zagorky
	{
		scope = 2;
		displayName = "Cadbury Flake";
		descriptionShort = "Cadbury Flake - crumbly milk chocolate stick. Ice-cream's favourite hat.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_Flake.paa"};
	};
	class Keybro_Zagorky_Picnic: ZagorkyPeanuts
	{
		scope = 2;
		displayName = "Cadbury Picnic";
		descriptionShort = "Cadbury Picnic - nuts, caramel, biscuit chaos in one bar. Get among it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_Picnic.paa"};
	};
	class Keybro_Zagorky_VioletCrumble: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Violet Crumble";
		descriptionShort = "Violet Crumble - Aussie honeycomb rival to Crunchie. Purple wrapper, golden crunch.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_VioletCrumble.paa"};
	};
	class Keybro_Zagorky_AeroMint: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Nestlé Aero Mint";
		descriptionShort = "Nestlé Aero Mint - bubbly mint chocolate. Melts faster than your survival plan.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_AeroMint.paa"};
	};
	class Keybro_Zagorky_CaramelloKoala: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Caramello Koala";
		descriptionShort = "Caramello Koala - chocolate koala filled with caramel. Too cute to eat. You will eat it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_CaramelloKoala.paa"};
	};
	class Keybro_Zagorky_Hazella: ZagorkyPeanuts
	{
		scope = 2;
		displayName = "Whittaker's Hazella";
		descriptionShort = "Whittaker's Hazella - hazelnut chocolate without repeating CM/Dark/PS. Refined five times, ruined once.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_Hazella.paa"};
	};

	// --- P1 cereal ---
	class Keybro_Cereal_CocoPops: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Kellogg's Coco Pops";
		descriptionShort = "Kellogg's Coco Pops - chocolate rice that turns milk into dessert. Breakfast loophole.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_CocoPops.paa"};
	};
	class Keybro_Cereal_CornFlakes: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Kellogg's Corn Flakes";
		descriptionShort = "Kellogg's Corn Flakes - the baseline cereal. Classic, crispy, quietly judgmental of Coco Pops.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_CornFlakes.paa"};
	};
	class Keybro_Cereal_SkippyCornflakes: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Sanitarium Skippy Cornflakes";
		descriptionShort = "Sanitarium Skippy Cornflakes - NZ brand beat on the cornflake shelf. Kangaroo optional.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_SkippyCornflakes.paa"};
	};
	class Keybro_Cereal_SultanaBran: BoxCerealCrunchin
	{
		scope = 2;
		displayName = "Kellogg's Sultana Bran";
		descriptionShort = "Kellogg's Sultana Bran - bran flakes with sultanas. Fibrous virtue signalling you can chew.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\cerealbox_SultanaBran.paa"};
	};

	// --- P1 soft drinks / energy / beer / RTD ---
	class Keybro_SodaCan_Mother: SodaCan_Kvass
	{
		scope = 2;
		displayName = "Mother Energy";
		descriptionShort = "Mother Original - Aussie energy can. Distinct from V and Monster. Mum's not proud, but you're awake.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_Mother.paa"};
	};
	class Keybro_SodaCan_Solo: SodaCan_Cola
	{
		scope = 2;
		displayName = "Solo";
		descriptionShort = "Solo - Aussie lemon soft drink. For when you need citrus and attitude.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_Solo.paa"};
	};
	class Keybro_SodaCan_Passiona: SodaCan_Cola
	{
		scope = 2;
		displayName = "Passiona";
		descriptionShort = "Passiona - passionfruit soda. Very Aussie. Tastes like summer that ignored the apocalypse.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_Passiona.paa"};
	};
	class Keybro_SodaCan_SchweppesLemonade: SodaCan_Cola
	{
		scope = 2;
		displayName = "Schweppes Lemonade";
		descriptionShort = "Schweppes Lemonade - ubiquitous, clean, reliable. Mixer for spirits you don't have.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_SchweppesLemonade.paa"};
	};
	class Keybro_SodaCan_PoweradeMountainBlast: SodaCan_Kvass
	{
		scope = 2;
		displayName = "Powerade Mountain Blast";
		descriptionShort = "Powerade Mountain Blast - blue sports drink for gym-aisle loot runs. Electrolytes, allegedly.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_PoweradeMountainBlast.paa"};
	};
	class Keybro_SodaCan_LionRed: SodaCan_Cola
	{
		scope = 2;
		displayName = "Lion Red";
		descriptionShort = "Lion Red - NZ pub classic. Red can, red carpet energy, no dress code.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_LionRed.paa"};
	};
	class Keybro_SodaCan_MonteithsOriginal: SodaCan_Cola
	{
		scope = 2;
		displayName = "Monteith's Original";
		descriptionShort = "Monteith's Original - NZ craft-leaning lager that still hangs in the supermarket fridge.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_MonteithsOriginal.paa"};
	};
	class Keybro_SodaCan_Woodstock: SodaCan_Cola
	{
		scope = 2;
		displayName = "Woodstock Bourbon & Cola";
		descriptionShort = "Woodstock Bourbon & Cola - NZ RTD staple. Gap closed. Party opened.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_Woodstock.paa"};
	};
	class Keybro_SodaCan_UDLVodkaRush: SodaCan_Cola
	{
		scope = 2;
		displayName = "UDL Vodka Rush";
		descriptionShort = "UDL Vodka Rush - Aussie RTD can. Rush is in the name. Regret is free.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_UDLVodkaRush.paa"};
	};
	class Keybro_SodaCan_HahnSuperDry: SodaCan_Cola
	{
		scope = 2;
		displayName = "Hahn Super Dry";
		descriptionShort = "Hahn Super Dry - Aussie mid-strength that still shows up. Crisp enough for a barbecue apocalypse.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_HahnSuperDry.paa"};
	};

	// --- P1 tins / staples ---
	class Keybro_Can_WattiesCreamedCorn: PeachesCan
	{
		scope = 2;
		displayName = "Wattie's Creamed Corn";
		descriptionShort = "Wattie's Creamed Corn - sweet corn comfort. Same art language as the beans. Different dinner.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_WattiesCreamedCorn.paa"};
	};
	class Keybro_Can_WattiesCreamedCorn_Opened: PeachesCan_Opened
	{
		scope = 2;
		displayName = "Wattie's Creamed Corn";
		descriptionShort = "Wattie's Creamed Corn - sweet corn comfort. Same art language as the beans. Different dinner.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_WattiesCreamedCorn.paa"};
	};
	class Keybro_Can_WattiesTomatoes: PeachesCan
	{
		scope = 2;
		displayName = "Wattie's Tomatoes";
		descriptionShort = "Wattie's crushed tomatoes - pantry pasta base. Zombies don't wait for passata.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_WattiesTomatoes.paa"};
	};
	class Keybro_Can_WattiesTomatoes_Opened: PeachesCan_Opened
	{
		scope = 2;
		displayName = "Wattie's Tomatoes";
		descriptionShort = "Wattie's crushed tomatoes - pantry pasta base. Zombies don't wait for passata.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_WattiesTomatoes.paa"};
	};
	class Keybro_Can_WattiesCreamedRice: PeachesCan
	{
		scope = 2;
		displayName = "Wattie's Creamed Rice";
		descriptionShort = "Wattie's Creamed Rice - dessert tin nostalgia. Eat cold. Judgement waived.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_WattiesCreamedRice.paa"};
	};
	class Keybro_Can_WattiesCreamedRice_Opened: PeachesCan_Opened
	{
		scope = 2;
		displayName = "Wattie's Creamed Rice";
		descriptionShort = "Wattie's Creamed Rice - dessert tin nostalgia. Eat cold. Judgement waived.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_WattiesCreamedRice.paa"};
	};
	class Keybro_Can_JohnWestTuna: TunaCan
	{
		scope = 2;
		displayName = "John West Tuna";
		descriptionShort = "John West tuna - second tuna brand beside Sealord. Still fish. Still lunch.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tuna_johnwest_co.paa"};
	};
	class Keybro_Can_JohnWestTuna_Opened: TunaCan_Opened
	{
		scope = 2;
		displayName = "John West Tuna";
		descriptionShort = "John West tuna - second tuna brand beside Sealord. Still fish. Still lunch.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\tuna_johnwest_co.paa"};
	};
	class Keybro_Can_PalmCornedBeef: UnknownFoodCan
	{
		scope = 2;
		displayName = "Palm Corned Beef";
		descriptionShort = "Palm Corned Beef - survival-pantry vibe in a can. Hash it, fry it, respect it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_PalmCornedBeef.paa"};
	};
	class Keybro_Can_PalmCornedBeef_Opened: UnknownFoodCan_Opened
	{
		scope = 2;
		displayName = "Palm Corned Beef";
		descriptionShort = "Palm Corned Beef - survival-pantry vibe in a can. Hash it, fry it, respect it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_PalmCornedBeef.paa"};
	};
	class Keybro_Can_Spam: UnknownFoodCan
	{
		scope = 2;
		displayName = "Spam Classic";
		descriptionShort = "Spam Classic - sold AU/NZ, instantly readable. Cubed immortality.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_Spam.paa"};
	};
	class Keybro_Can_Spam_Opened: UnknownFoodCan_Opened
	{
		scope = 2;
		displayName = "Spam Classic";
		descriptionShort = "Spam Classic - sold AU/NZ, instantly readable. Cubed immortality.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\canned_Spam.paa"};
	};
	class Keybro_PowderedMilk_Carnation: PowderedMilk
	{
		scope = 2;
		displayName = "Carnation Evaporated Milk";
		descriptionShort = "Carnation Evaporated Milk - tin silhouette close enough. Coffee's secret weapon.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\powdered_milk_carnation_evap_co.paa"};
	};
	class Keybro_Rice_SunRice: Rice
	{
		scope = 2;
		displayName = "SunRice Long Grain";
		descriptionShort = "SunRice white long grain - beside the risotto bag. Everyday rice, extraordinary hunger.";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\rice_sunrice_co.paa"};
	};

};
