// Shared script parent for Keybros V energy cans (Original, future Guarana skins, etc.).
// Config children of Keybro_SodaCan_VEnergyBase pick this up via classname / inheritance.
class Keybro_SodaCan_VEnergyBase: SodaCan_ColorBase
{
	override void OnConsume(float amount, PlayerBase consumer)
	{
		super.OnConsume(amount, consumer);

		if (!consumer)
			return;

		ModifiersManager mods = consumer.GetModifiersManager();
		if (!mods)
			return;

		// Refresh timer on each sip (same pattern as Epinephrine.OnApply).
		if (mods.IsModifierActive(eModifiers.MDF_KEYBROS_V_STAMINA))
			mods.DeactivateModifier(eModifiers.MDF_KEYBROS_V_STAMINA);

		mods.ActivateModifier(eModifiers.MDF_KEYBROS_V_STAMINA);
	}
};

class Keybro_SodaCan_V: Keybro_SodaCan_VEnergyBase
{
};
