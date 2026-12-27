// KeybrosKiwiQOL - Waterproof Tradie Drybox (IP67)
// Rugged 6x4 (24-slot) waterproof Container_Base keeping matches, paper, batteries,
// and electronics dry in torrential Aotearoa rain (varWetMax = 0.0, heatIsolation = 0.8).

class Keybro_TradieDrybox_ColorBase extends Container_Base
{
	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		if (parent && parent.IsKindOf("Keybro_TradieDrybox_ColorBase"))
			return false;

		return true;
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		if (!super.CanReceiveItemIntoCargo(item))
			return false;

		if (item && item.IsKindOf("Keybro_TradieDrybox_ColorBase"))
			return false;

		return true;
	}

	override float GetWetMax()
	{
		return 0.0;
	}
};

class Keybro_TradieDrybox_Yellow extends Keybro_TradieDrybox_ColorBase {};
class Keybro_TradieDrybox_Olive extends Keybro_TradieDrybox_ColorBase {};
