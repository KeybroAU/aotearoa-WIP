// Made by tools/wild_kai/fish/build.py from species.py. Change it there, not here.
class CfgPatches
{
	class KeybrosWildKai_Fish
	{
		units[] =
		{
			"KB_Snapper",
			"KB_BlueCod",
			"KB_Hoki",
			"KB_Kahawai",
			"KB_Kingfish",
			"KB_Tarakihi",
			"KB_RedGurnard",
			"KB_BrownTrout",
			"KB_RainbowTrout",
			"KB_LongfinEel",
			"KB_SnapperFillet",
			"KB_BlueCodFillet",
			"KB_HokiFillet",
			"KB_KahawaiFillet",
			"KB_KingfishFillet",
			"KB_TarakihiFillet",
			"KB_RedGurnardFillet",
			"KB_BrownTroutFillet",
			"KB_RainbowTroutFillet",
			"KB_LongfinEelFillet"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Scripts",
			"DZ_Gear_Food",
			"KeybrosCore"
		};
	};
};

class CfgMods
{
	class KeybrosWildKai_Fish
	{
		dir = "KeybrosWildKai";
		name = "Keybros Wild Kai: Fish";
		credits = "KeybroAU";
		author = "KeybroAU";
		version = "0.1";
		type = "mod";
		dependencies[] = {"World", "Mission"};
		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"KeybrosWildKai/Fish/scripts/4_World"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"KeybrosWildKai/Fish/scripts/5_Mission"};
			};
		};
	};
};

class MeatStageTransitions;

class CfgVehicles
{
	class Mackerel;
	class MackerelFilletMeat;
	class KB_Snapper: Mackerel
	{
		scope = 2;
		displayName = "Snapper";
		descriptionShort = "A pink-gold snapper with blue freckles. Everyone's uncle has caught a bigger one.";
		model = "KeybrosWildKai\Fish\data\snapper.p3d";
		itemSize[] = {4, 2};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 1900;
		varQuantityMin = 0;
		varQuantityMax = 1900;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\snapper_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\snapper.rvmat",
			"KeybrosWildKai\Fish\data\snapper_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_BlueCod: Mackerel
	{
		scope = 2;
		displayName = "Blue Cod";
		descriptionShort = "A blue-green southern favourite. Nosy enough to follow your bait all the way up.";
		model = "KeybrosWildKai\Fish\data\bluecod.p3d";
		itemSize[] = {3, 1};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 1100;
		varQuantityMin = 0;
		varQuantityMax = 1100;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\bluecod_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\bluecod.rvmat",
			"KeybrosWildKai\Fish\data\bluecod_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_Hoki: Mackerel
	{
		scope = 2;
		displayName = "Hoki";
		descriptionShort = "A long silver hoki from the deep, well off its usual track. Comes up to feed at night.";
		model = "KeybrosWildKai\Fish\data\hoki.p3d";
		itemSize[] = {5, 1};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 2200;
		varQuantityMin = 0;
		varQuantityMax = 2200;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\hoki_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\hoki.rvmat",
			"KeybrosWildKai\Fish\data\hoki_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_Kahawai: Mackerel
	{
		scope = 2;
		displayName = "Kahawai";
		descriptionShort = "The people's fish. Fights like one twice its size and tastes best off the smoker.";
		model = "KeybrosWildKai\Fish\data\kahawai.p3d";
		itemSize[] = {4, 1};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 2100;
		varQuantityMin = 0;
		varQuantityMax = 2100;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\kahawai_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\kahawai.rvmat",
			"KeybrosWildKai\Fish\data\kahawai_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_Kingfish: Mackerel
	{
		scope = 2;
		displayName = "Kingfish";
		descriptionShort = "A yellowtail kingfish. Pound for pound the hardest fighter in the bay.";
		model = "KeybrosWildKai\Fish\data\kingfish.p3d";
		itemSize[] = {6, 2};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 9500;
		varQuantityMin = 0;
		varQuantityMax = 9500;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\kingfish_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\kingfish.rvmat",
			"KeybrosWildKai\Fish\data\kingfish_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_Tarakihi: Mackerel
	{
		scope = 2;
		displayName = "Tarakihi";
		descriptionShort = "Silver, with a black saddle behind the head. Small mouth, so small hooks.";
		model = "KeybrosWildKai\Fish\data\tarakihi.p3d";
		itemSize[] = {3, 2};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 1200;
		varQuantityMin = 0;
		varQuantityMax = 1200;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\tarakihi_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\tarakihi.rvmat",
			"KeybrosWildKai\Fish\data\tarakihi_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_RedGurnard: Mackerel
	{
		scope = 2;
		displayName = "Red Gurnard";
		descriptionShort = "Bright red, built like a tank and grunts at you. Walks the sand on its fins.";
		model = "KeybrosWildKai\Fish\data\gurnard.p3d";
		itemSize[] = {3, 2};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 900;
		varQuantityMin = 0;
		varQuantityMax = 900;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\gurnard_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\gurnard.rvmat",
			"KeybrosWildKai\Fish\data\gurnard_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_BrownTrout: Mackerel
	{
		scope = 2;
		displayName = "Brown Trout";
		descriptionShort = "A wary old brown with red and black spots. Did well to fool it.";
		model = "KeybrosWildKai\Fish\data\browntrout.p3d";
		itemSize[] = {4, 1};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 2300;
		varQuantityMin = 0;
		varQuantityMax = 2300;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\browntrout_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\browntrout.rvmat",
			"KeybrosWildKai\Fish\data\browntrout_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_RainbowTrout: Mackerel
	{
		scope = 2;
		displayName = "Rainbow Trout";
		descriptionShort = "A fat Taupo rainbow with a pink stripe down its side. Goes straight for the sky when hooked.";
		model = "KeybrosWildKai\Fish\data\rainbowtrout.p3d";
		itemSize[] = {4, 1};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 2000;
		varQuantityMin = 0;
		varQuantityMax = 2000;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\rainbowtrout_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\rainbowtrout.rvmat",
			"KeybrosWildKai\Fish\data\rainbowtrout_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_LongfinEel: Mackerel
	{
		scope = 2;
		displayName = "Longfin Eel";
		descriptionShort = "Tuna, the longfin eel. Some of these are older than your grandad, so maybe let the big ones be.";
		model = "KeybrosWildKai\Fish\data\eel.p3d";
		itemSize[] = {5, 1};
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 2400;
		varQuantityMin = 0;
		varQuantityMax = 2400;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\eel_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\eel.rvmat",
			"KeybrosWildKai\Fish\data\eel_rotten.rvmat"
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 0, 1};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_SnapperFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Snapper Fillet";
		descriptionShort = "Firm white snapper fillet. Made for batter and a beer.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 320;
		varQuantityMin = 0;
		varQuantityMax = 320;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_white_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_BlueCodFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Blue Cod Fillet";
		descriptionShort = "Sweet, flaky blue cod fillet. The pride of the deep south.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 190;
		varQuantityMin = 0;
		varQuantityMax = 190;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_white_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_HokiFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Hoki Fillet";
		descriptionShort = "Long, soft hoki fillet. You have eaten this in more fish fingers than you think.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 370;
		varQuantityMin = 0;
		varQuantityMax = 370;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_white_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_KahawaiFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Kahawai Fillet";
		descriptionShort = "Dark, oily kahawai fillet. Crying out for manuka smoke.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 360;
		varQuantityMin = 0;
		varQuantityMax = 360;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_dark_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 110, 55, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 55, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 230, 65, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 195, 105, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 240, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 55, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_KingfishFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Kingfish Fillet";
		descriptionShort = "A thick slab of kingfish. Good enough to eat raw, if you trust your knife.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 500;
		varQuantityMin = 0;
		varQuantityMax = 500;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_dark_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_dark_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 110, 55, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 55, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 230, 65, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 195, 105, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 240, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 55, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_TarakihiFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Tarakihi Fillet";
		descriptionShort = "Delicate tarakihi fillet. The fish and chip shop's best-kept secret.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 200;
		varQuantityMin = 0;
		varQuantityMax = 200;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_white_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_RedGurnardFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Red Gurnard Fillet";
		descriptionShort = "Firm pinkish gurnard fillet. Holds together in any pan.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 150;
		varQuantityMin = 0;
		varQuantityMax = 150;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_white_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_BrownTroutFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Brown Trout Fillet";
		descriptionShort = "Pink trout fillet. Butter, lemon, done.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 390;
		varQuantityMin = 0;
		varQuantityMax = 390;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_pink_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 110, 55, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 55, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 230, 65, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 195, 105, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 240, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 55, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_RainbowTroutFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Rainbow Trout Fillet";
		descriptionShort = "Bright pink rainbow trout fillet. Better smoked, and everyone will tell you so.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 340;
		varQuantityMin = 0;
		varQuantityMax = 340;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_pink_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_pink_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 110, 55, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 55, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 230, 65, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 195, 105, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 240, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 55, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
	class KB_LongfinEelFillet: MackerelFilletMeat
	{
		scope = 2;
		displayName = "Longfin Eel Fillet";
		descriptionShort = "Rich, fatty eel. Hang it over a smoky fire and be patient.";
		model = "KeybrosWildKai\Fish\data\fillet.p3d";
		weight = 0;
		weightPerQuantityUnit = 1;
		varQuantityInit = 410;
		varQuantityMin = 0;
		varQuantityMax = 410;
		hiddenSelections[] =
		{
			"camo"
		};
		hiddenSelectionsTextures[] =
		{
			"KeybrosWildKai\Fish\data\fillet_white_raw_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_baked_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_boiled_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_dried_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_burned_co.paa",
			"KeybrosWildKai\Fish\data\fillet_white_rotten_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"KeybrosWildKai\Fish\data\fillet_raw.rvmat",
			"KeybrosWildKai\Fish\data\fillet_baked.rvmat",
			"KeybrosWildKai\Fish\data\fillet_boiled.rvmat",
			"KeybrosWildKai\Fish\data\fillet_dried.rvmat",
			"KeybrosWildKai\Fish\data\fillet_burned.rvmat",
			"KeybrosWildKai\Fish\data\fillet_rotten.rvmat"
		};
		class Food
		{
			class FoodStages
			{
				class Raw
				{
					visual_properties[] = {0, 0, 0};
					nutrition_properties[] = {2, 90, 60, 1, 0, 4};
					cooking_properties[] = {0, 0};
				};
				class Rotten
				{
					visual_properties[] = {0, 5, 5};
					nutrition_properties[] = {2, 45, 30, 1, 0, 20};
					cooking_properties[] = {0, 0};
				};
				class Baked
				{
					visual_properties[] = {0, 1, 1};
					nutrition_properties[] = {2, 190, 70, 1, 0};
					cooking_properties[] = {70, 35};
				};
				class Boiled
				{
					visual_properties[] = {0, 2, 2};
					nutrition_properties[] = {2, 160, 110, 1, 0};
					cooking_properties[] = {70, 45};
				};
				class Dried
				{
					visual_properties[] = {0, 3, 3};
					nutrition_properties[] = {3, 190, 10, 1, 0};
					cooking_properties[] = {70, 120, 80};
				};
				class Burned
				{
					visual_properties[] = {0, 4, 4};
					nutrition_properties[] = {2, 45, 0, 1, 0, 16};
					cooking_properties[] = {100, 30};
				};
			};
			class FoodStageTransitions: MeatStageTransitions {};
		};
	};
};
