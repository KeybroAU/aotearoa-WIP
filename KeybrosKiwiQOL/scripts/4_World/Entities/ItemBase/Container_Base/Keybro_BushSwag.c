// KeybrosKiwiQOL -- Canvas Bush Swag (Deployed Dome Swag + Rolled Packed Kit)
// DayZ 1.26+ Enforce Script:
//   - Deployed swag (`Keybro_BushSwag_Base`) extends DeployableContainer_Base with 5x6 (30-slot)
//     weatherproof dry stash cargo (dampens cargo wetness inside the PVC/canvas shell) and
//     packs cleanly back into its matching rolled kit when empty via ActionKeybroPackBushSwag.
//   - Rolled kit (`Keybro_BushSwag_Kit_Base`) extends KitBase and deploys into its matching
//     deployed swag variant preserving proportional health.

class Keybro_BushSwag_Base extends DeployableContainer_Base
{
	string GetPackedKitClassname()
	{
		return "Keybro_BushSwag_Kit_Khaki";
	}

	override bool IsOpen()
	{
		return true;
	}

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

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		if (!super.CanReceiveItemIntoCargo(item))
			return false;

		if (item && (item.IsKindOf("Keybro_BushSwag_Base") || item.IsKindOf("Keybro_BushSwag_Kit_Base")))
			return false;

		return true;
	}

	bool IsSwagCargoEmpty()
	{
		GameInventory inv = GetInventory();
		if (!inv)
			return true;

		CargoBase cargo = inv.GetCargo();
		if (cargo && cargo.GetItemCount() > 0)
			return false;

		if (inv.AttachmentCount() > 0)
			return false;

		return true;
	}

	override void OnCEIterate(float currentTime, float elapsedTime)
	{
		super.OnCEIterate(currentTime, elapsedTime);

		if (!GetGame().IsServer())
			return;

		if (IsRuined())
			return;

		// Keep items inside the waterproof PVC tub & 420gsm waxed canvas dry
		GameInventory inv = GetInventory();
		if (!inv)
			return;

		CargoBase cargo = inv.GetCargo();
		if (!cargo)
			return;

		int count = cargo.GetItemCount();
		int i = 0;
		ItemBase item = null;
		float wet = 0.0;
		for (i = 0; i < count; i++)
		{
			item = ItemBase.Cast(cargo.GetItem(i));
			if (!item)
				continue;

			wet = item.GetWet();
			if (wet > 0.05)
			{
				item.SetWet(Math.Max(0.0, wet - 0.05));
			}
		}
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroPackBushSwag);
	}
};

class Keybro_BushSwag_Khaki extends Keybro_BushSwag_Base
{
	override string GetPackedKitClassname()
	{
		return "Keybro_BushSwag_Kit_Khaki";
	}
};

class Keybro_BushSwag_Forest extends Keybro_BushSwag_Base
{
	override string GetPackedKitClassname()
	{
		return "Keybro_BushSwag_Kit_Forest";
	}
};

// =============================================================================
// ROLLED CANVAS BUSH SWAG KIT (carryable bedroll that deploys its matching swag)
// =============================================================================
class Keybro_BushSwag_Kit_Base extends KitBase
{
	string GetDeployedSwagClassname()
	{
		return "Keybro_BushSwag_Khaki";
	}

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

		string swagType = GetDeployedSwagClassname();
		if (swagType == "")
			return;

		Object obj = GetGame().CreateObjectEx(swagType, position, ECE_PLACE_ON_SURFACE);
		Keybro_BushSwag_Base swag = Keybro_BushSwag_Base.Cast(obj);
		if (swag)
		{
			swag.SetPosition(position);
			swag.SetOrientation(orientation);
			float healthFrac = GetHealth01("", "");
			swag.SetHealth01("", "", Math.Clamp(healthFrac, 0.25, 1.0));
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

class Keybro_BushSwag_Kit_Khaki extends Keybro_BushSwag_Kit_Base
{
	override string GetDeployedSwagClassname()
	{
		return "Keybro_BushSwag_Khaki";
	}
};

class Keybro_BushSwag_Kit_Forest extends Keybro_BushSwag_Kit_Base
{
	override string GetDeployedSwagClassname()
	{
		return "Keybro_BushSwag_Forest";
	}
};
