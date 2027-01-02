// A server builds its world data twice, the second time when the gameplay settings load, and each build starts
// a fresh catch list. So the fish go in when the mission starts, and again on a server after the second build.
// InitialiseWorldData is left alone: the Aotearoa map replaces it with its own, which would skip ours.
modded class MissionBase
{
	void KB_AddCatchFish()
	{
		if (!m_WorldData)
			return;

		string world;
		g_Game.GetWorldName(world);
		world.ToLower();
		KB_FishCatching.AddTo(m_WorldData.GetCatchYieldBank(), world);
	}

	override void OnInit()
	{
		super.OnInit();
		KB_AddCatchFish();
	}
}

modded class MissionServer
{
	override void OnGameplayDataHandlerLoad()
	{
		super.OnGameplayDataHandlerLoad();
		KB_AddCatchFish();
	}
}
