// KeybrosKiwiQOL -- Unified Hologram projection mapping for deployable kits

modded class Hologram
{
	override string ProjectionBasedOnParent()
	{
		Keybro_RainwaterTank_Kit tankKit = Keybro_RainwaterTank_Kit.Cast(m_Parent);
		if (tankKit)
		{
			return tankKit.GetDeployedTankClassname();
		}

		Keybro_BushSwag_Kit_Base swagKit = Keybro_BushSwag_Kit_Base.Cast(m_Parent);
		if (swagKit)
		{
			return swagKit.GetDeployedSwagClassname();
		}

		Keybro_CampTable_Kit tableKit = Keybro_CampTable_Kit.Cast(m_Parent);
		if (tableKit)
		{
			return "Keybro_CampTable";
		}

		return super.ProjectionBasedOnParent();
	}
};
