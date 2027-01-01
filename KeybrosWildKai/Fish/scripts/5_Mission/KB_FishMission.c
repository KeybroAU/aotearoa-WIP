// The constructor, not InitialiseWorldData: the Aotearoa map replaces that one with its own, which would skip
// this whenever the map loads after this mod. By the time this runs the map's own fish are in place.
modded class MissionBase
{
	void MissionBase()
	{
		string world;
		g_Game.GetWorldName(world);
		world.ToLower();
		if (m_WorldData)
			KB_FishCatching.AddTo(m_WorldData.GetCatchYieldBank(), world);
	}
}
