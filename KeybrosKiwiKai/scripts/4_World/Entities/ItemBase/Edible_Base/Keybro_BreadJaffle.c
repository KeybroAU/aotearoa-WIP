// KeybrosKiwiKai bread and cooked jaffle.
// Bread is the loaf the jaffle iron needs. The jaffle is the cooked result.

class Keybro_Bread extends Edible_Base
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
		return false;
	}

	override bool CanDecay()
	{
		return true;
	}

	override bool CanProcessDecay()
	{
		return !GetIsFrozen() && !(GetAgents() & eAgents.FOOD_POISON);
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionForceFeed);
		AddAction(ActionEatBig);
	}
};

class Keybro_Jaffle extends Edible_Base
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
		return false;
	}

	override bool CanDecay()
	{
		return true;
	}

	override bool CanProcessDecay()
	{
		return !GetIsFrozen() && !(GetAgents() & eAgents.FOOD_POISON);
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionForceFeed);
		AddAction(ActionEatBig);
	}
};
