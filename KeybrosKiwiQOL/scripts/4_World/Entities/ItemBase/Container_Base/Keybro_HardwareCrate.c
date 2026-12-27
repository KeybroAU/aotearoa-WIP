// KeybrosKiwiQOL -- Heavy-Duty Hardware Crate & Tool Box
// DeployableContainer_Base subclass (10x10 cargo + 7 dedicated base-building tool slots).

class Keybro_HardwareCrate_Base extends DeployableContainer_Base
{
	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;
		if (parent && parent.IsKindOf("Keybro_HardwareCrate_Base"))
			return false;
		return IsEmpty();
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		if (!super.CanPutIntoHands(parent))
			return false;
		return true;
	}
};

class Keybro_HardwareCrate_Green extends Keybro_HardwareCrate_Base {};
class Keybro_HardwareCrate_Orange extends Keybro_HardwareCrate_Base {};
class Keybro_HardwareCrate_Steel extends Keybro_HardwareCrate_Base {};
