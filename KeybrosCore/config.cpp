// Keybros Core: the shared mod the other Keybros mods depend on.
// A mod requires it by adding "KeybrosCore" to requiredAddons[] in its CfgPatches.
class CfgPatches
{
	class KeybrosCore
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data", "DZ_Scripts"};
	};
};

class CfgMods
{
	class KeybrosCore
	{
		dir = "KeybrosCore";
		name = "Keybros Core";
		author = "KeybroAU";
		version = "0.1";
		type = "mod";
		dependencies[] = {"Game", "World", "Mission"};
		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = {"KeybrosCore/scripts/3_Game"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"KeybrosCore/scripts/5_Mission"};
			};
		};
	};
};
