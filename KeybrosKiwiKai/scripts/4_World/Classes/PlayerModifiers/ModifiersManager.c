modded class ModifiersManager
{
	protected KeybroSugarRushMdfr m_KeybroSugarRushMdfr;

	override void Init()
	{
		super.Init();
		AddModifier(new KeybrosVStaminaMdfr);

		KeybroSugarRushMdfr mdfr = new KeybroSugarRushMdfr;
		AddModifier(mdfr);
		m_KeybroSugarRushMdfr = mdfr;
	}

	KeybroSugarRushMdfr Keybro_GetSugarRushModifier()
	{
		return m_KeybroSugarRushMdfr;
	}
};
