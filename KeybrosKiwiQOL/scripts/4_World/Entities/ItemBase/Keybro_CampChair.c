// KeybrosKiwiQOL -- Folding Camp Chair (Southern Bush & Tradie Blue)
// DayZ 1.26+ Enforce Script:
//   - Carryable & deployable via vanilla DayZ placement hologram (ActionTogglePlaceObject / ActionDeployObject)
//     or simple drop-and-place.
//   - Supports the visible right-armrest mesh cupholder proxy slot (`Keybro_CupholderCan`) for any
//     SodaCan_ColorBase (vanilla sodas + all KeybrosKiwiKai Kiwi/Aussie beer, RTD, and soda cans).
//   - Prevents putting the chair into cargo while a can is slotted in the cupholder (so cans do not
//     get lost inside folded cargo), while allowing hands carry and normal pickup when empty.

class Keybro_CampChair_ColorBase extends ItemBase
{
	protected static const string CUPHOLDER_SLOT = "Keybro_CupholderCan";

	override bool IsDeployable()
	{
		return true;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		if (HasCanInCupholder())
			return false;

		return true;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		if (!super.CanPutIntoHands(parent))
			return false;

		return true;
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;

		if (!attachment)
			return false;

		string slotName = InventorySlots.GetSlotName(slotId);
		if (slotName == CUPHOLDER_SLOT)
		{
			return attachment.IsKindOf("SodaCan_ColorBase");
		}

		return true;
	}

	bool HasCanInCupholder()
	{
		return FindAttachmentBySlotName(CUPHOLDER_SLOT) != null;
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionDeployObject);
	}
};

class Keybro_CampChair_Bush extends Keybro_CampChair_ColorBase
{
};

class Keybro_CampChair_Tradie extends Keybro_CampChair_ColorBase
{
};
