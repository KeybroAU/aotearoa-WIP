// KeybrosKiwiKai - Hardware Store Sausage Sizzle
// Ready-to-eat Kiwi/Aussie comfort food (diagonal folded thick white bread,
// freshly grilled butcher snag, golden caramelized onions, glossy tomato sauce).

class Keybro_SausageSizzle extends Edible_Base
{
	override bool CanBeCooked()
	{
		return false;
	}

	override bool CanBeCookedOnStick()
	{
		return false;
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
		AddAction(ActionEatBig);
	}
};
