// KeybrosKiwiQOL - Cast-Iron Camp Oven (12 inch)
// Inherits vanilla Pot so it mounts directly on campfire tripods, stone ovens,
// fireplace cooking stands, and camp stoves, holds water/stews, and cooks snags/meats/veggies.

class Keybro_CampOven extends Pot
{
	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		if (parent && parent.IsKindOf("Keybro_CampOven"))
			return false;

		return true;
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		if (!super.CanReceiveItemIntoCargo(item))
			return false;

		if (item && item.IsKindOf("Keybro_CampOven"))
			return false;

		return true;
	}
};
