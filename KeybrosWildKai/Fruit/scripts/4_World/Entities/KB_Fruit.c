// Fruit you can eat, cook, dry or let go off.
class KB_Fruit_Base: Edible_Base
{
	override bool IsFruit()
	{
		return true;
	}

	override bool CanBeCooked()
	{
		return true;
	}

	override bool CanBeCookedOnStick()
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
		AddAction(ActionEatFruit);
		AddAction(ActionCreateIndoorFireplace);
		AddAction(ActionCreateIndoorOven);
	}
}

// Too small to go on a stick.
class KB_Berries_Base: KB_Fruit_Base
{
	override bool CanBeCookedOnStick()
	{
		return false;
	}
}
