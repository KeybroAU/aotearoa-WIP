// KeybrosKiwiKai. The .paa files live in data\. The .png files beside this config are not packed.
// Soda cans, chip bags, cracker packs, zagorky and tins use camoGround. Rice, milk powder, honey and cereal use zbytek.
// Ready Salted, Munchos, and Anchor milk keep a double underscore in the PAA filename (chips__/powdered_milk__…).
// Smirnof class stays Keybro_SodaCan_Smirnof; its PAA file is SodaCan_Smirrnof.paa (triple r, Harri upload name).
// Ship only skinned items whose .paa is present under data/.
// Lolly packs + salted_* snack packs use Crackers (salted-cracker UV), not CandyBox.
// KEY-100: only classes with PAAs present under data/ (Harri uploads + merged PRs). No invented textures.
// KEY-113: Shapes BBQ restored as Keybro_Crackers_Shapes → salted_BBQShapes.paa (Desktop stem).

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
			"Keybro_Crackers_Shrewsbury",
			"Keybro_Crackers_SaltedThins",
			"Keybro_Crackers_BurgerRings",
			"Keybro_Crackers_GrainWaves",
			"Keybro_Crackers_Rashuns",
			"Keybro_Crackers_Shapes",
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
			"Keybro_Chips_Cheezels",
			"Keybro_Chips_TwistiesCheese",
			"Keybro_Chips_DoritosCheeseSupreme",
			"Keybro_Zagorky_Crunchie",
			"Keybro_Zagorky_Picnic",
			"Keybro_SodaCan_XXXXBitter",
			"Keybro_SodaCan_PureBlonde",
			"Keybro_Chips_SmithsOriginal",
			"Keybro_Chips_RedRockDeliHoneySoy",
			"Keybro_Chips_RedRockDeliSweetChilli",
			"Keybro_Chips_RedRockDeliSeaSalt",
			"Keybro_Zagorky_MonteCarlo",
			"Keybro_MeatPie_FourN20Classic",
			"Keybro_MeatPie_WestieMinceCheese",
			"Keybro_MeatPie_JimmysMinceCheese",
			"Keybro_MeatPie_BigBenMinceCheese",
			"Keybro_MeatPie_BigBenSteakCheese",
			"Keybro_MeatPie_BigBenXXLButterChicken",
			"Keybro_MeatPie_DadsPiesSteakCheese",
			"Keybro_MeatPie_MaketuMinceCheese",
			"Keybro_MeatPie_KaiPaiVenison",
			"Keybro_MeatPie_FourN20AngusBeef",
			"Keybro_MeatPie_FourN20AngusCheeseBacon",
			"Keybro_MeatPie_MrsMacsFamousBeef",
			"Keybro_MeatPie_MrsMacsChilliBeefCheese",
			"Keybro_MeatPie_BalfoursSquareBeef",
			"Keybro_MeatPie_VilisBeef",
			"Keybro_SausageRoll_FourN20KingSize",
			"Keybro_SausageRoll_BigBenOriginal",
			"Keybro_SausageRoll_DadsPies",
			"Keybro_SausageRoll_MaketuWhoppa",
			"Keybro_SausageRoll_MrsMacsGiant",
			"Keybro_SausageRoll_MrsMacsBaconCheese",
			"Keybro_SausageRoll_FourN20HungryManCheeseBacon",
			"Keybro_SausageRoll_BalfoursGiant",
			"Keybro_MeatPie_Unwrapped",
			"Keybro_SausageRoll_Unwrapped"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data", "DZ_Gear_Food", "DZ_Gear_Drinks", "DZ_Scripts"};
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

class MeatStageTransitions;
class FoodAnimationSources;

class CfgVehicles
{
	class Edible_Base;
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

	// --- Crackers / biscuits ---
	// Grain Waves / Rashuns / Burger Rings: one class each (Crackers + salted_*). Legacy Keybro_Chips_* twins retired.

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
	class Keybro_Crackers_Shapes: Crackers
	{
		scope = 2;
		displayName = "Shapes BBQ";
		descriptionShort = "Arnott's Shapes BBQ - thicker-than-chips savoury crackers. BBQ flavour, zero grill required.";
		hiddenSelections[] = {"camoGround"};
		// Desktop dump stem salted_BBQShapes (was crackers_shapes_co under KEY-60 / KEY-100 trim).
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_BBQShapes.paa"};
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

	// --- More chips (Crackers UV; Harri salted_* dump names) ---

	class Keybro_Chips_Cheezels: Crackers
	{
		scope = 2;
		displayName = "Cheezels";
		descriptionShort = "Cheezels - cheese rings with a finger-sized hole. Finger-licious fun until the dust hits your keyboard.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_Cheezels.paa"};
	};
	class Keybro_Chips_TwistiesCheese: Crackers
	{
		scope = 2;
		displayName = "Twisties Cheese";
		descriptionShort = "Twisties Cheese - life's pretty straight without them. Expect the unexpected crunch.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_Twisties_co.paa"};
	};
	class Keybro_Chips_DoritosCheeseSupreme: Crackers
	{
		scope = 2;
		displayName = "Doritos Cheese Supreme";
		descriptionShort = "Doritos Cheese Supreme - bold cheese triangles. The only love triangle you wanted.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\salted_DoritosCheeseSupreme.paa"};
	};

	// --- Chocolate bars (present PAAs) ---

	class Keybro_Zagorky_Crunchie: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Cadbury Crunchie";
		descriptionShort = "Cadbury Crunchie - honeycomb submerged in chocolate. Crumbles in the best way.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_Crunchie.paa"};
	};
	class Keybro_Zagorky_Picnic: ZagorkyPeanuts
	{
		scope = 2;
		displayName = "Cadbury Picnic";
		descriptionShort = "Cadbury Picnic - nuts, caramel, biscuit chaos in one bar. Get among it.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_Picnic.paa"};
	};

	// --- Aussie food & drink (batch 1) ---

	class Keybro_SodaCan_XXXXBitter: SodaCan_Cola
	{
		scope = 2;
		displayName = "XXXX Bitter";
		descriptionShort = "Castlemaine XXXX Bitter full-strength lager from Queensland.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_XXXXBitter_co.paa"};
	};
	class Keybro_SodaCan_PureBlonde: SodaCan_Cola
	{
		scope = 2;
		displayName = "Pure Blonde";
		descriptionShort = "Pure Blonde Ultra Low Carb lager. Crisp, clean Aussie beer.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\SodaCan_PureBlonde_co.paa"};
	};
	class Keybro_Chips_SmithsOriginal: Chips
	{
		scope = 2;
		displayName = "Smith's Original Chips";
		descriptionShort = "Smith's crinkle-cut Original salted potato chips made from Australian potatoes.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_smiths_original_co.paa"};
	};
	class Keybro_Chips_RedRockDeliHoneySoy: Chips
	{
		scope = 2;
		displayName = "Red Rock Deli Honey Soy Chicken";
		descriptionShort = "Red Rock Deli slow-cooked potato chips with honey soy chicken seasoning.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_redrockdeli_honeysoy_co.paa"};
	};
	class Keybro_Chips_RedRockDeliSweetChilli: Chips
	{
		scope = 2;
		displayName = "Red Rock Deli Sweet Chilli & Sour Cream";
		descriptionShort = "Red Rock Deli slow-cooked potato chips with sweet chilli and sour cream seasoning.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_redrockdeli_sweetchilli_co.paa"};
	};
	class Keybro_Chips_RedRockDeliSeaSalt: Chips
	{
		scope = 2;
		displayName = "Red Rock Deli Sea Salt";
		descriptionShort = "Red Rock Deli slow-cooked potato chips seasoned with Australian sea salt.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\chips_redrockdeli_seasalt_co.paa"};
	};
	class Keybro_Zagorky_MonteCarlo: ZagorkyChocolate
	{
		scope = 2;
		displayName = "Arnott's Monte Carlo";
		descriptionShort = "Arnott's Monte Carlo sweet coconut biscuits with vanilla cream and raspberry jam.";
		hiddenSelections[] = {"camoGround"};
		hiddenSelectionsTextures[] = {"KeybrosKiwiKai\data\zagorky_montecarlo_co.paa"};
	};

	// =========================================================================
	// SHARED BASE: WRAPPED FOOD (Raw -> Cook -> Unwrap -> Edible Pastry)
	// Matches 1:1 with scripts/4_World Keybro_WrappedFood_Base -> Edible_Base
	// =========================================================================
	class Keybro_WrappedFood_Base: Edible_Base
	{
		scope=0;
		debug_ItemCategory=6;
		rotationFlags=17;
		weight=175;
		interactionWeight=1;
		itemSize[]={2,2};
		quantityBar=1;
		varQuantityInit=200;
		varQuantityMin=0;
		varQuantityMax=200;
		varTemperatureFreezePoint=-0.5;
		varTemperatureThawPoint=-0.5;
		varTemperatureFreezeTime=2400;
		varTemperatureThawTime=2400;
		varTemperatureMax=110;
		temperaturePerQuantityWeight=2;
		inventorySlot[]=
		{
			"Ingredient",
			"DirectCookingA",
			"DirectCookingB",
			"DirectCookingC",
			"SmokingA",
			"SmokingB",
			"SmokingC",
			"SmokingD"
		};
		hiddenSelections[]={"zbytek"};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=60;
					healthLevels[]=
					{
						{1.0,{}},
						{0.7,{}},
						{0.5,{}},
						{0.3,{}},
						{0.0,{}}
					};
				};
			};
		};
		class AnimationSources: FoodAnimationSources {};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[]={0,0,0};
					nutrition_properties[]={2.0,150,20,1,0,4};
					cooking_properties[]={0,0};
				};
				class Rotten
				{
					visual_properties[]={-1,-1,1};
					nutrition_properties[]={5.0,40,10,1,0,20,1,20};
					cooking_properties[]={0,0};
				};
				class Baked
				{
					visual_properties[]={0,0,0};
					nutrition_properties[]={2.0,520,45,1,0};
					cooking_properties[]={70,35};
				};
				class Boiled
				{
					visual_properties[]={0,0,0};
					nutrition_properties[]={2.0,440,65,1,0};
					cooking_properties[]={100,40};
				};
				class Dried
				{
					visual_properties[]={0,0,0};
					nutrition_properties[]={2.5,420,15,1,0};
					cooking_properties[]={70,95,80};
				};
				class Burned
				{
					visual_properties[]={0,0,2};
					nutrition_properties[]={4.0,90,0,1,0,16,1,7};
					cooking_properties[]={100,30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
		soundImpactType="organic";
	};

	class Keybro_MeatPie_Wrapped_Base: Keybro_WrappedFood_Base
	{
		scope=0;
		model="KeybrosKiwiKai\data\meat_pie.p3d";
		hiddenSelectionsTextures[]={"KeybrosKiwiKai\data\meat_pie_fourn20_co.paa"};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};

	class Keybro_SausageRoll_Wrapped_Base: Keybro_WrappedFood_Base
	{
		scope=0;
		model="KeybrosKiwiKai\data\sausage_roll.p3d";
		weight=175;
		itemSize[]={3,1};
		varQuantityInit=180;
		varQuantityMax=180;
		hiddenSelectionsTextures[]={"KeybrosKiwiKai\data\sausage_roll_fourn20_co.paa"};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_damage.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_destruct.rvmat"
		};
		class Food: Food
		{
			class FoodStages: FoodStages
			{
				class Baked: Baked
				{
					nutrition_properties[]={2.0,460,35,1,0};
					cooking_properties[]={70,30};
				};
				class Boiled: Boiled
				{
					nutrition_properties[]={2.0,390,55,1,0};
					cooking_properties[]={100,35};
				};
			};
		};
	};

	// =========================================================================
	// 15 WAVE 1 WRAPPED MEAT PIES (NZ + AU)
	// =========================================================================
	class Keybro_MeatPie_FourN20Classic: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Four'N Twenty Classic Meat Pie";
		descriptionShort="An iconic Aussie Four'N Twenty Classic Meat Pie sealed in flow-wrap. Heat it up before unwrapping.";
		weight=175;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_fourn20_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_WestieMinceCheese: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Westie Mince & Cheese Pie";
		descriptionShort="A classic La Baguette Westie Mince & Cheese Pie from Aotearoa. Needs heating before you unwrap and tuck in.";
		weight=170;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_westie_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_JimmysMinceCheese: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Jimmy's Mince & Cheese Pie";
		descriptionShort="Roxburgh's legendary Jimmy's Mince & Cheese Pie in its signature paper bag. Cook it hot, then unwrap.";
		weight=170;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_jimmys_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie_paper.rvmat",
			"KeybrosKiwiKai\data\meat_pie_paper_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_paper_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_BigBenMinceCheese: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Big Ben Classic Mince & Cheese Pie";
		descriptionShort="A Kiwi dairy staple: Big Ben Classic Mince & Cheese Pie. Cook before unwrapping.";
		weight=170;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_bigben_mince_cheese_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_BigBenSteakCheese: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Big Ben Classic Steak & Cheese Pie";
		descriptionShort="A Big Ben Classic Steak & Cheese Pie wrapped fresh for the pie warmer. Heat before unwrapping.";
		weight=170;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_bigben_steak_cheese_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_BigBenXXLButterChicken: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Big Ben XXL Butter Chicken Pie";
		descriptionShort="A hefty 210g Big Ben XXL Creamy Butter Chicken Pie. Cook thoroughly before unwrapping.";
		weight=210;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_bigben_xxl_butter_chicken_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_DadsPiesSteakCheese: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Dad's Pies Steak & Cheese Pie";
		descriptionShort="A Kiwi favourite Dad's Pies Steak & Cheese Pie in its signature kraft-and-blue bag. Heat before unwrapping.";
		weight=180;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_dadspies_steak_cheese_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie_paper.rvmat",
			"KeybrosKiwiKai\data\meat_pie_paper_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_paper_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_MaketuMinceCheese: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Maketu Pies Mince & Cheese Pie";
		descriptionShort="Bay of Plenty's iconic Maketu Pies Mince & Cheese Pie in a white paper bag. Heat before unwrapping.";
		weight=200;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_maketu_mince_cheese_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie_paper.rvmat",
			"KeybrosKiwiKai\data\meat_pie_paper_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_paper_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_KaiPaiVenison: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Kai Pai Venison & Rosemary Pie";
		descriptionShort="Wanaka's boutique Kai Pai Venison & Rosemary Pie. Cook until piping hot, then unwrap.";
		weight=200;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_kaipai_venison_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie_paper.rvmat",
			"KeybrosKiwiKai\data\meat_pie_paper_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_paper_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_FourN20AngusBeef: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Four'N Twenty Chunky Angus Beef Pie";
		descriptionShort="A hearty Four'N Twenty Chunky Slow-Cooked Angus Beef Pie. Heat before unwrapping.";
		weight=200;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_fourn20_angus_beef_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_FourN20AngusCheeseBacon: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Four'N Twenty Angus Beef, Cheese & Bacon Pie";
		descriptionShort="A rich Four'N Twenty Chunky Angus Beef, Cheese & Bacon Pie. Heat before unwrapping.";
		weight=200;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_fourn20_angus_cheese_bacon_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_MrsMacsFamousBeef: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Mrs Mac's Famous Beef Pie";
		descriptionShort="If it's not a Mrs Mac's, take it back! Servo classic Famous Beef Pie. Cook before unwrapping.";
		weight=175;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_mrsmacs_famous_beef_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_MrsMacsChilliBeefCheese: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Mrs Mac's Chilli Beef & Cheese Pie";
		descriptionShort="A fiery Mrs Mac's Chilli Beef & Cheese Pie sealed in black servo wrap. Heat before unwrapping.";
		weight=175;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_mrsmacs_chilli_beef_cheese_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_BalfoursSquareBeef: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Balfours Traditional Square Meat Pie";
		descriptionShort="South Australia's famous Balfours Traditional Square Meat Pie in purple wrap. Cook before unwrapping.";
		weight=175;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_balfours_square_beef_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};
	class Keybro_MeatPie_VilisBeef: Keybro_MeatPie_Wrapped_Base
	{
		scope=2;
		displayName="Vili's Family Bakery Beef Pie";
		descriptionShort="Adelaide icon Vili's Family Bakery Beef Pie in blue-and-red wrap. Cook before unwrapping.";
		weight=160;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_vilis_beef_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie.rvmat",
			"KeybrosKiwiKai\data\meat_pie_damage.rvmat",
			"KeybrosKiwiKai\data\meat_pie_destruct.rvmat"
		};
	};

	// =========================================================================
	// 8 WAVE 1 WRAPPED SAUSAGE ROLLS (NZ + AU)
	// =========================================================================
	class Keybro_SausageRoll_FourN20KingSize: Keybro_SausageRoll_Wrapped_Base
	{
		scope=2;
		displayName="Four'N Twenty King Size Sausage Roll";
		descriptionShort="An iconic Four'N Twenty King Size Sausage Roll sealed in clear flow-wrap. Heat it up before unwrapping.";
		weight=180;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_fourn20_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_damage.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_destruct.rvmat"
		};
	};
	class Keybro_SausageRoll_BigBenOriginal: Keybro_SausageRoll_Wrapped_Base
	{
		scope=2;
		displayName="Big Ben Classic Original Sausage Roll";
		descriptionShort="A classic NZ Big Ben Original Sausage Roll straight from the dairy chiller. Cook before unwrapping.";
		weight=130;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_bigben_original_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_damage.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_destruct.rvmat"
		};
	};
	class Keybro_SausageRoll_DadsPies: Keybro_SausageRoll_Wrapped_Base
	{
		scope=2;
		displayName="Dad's Pies Sausage Roll";
		descriptionShort="A Dad's Pies Sausage Roll in its signature kraft-and-blue wrapper. Heat before unwrapping.";
		weight=120;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_dadspies_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_paper.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_paper_damage.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_paper_destruct.rvmat"
		};
	};
	class Keybro_SausageRoll_MaketuWhoppa: Keybro_SausageRoll_Wrapped_Base
	{
		scope=2;
		displayName="Maketu Pies Whoppa Sausage Roll";
		descriptionShort="A massive 200g Maketu Pies Whoppa Sausage Roll in a crisp white paper bag. Heat before unwrapping.";
		weight=200;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_maketu_whoppa_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_paper.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_paper_damage.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_paper_destruct.rvmat"
		};
	};
	class Keybro_SausageRoll_MrsMacsGiant: Keybro_SausageRoll_Wrapped_Base
	{
		scope=2;
		displayName="Mrs Mac's Giant Sausage Roll";
		descriptionShort="An Aussie servo staple: Mrs Mac's Giant Sausage Roll in black foil wrap. Cook before unwrapping.";
		weight=175;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_mrsmacs_giant_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_damage.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_destruct.rvmat"
		};
	};
	class Keybro_SausageRoll_MrsMacsBaconCheese: Keybro_SausageRoll_Wrapped_Base
	{
		scope=2;
		displayName="Mrs Mac's Bacon & Cheese Roll";
		descriptionShort="A savoury Mrs Mac's Bacon & Cheese Sausage Roll. Heat before unwrapping.";
		weight=140;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_mrsmacs_bacon_cheese_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_damage.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_destruct.rvmat"
		};
	};
	class Keybro_SausageRoll_FourN20HungryManCheeseBacon: Keybro_SausageRoll_Wrapped_Base
	{
		scope=2;
		displayName="Four'N Twenty Hungry Man Cheese & Bacon Roll";
		descriptionShort="A colossal 280g Four'N Twenty Hungry Man Cheese & Bacon Sausage Roll. Heat thoroughly before unwrapping.";
		weight=280;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_fourn20_hungryman_cheese_bacon_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_damage.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_destruct.rvmat"
		};
	};
	class Keybro_SausageRoll_BalfoursGiant: Keybro_SausageRoll_Wrapped_Base
	{
		scope=2;
		displayName="Balfours Traditional Giant Sausage Roll";
		descriptionShort="South Australia's Balfours Traditional Giant Sausage Roll in purple wrap. Cook before unwrapping.";
		weight=150;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_balfours_giant_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_damage.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_destruct.rvmat"
		};
	};

	// =========================================================================
	// SHARED BASE & ITEMS: UNWRAPPED EDIBLE PASTRY (RAW / BAKED / BURNED)
	// Matches 1:1 with scripts/4_World Keybro_UnwrappedPastry_Base -> Edible_Base
	// =========================================================================
	class Keybro_UnwrappedPastry_Base: Edible_Base
	{
		scope=0;
		debug_ItemCategory=6;
		rotationFlags=17;
		weight=170;
		interactionWeight=1;
		itemSize[]={2,2};
		quantityBar=1;
		varQuantityInit=200;
		varQuantityMin=0;
		varQuantityMax=200;
		varTemperatureFreezePoint=-0.5;
		varTemperatureThawPoint=-0.5;
		varTemperatureFreezeTime=2400;
		varTemperatureThawTime=2400;
		varTemperatureMax=110;
		temperaturePerQuantityWeight=2;
		inventorySlot[]=
		{
			"Ingredient",
			"DirectCookingA",
			"DirectCookingB",
			"DirectCookingC",
			"SmokingA",
			"SmokingB",
			"SmokingC",
			"SmokingD"
		};
		hiddenSelections[]={"zbytek"};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints=50;
					healthLevels[]=
					{
						{1.0,{}},
						{0.7,{}},
						{0.5,{}},
						{0.3,{}},
						{0.0,{}}
					};
				};
			};
		};
		class AnimationSources: FoodAnimationSources {};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[]={0,0,0};
					nutrition_properties[]={2.0,150,20,1,0,4};
					cooking_properties[]={0,0};
				};
				class Rotten
				{
					visual_properties[]={-1,-1,2};
					nutrition_properties[]={5.0,40,10,1,0,20,1,20};
					cooking_properties[]={0,0};
				};
				class Baked
				{
					visual_properties[]={0,1,1};
					nutrition_properties[]={2.0,520,45,1,0};
					cooking_properties[]={70,35};
				};
				class Boiled
				{
					visual_properties[]={0,1,1};
					nutrition_properties[]={2.0,440,65,1,0};
					cooking_properties[]={100,40};
				};
				class Dried
				{
					visual_properties[]={0,1,1};
					nutrition_properties[]={2.5,420,15,1,0};
					cooking_properties[]={70,95,80};
				};
				class Burned
				{
					visual_properties[]={0,2,2};
					nutrition_properties[]={4.0,90,0,1,0,16,1,7};
					cooking_properties[]={100,30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
		soundImpactType="organic";
	};

	class Keybro_MeatPie_Unwrapped: Keybro_UnwrappedPastry_Base
	{
		scope=2;
		displayName="Meat Pie";
		descriptionShort="A freshly unwrapped flaky bakery meat pie with a golden scalloped crust. Always blow on the pie!";
		model="KeybrosKiwiKai\data\meat_pie_unwrapped.p3d";
		weight=170;
		itemSize[]={2,2};
		varQuantityInit=200;
		varQuantityMax=200;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\meat_pie_unwrapped_raw_co.paa",
			"KeybrosKiwiKai\data\meat_pie_unwrapped_baked_co.paa",
			"KeybrosKiwiKai\data\meat_pie_unwrapped_burned_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\meat_pie_unwrapped_raw.rvmat",
			"KeybrosKiwiKai\data\meat_pie_unwrapped_baked.rvmat",
			"KeybrosKiwiKai\data\meat_pie_unwrapped_burned.rvmat"
		};
	};

	class Keybro_SausageRoll_Unwrapped: Keybro_UnwrappedPastry_Base
	{
		scope=2;
		displayName="Sausage Roll";
		descriptionShort="A freshly unwrapped flaky puff-pastry sausage roll packed with seasoned minced beef.";
		model="KeybrosKiwiKai\data\sausage_roll_unwrapped.p3d";
		weight=160;
		itemSize[]={3,1};
		varQuantityInit=180;
		varQuantityMax=180;
		hiddenSelectionsTextures[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_unwrapped_raw_co.paa",
			"KeybrosKiwiKai\data\sausage_roll_unwrapped_baked_co.paa",
			"KeybrosKiwiKai\data\sausage_roll_unwrapped_burned_co.paa"
		};
		hiddenSelectionsMaterials[]=
		{
			"KeybrosKiwiKai\data\sausage_roll_unwrapped_raw.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_unwrapped_baked.rvmat",
			"KeybrosKiwiKai\data\sausage_roll_unwrapped_burned.rvmat"
		};
		class Food: Food
		{
			class FoodStages: FoodStages
			{
				class Baked: Baked
				{
					nutrition_properties[]={2.0,460,35,1,0};
					cooking_properties[]={70,30};
				};
				class Boiled: Boiled
				{
					nutrition_properties[]={2.0,390,55,1,0};
					cooking_properties[]={100,35};
				};
			};
		};
	};
};
