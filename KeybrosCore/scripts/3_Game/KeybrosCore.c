// Lists the loaded Keybros mods in the script log. Sends nothing anywhere.
class KeybrosCore
{
	static const string AUTHOR = "KeybroAU";

	// Any CfgMods entry with our author counts, so older mods show up without being repacked.
	static void LogLoadedMods()
	{
		int found = 0;
		int count = g_Game.ConfigGetChildrenCount("CfgMods");
		for (int i = 0; i < count; i++)
		{
			string className;
			g_Game.ConfigGetChildName("CfgMods", i, className);

			string path = "CfgMods " + className;
			string author;
			g_Game.ConfigGetText(path + " author", author);
			if (author != AUTHOR)
				continue;

			string version = "";
			if (g_Game.ConfigIsExisting(path + " version"))
				g_Game.ConfigGetText(path + " version", version);
			if (version == "")
				version = "not set";

			Print("[KeybrosCore] " + className + ", version " + version);
			found++;
		}
		Print("[KeybrosCore] Keybros mods loaded: " + found.ToString());
	}
};
