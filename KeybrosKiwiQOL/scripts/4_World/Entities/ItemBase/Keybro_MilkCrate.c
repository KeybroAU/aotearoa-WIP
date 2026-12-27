// KeybrosKiwiQOL -- NZ Dairy Milk Crate (Aotearoa Dairy / Southern Farms / Green Pastures)
// DayZ 1.26+ Enforce Script:
//   - Open-top 6x4 (24-slot) quick-grab Container_Base stash crate.
//   - Prevents recursive nesting of milk crates inside other milk crates.
//   - Deployable/placeable neatly on floors, shelves, and workbenches.

class Keybro_MilkCrate_ColorBase extends Container_Base
{
	override bool IsDeployable()
	{
		return true;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		if (parent && parent.IsKindOf("Keybro_MilkCrate_ColorBase"))
			return false;

		return true;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		if (!super.CanPutIntoHands(parent))
			return false;

		return true;
	}

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
};

class Keybro_MilkCrate_Blue extends Keybro_MilkCrate_ColorBase
{
};

class Keybro_MilkCrate_Red extends Keybro_MilkCrate_ColorBase
{
};

class Keybro_MilkCrate_Green extends Keybro_MilkCrate_ColorBase
{
};
