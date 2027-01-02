// Keybros Wild Kai, fruit: New Zealand fruit trees, and the fruit you pick from them.
class CfgPatches
{
	class KeybrosWildKai_Fruit
	{
		units[] =
		{
			"Land_KB_feijoa_tree",
			"Land_KB_tamarillo_tree",
			"Land_KB_lemon_tree",
			"Land_KB_kiwifruit_vine",
			"Land_KB_blackberry_bush",
			"KB_Feijoa",
			"KB_Tamarillo",
			"KB_Lemon",
			"KB_Kiwifruit",
			"KB_Blackberries"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Scripts",
			"DZ_Structures",
			"DZ_Gear_Food",
			"KeybrosCore"
		};
	};
};

class CfgMods
{
	class KeybrosWildKai_Fruit
	{
		dir = "KeybrosWildKai";
		name = "Keybros Wild Kai: Fruit";
		author = "KeybroAU";
		version = "0.1";
		type = "mod";
		dependencies[] = {"World"};
		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"KeybrosWildKai/Fruit/scripts/4_World"};
			};
		};
	};
};

class CfgVehicles
{
	class HouseNoDestruct;
	class Edible_Base;

	// To add a plant: a model, and a class like the ones below.
	//   kbFruit         what you pick
	//   kbStock         how many a full plant holds
	//   kbPerPick       how many you get each time
	//   kbRegrowMinutes minutes for one to grow back
	class KB_FruitPlant_Base: HouseNoDestruct
	{
		scope = 0;
		kbFruit = "";
		kbStock = 12;
		kbPerPick = 2;
		kbRegrowMinutes = 5;
	};
	class Land_KB_feijoa_tree: KB_FruitPlant_Base
	{
		scope = 1;
		displayName = "Feijoa Tree";
		model = "\KeybrosWildKai\Fruit\data\kb_feijoa_tree.p3d";
		kbFruit = "KB_Feijoa";
		kbStock = 12;
		kbPerPick = 2;
	};
	class Land_KB_tamarillo_tree: KB_FruitPlant_Base
	{
		scope = 1;
		displayName = "Tamarillo Tree";
		model = "\KeybrosWildKai\Fruit\data\kb_tamarillo_tree.p3d";
		kbFruit = "KB_Tamarillo";
		kbStock = 12;
		kbPerPick = 2;
	};
	class Land_KB_lemon_tree: KB_FruitPlant_Base
	{
		scope = 1;
		displayName = "Lemon Tree";
		model = "\KeybrosWildKai\Fruit\data\kb_lemon_tree.p3d";
		kbFruit = "KB_Lemon";
		kbStock = 12;
		kbPerPick = 2;
	};
	class Land_KB_kiwifruit_vine: KB_FruitPlant_Base
	{
		scope = 1;
		displayName = "Kiwifruit Vine";
		model = "\KeybrosWildKai\Fruit\data\kb_kiwifruit_vine.p3d";
		kbFruit = "KB_Kiwifruit";
		kbStock = 18;
		kbPerPick = 3;
	};
	class Land_KB_blackberry_bush: KB_FruitPlant_Base
	{
		scope = 1;
		displayName = "Blackberry Bush";
		model = "\KeybrosWildKai\Fruit\data\kb_blackberry_bush.p3d";
		kbFruit = "KB_Blackberries";
		kbStock = 10;
		kbPerPick = 1;
	};

	class KB_Fruit_Base: Edible_Base
	{
		scope = 0;
		debug_ItemCategory = 6;
		rotationFlags = 17;
		itemSize[] = {1, 1};
		stackedUnit = "g";
		quantityBar = 1;
		absorbency = 0;
		varQuantityMin = 0;
		varQuantityDestroyOnMin = 1;
		varTemperatureFreezePoint = -1;
		varTemperatureThawPoint = -1;
		varTemperatureFreezeTime = 1500;
		varTemperatureThawTime = 1500;
		varTemperatureMax = 120;
		temperaturePerQuantityWeight = 1;
		isMeleeWeapon = 0;
		inventorySlot[] =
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
		hiddenSelections[] = {"cs_raw"};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 40;
					healthLevels[] =
					{
						{1.0, {}},
						{0.7, {}},
						{0.5, {}},
						{0.3, {}},
						{0.0, {}}
					};
				};
			};
		};
		class AnimationSources
		{
			class cs_raw
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 0;
			};
		};
	};
	class KB_Berries_Base: KB_Fruit_Base
	{
		scope = 0;
	};
	class KB_Feijoa: KB_Fruit_Base
	{
		scope = 2;
		displayName = "Feijoa";
		descriptionShort = "Every backyard has a tree and every neighbour has a bag to give away. Cut it in half and scoop it out.";
		model = "\KeybrosWildKai\Fruit\data\kb_feijoa.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 60;
		varQuantityMax = 60;
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fruit\data\feijoa_raw_co.paa",
			"KeybrosWildKai\Fruit\data\feijoa_baked_co.paa",
			"KeybrosWildKai\Fruit\data\feijoa_boiled_co.paa",
			"KeybrosWildKai\Fruit\data\feijoa_dried_co.paa",
			"KeybrosWildKai\Fruit\data\feijoa_burned_co.paa",
			"KeybrosWildKai\Fruit\data\feijoa_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] = {"KeybrosWildKai\Fruit\data\feijoa.rvmat"};
		class Food
		{
			// fullness, energy, water, nutritional index, toxicity, agents (16 = food poisoning), digestibility
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {1, 70, 84, 1, 0, 0, 1};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 0};
					nutrition_properties[] = {1, 80, 59, 1, 0, 0, 1};
					cooking_properties[] = {70, 30};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 0};
					nutrition_properties[] = {1, 74, 84, 1, 0, 0, 1};
					cooking_properties[] = {70, 40};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 0};
					nutrition_properties[] = {1, 91, 17, 1, 0, 0, 1};
					cooking_properties[] = {70, 60, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 0};
					nutrition_properties[] = {1, 21, 0, 1, 0, 16, 1};
					cooking_properties[] = {100, 20};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 0};
					nutrition_properties[] = {1, 35, 34, 1, 0, 16, 1};
					cooking_properties[] = {-1, -1, -1};
				};
			};
			// 1 baking, 2 boiling, 3 drying. Stages: 2 baked, 3 boiled, 4 dried, 5 burned
			class FoodStageTransitions
			{
				class Raw
				{
					class ToBaked
					{
						transition_to = 2;
						cooking_method = 1;
					};
					class ToBoiled
					{
						transition_to = 3;
						cooking_method = 2;
					};
					class ToDried
					{
						transition_to = 4;
						cooking_method = 3;
					};
				};
				class Baked
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Boiled
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 2;
					};
				};
				class Dried
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 3;
					};
				};
				class Burned
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Rotten
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
			};
		};
	};
	class KB_Tamarillo: KB_Fruit_Base
	{
		scope = 2;
		displayName = "Tamarillo";
		descriptionShort = "A tree tomato. Sharp and sweet, and the skin is bitter.";
		model = "\KeybrosWildKai\Fruit\data\kb_tamarillo.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 80;
		varQuantityMax = 80;
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fruit\data\tamarillo_raw_co.paa",
			"KeybrosWildKai\Fruit\data\tamarillo_baked_co.paa",
			"KeybrosWildKai\Fruit\data\tamarillo_boiled_co.paa",
			"KeybrosWildKai\Fruit\data\tamarillo_dried_co.paa",
			"KeybrosWildKai\Fruit\data\tamarillo_burned_co.paa",
			"KeybrosWildKai\Fruit\data\tamarillo_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] = {"KeybrosWildKai\Fruit\data\tamarillo.rvmat"};
		class Food
		{
			// fullness, energy, water, nutritional index, toxicity, agents (16 = food poisoning), digestibility
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {1, 50, 86, 1, 0, 0, 1};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 0};
					nutrition_properties[] = {1, 57, 60, 1, 0, 0, 1};
					cooking_properties[] = {70, 30};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 0};
					nutrition_properties[] = {1, 52, 86, 1, 0, 0, 1};
					cooking_properties[] = {70, 40};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 0};
					nutrition_properties[] = {1, 65, 17, 1, 0, 0, 1};
					cooking_properties[] = {70, 60, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 0};
					nutrition_properties[] = {1, 15, 0, 1, 0, 16, 1};
					cooking_properties[] = {100, 20};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 0};
					nutrition_properties[] = {1, 25, 34, 1, 0, 16, 1};
					cooking_properties[] = {-1, -1, -1};
				};
			};
			// 1 baking, 2 boiling, 3 drying. Stages: 2 baked, 3 boiled, 4 dried, 5 burned
			class FoodStageTransitions
			{
				class Raw
				{
					class ToBaked
					{
						transition_to = 2;
						cooking_method = 1;
					};
					class ToBoiled
					{
						transition_to = 3;
						cooking_method = 2;
					};
					class ToDried
					{
						transition_to = 4;
						cooking_method = 3;
					};
				};
				class Baked
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Boiled
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 2;
					};
				};
				class Dried
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 3;
					};
				};
				class Burned
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Rotten
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
			};
		};
	};
	class KB_Lemon: KB_Fruit_Base
	{
		scope = 2;
		displayName = "Lemon";
		descriptionShort = "Off the tree by the back door. Not much of a meal, but there's juice in it.";
		model = "\KeybrosWildKai\Fruit\data\kb_lemon.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 110;
		varQuantityMax = 110;
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fruit\data\lemon_raw_co.paa",
			"KeybrosWildKai\Fruit\data\lemon_baked_co.paa",
			"KeybrosWildKai\Fruit\data\lemon_boiled_co.paa",
			"KeybrosWildKai\Fruit\data\lemon_dried_co.paa",
			"KeybrosWildKai\Fruit\data\lemon_burned_co.paa",
			"KeybrosWildKai\Fruit\data\lemon_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] = {"KeybrosWildKai\Fruit\data\lemon.rvmat"};
		class Food
		{
			// fullness, energy, water, nutritional index, toxicity, agents (16 = food poisoning), digestibility
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {1, 35, 90, 1, 0, 0, 1};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 0};
					nutrition_properties[] = {1, 40, 63, 1, 0, 0, 1};
					cooking_properties[] = {70, 30};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 0};
					nutrition_properties[] = {1, 37, 90, 1, 0, 0, 1};
					cooking_properties[] = {70, 40};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 0};
					nutrition_properties[] = {1, 46, 18, 1, 0, 0, 1};
					cooking_properties[] = {70, 60, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 0};
					nutrition_properties[] = {1, 10, 0, 1, 0, 16, 1};
					cooking_properties[] = {100, 20};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 0};
					nutrition_properties[] = {1, 18, 36, 1, 0, 16, 1};
					cooking_properties[] = {-1, -1, -1};
				};
			};
			// 1 baking, 2 boiling, 3 drying. Stages: 2 baked, 3 boiled, 4 dried, 5 burned
			class FoodStageTransitions
			{
				class Raw
				{
					class ToBaked
					{
						transition_to = 2;
						cooking_method = 1;
					};
					class ToBoiled
					{
						transition_to = 3;
						cooking_method = 2;
					};
					class ToDried
					{
						transition_to = 4;
						cooking_method = 3;
					};
				};
				class Baked
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Boiled
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 2;
					};
				};
				class Dried
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 3;
					};
				};
				class Burned
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Rotten
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
			};
		};
	};
	class KB_Kiwifruit: KB_Fruit_Base
	{
		scope = 2;
		displayName = "Kiwifruit";
		descriptionShort = "Green, furry and straight off the vine. Te Puke's finest.";
		model = "\KeybrosWildKai\Fruit\data\kb_kiwifruit.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 90;
		varQuantityMax = 90;
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fruit\data\kiwifruit_raw_co.paa",
			"KeybrosWildKai\Fruit\data\kiwifruit_baked_co.paa",
			"KeybrosWildKai\Fruit\data\kiwifruit_boiled_co.paa",
			"KeybrosWildKai\Fruit\data\kiwifruit_dried_co.paa",
			"KeybrosWildKai\Fruit\data\kiwifruit_burned_co.paa",
			"KeybrosWildKai\Fruit\data\kiwifruit_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] = {"KeybrosWildKai\Fruit\data\kiwifruit.rvmat"};
		class Food
		{
			// fullness, energy, water, nutritional index, toxicity, agents (16 = food poisoning), digestibility
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {1, 70, 84, 1, 0, 0, 1};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 0};
					nutrition_properties[] = {1, 80, 59, 1, 0, 0, 1};
					cooking_properties[] = {70, 30};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 0};
					nutrition_properties[] = {1, 74, 84, 1, 0, 0, 1};
					cooking_properties[] = {70, 40};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 0};
					nutrition_properties[] = {1, 91, 17, 1, 0, 0, 1};
					cooking_properties[] = {70, 60, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 0};
					nutrition_properties[] = {1, 21, 0, 1, 0, 16, 1};
					cooking_properties[] = {100, 20};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 0};
					nutrition_properties[] = {1, 35, 34, 1, 0, 16, 1};
					cooking_properties[] = {-1, -1, -1};
				};
			};
			// 1 baking, 2 boiling, 3 drying. Stages: 2 baked, 3 boiled, 4 dried, 5 burned
			class FoodStageTransitions
			{
				class Raw
				{
					class ToBaked
					{
						transition_to = 2;
						cooking_method = 1;
					};
					class ToBoiled
					{
						transition_to = 3;
						cooking_method = 2;
					};
					class ToDried
					{
						transition_to = 4;
						cooking_method = 3;
					};
				};
				class Baked
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Boiled
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 2;
					};
				};
				class Dried
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 3;
					};
				};
				class Burned
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Rotten
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
			};
		};
	};
	class KB_Blackberries: KB_Berries_Base
	{
		scope = 2;
		displayName = "Blackberries";
		descriptionShort = "A handful of roadside blackberries. Worth the scratches.";
		model = "\KeybrosWildKai\Fruit\data\kb_blackberry.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 60;
		varQuantityMax = 60;
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fruit\data\blackberry_raw_co.paa",
			"KeybrosWildKai\Fruit\data\blackberry_baked_co.paa",
			"KeybrosWildKai\Fruit\data\blackberry_boiled_co.paa",
			"KeybrosWildKai\Fruit\data\blackberry_dried_co.paa",
			"KeybrosWildKai\Fruit\data\blackberry_burned_co.paa",
			"KeybrosWildKai\Fruit\data\blackberry_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] = {"KeybrosWildKai\Fruit\data\blackberry.rvmat"};
		class Food
		{
			// fullness, energy, water, nutritional index, toxicity, agents (16 = food poisoning), digestibility
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {1, 55, 88, 1, 0, 0, 1};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 0};
					nutrition_properties[] = {1, 63, 62, 1, 0, 0, 1};
					cooking_properties[] = {70, 30};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 0};
					nutrition_properties[] = {1, 58, 88, 1, 0, 0, 1};
					cooking_properties[] = {70, 40};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 0};
					nutrition_properties[] = {1, 72, 18, 1, 0, 0, 1};
					cooking_properties[] = {70, 60, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 0};
					nutrition_properties[] = {1, 16, 0, 1, 0, 16, 1};
					cooking_properties[] = {100, 20};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 0};
					nutrition_properties[] = {1, 28, 35, 1, 0, 16, 1};
					cooking_properties[] = {-1, -1, -1};
				};
			};
			// 1 baking, 2 boiling, 3 drying. Stages: 2 baked, 3 boiled, 4 dried, 5 burned
			class FoodStageTransitions
			{
				class Raw
				{
					class ToBaked
					{
						transition_to = 2;
						cooking_method = 1;
					};
					class ToBoiled
					{
						transition_to = 3;
						cooking_method = 2;
					};
					class ToDried
					{
						transition_to = 4;
						cooking_method = 3;
					};
				};
				class Baked
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Boiled
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 2;
					};
				};
				class Dried
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 3;
					};
				};
				class Burned
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
				class Rotten
				{
					class ToBurned
					{
						transition_to = 5;
						cooking_method = 1;
					};
				};
			};
		};
	};
};
