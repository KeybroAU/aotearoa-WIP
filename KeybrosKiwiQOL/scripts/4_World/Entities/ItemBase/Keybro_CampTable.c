// KeybrosKiwiQOL -- Folding Blow-Moulded Camp / Sausage Sizzle Trestle Table
// DayZ 1.26+ Enforce Script:
//   - Keybro_CampTable: deployed 1.8m folding HDPE trestle table with flat Y=0.740m
//     Geometry / FireGeometry / ViewGeometry surface for placing BBQs, Pie Warmers,
//     Chilly Bins, Swappa Crates, Jobsite Radios, and Toolboxes on top.
//   - Keybro_CampTable_Kit: folded briefcase carry kit (KitBase) that deploys Keybro_CampTable
//     and preserves proportional health when deployed or folded back up.

class Keybro_CampTable extends ItemBase
{
	override bool CanPutInCargo(EntityAI parent)
	{
		return false;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		return false;
	}

	override bool IsTakeable()
	{
		return false;
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroFoldCampTable);
	}
};

class Keybro_CampTable_Kit extends KitBase
{
	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		return false;
	}

	// These kit models have no Inventory/Placing proxy parts and take no rope,
	// so skip the vanilla KitBase setup for them.
	override void UpdateVisuals() {}

	override void UpdatePhysics() {}

	override void AssembleKit() {}

	override bool DisassembleOnLastDetach()
	{
		return false;
	}

	override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
	{
		super.OnPlacementComplete(player, position, orientation);

		if (!GetGame().IsServer())
			return;

		Object obj = GetGame().CreateObjectEx("Keybro_CampTable", position, ECE_PLACE_ON_SURFACE);
		Keybro_CampTable table = Keybro_CampTable.Cast(obj);
		if (table)
		{
			table.SetPosition(position);
			table.SetOrientation(orientation);
			float healthFrac = GetHealth01("", "");
			table.SetHealth01("", "", Math.Clamp(healthFrac, 0.25, 1.0));
		}

		DeleteSafe();
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionDeployObject);
	}
};
