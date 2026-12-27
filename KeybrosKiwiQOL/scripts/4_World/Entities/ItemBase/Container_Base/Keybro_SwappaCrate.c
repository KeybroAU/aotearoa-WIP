// KeybrosKiwiQOL -- Authentic NZ Wooden Swappa Crate (12 x 745ml)
// DeployableContainer_Base subclass with 12 visible bottle proxy attachment slots
// (Keybro_CrateBottle_01..12) and a 6x4 utility cargo stash.

class Keybro_SwappaCrate extends DeployableContainer_Base
{
	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		// Prevent crate-in-crate nesting
		if (parent && parent.IsKindOf("Keybro_SwappaCrate"))
			return false;

		return IsEmpty();
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		if (!super.CanPutIntoHands(parent))
			return false;

		// Always carryable in hands even when loaded with a full dozen 745ml bottles
		return true;
	}

	override bool IsEmpty()
	{
		if (GetInventory())
		{
			if (GetInventory().AttachmentCount() > 0)
				return false;
		}
		return super.IsEmpty();
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
};
