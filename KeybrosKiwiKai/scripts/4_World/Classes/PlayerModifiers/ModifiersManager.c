modded class ModifiersManager
{
	protected KeybroSugarRushMdfr m_KeybroSugarRushMdfr;

	override void Init()
	{
		super.Init();
		AddModifier(new KeybrosVStaminaMdfr);

		m_KeybroSugarRushMdfr = new KeybroSugarRushMdfr;
		AddModifier(m_KeybroSugarRushMdfr);
	}

	KeybroSugarRushMdfr Keybro_GetSugarRushModifier()
	{
		return m_KeybroSugarRushMdfr;
	}
};
