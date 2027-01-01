// A tree, vine or bush with fruit on it. The server keeps count of what is left, and fruit grows back
// over time. A server restart fills every plant again.
class KB_FruitPlant_Base: BuildingSuper
{
	protected float m_KBFruitLeft = -1;
	protected float m_KBCountedAt;

	// Players walk and look around it like a tree, so it shouldn't count as a building.
	override bool IsBuilding()
	{
		return false;
	}

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionKBPickFruit);
	}

	string KBGetFruitType()
	{
		return ConfigGetString("kbFruit");
	}

	protected void KBCountFruit()
	{
		float now = g_Game.GetTickTime();
		int stock = ConfigGetInt("kbStock");
		if (m_KBFruitLeft < 0)
		{
			m_KBFruitLeft = stock;
		}
		else
		{
			float minutes = ConfigGetFloat("kbRegrowMinutes");
			if (minutes > 0)
				m_KBFruitLeft = m_KBFruitLeft + (now - m_KBCountedAt) / (minutes * 60);
		}

		m_KBFruitLeft = Math.Min(m_KBFruitLeft, stock);
		m_KBCountedAt = now;
	}

	// Server: takes up to one handful off the plant and returns how many came off.
	int KBTakeFruit()
	{
		KBCountFruit();
		int ripe = Math.Floor(m_KBFruitLeft);
		int picked = Math.Min(ripe, ConfigGetInt("kbPerPick"));
		m_KBFruitLeft = m_KBFruitLeft - picked;
		return picked;
	}
}
