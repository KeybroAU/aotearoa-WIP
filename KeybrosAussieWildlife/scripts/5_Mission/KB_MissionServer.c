modded class MissionServer
{
	protected ref KB_WildlifeSpawner m_KBWildlife;

	override void OnInit()
	{
		super.OnInit();
		m_KBWildlife = new KB_WildlifeSpawner();
	}

	override void OnUpdate(float timeslice)
	{
		super.OnUpdate(timeslice);

		if (m_KBWildlife)
		{
			m_KBWildlife.Update(timeslice);
		}
	}
}
