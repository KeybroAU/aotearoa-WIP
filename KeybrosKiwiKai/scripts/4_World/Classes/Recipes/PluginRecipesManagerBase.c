// KeybrosKiwiKai - Register CraftKeybroSausageSizzle recipe cleanly on 4_World init

modded class PluginRecipesManagerBase
{
	override void RegisterRecipies()
	{
		super.RegisterRecipies();

		RegisterRecipe(new CraftKeybroSausageSizzle);
	}
};
