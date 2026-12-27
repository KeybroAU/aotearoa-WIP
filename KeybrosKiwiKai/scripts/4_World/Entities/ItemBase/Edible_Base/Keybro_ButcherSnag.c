// KeybrosKiwiKai - Butcher Snag (Raw / Baked / Boiled / Dried / Burned)
// Cooks cleanly on Keybro_GasBBQ, Keybro_CampOven, Pot, FryingPan, or sharpened wooden stick.

class Keybro_ButcherSnag extends Edible_Base
{
	override bool CanBeCooked()
	{
		return true;
	}

	override bool CanBeCookedOnStick()
	{
		return true;
	}

	override bool IsMeat()
	{
		return true;
	}

	override bool CanDecay()
	{
		return true;
	}

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionForceFeed);
		AddAction(ActionEatMeat);
	}
};
