// KeybrosKiwiKai - Kiwi & Aussie Bakery Cabinet Classics
// Ready-to-eat unbranded bakery staples inheriting Edible_Base cleanly.
// Verified against DayZ 1.26+ P:\scripts\4_World\entities\itembase\edible_base.c

class Keybro_Bakery_Base extends Edible_Base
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

	override bool IsFruit()
	{
		return false;
	}

	override bool CanDecay()
	{
		return true;
	}

	// Flat Nutrition block (no FoodStages): match vanilla opened-can decay check
	// so Edible_Base.CanProcessDecay() does not dereference null m_FoodStage.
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

class Keybro_Bakery_Lamington_Chocolate extends Keybro_Bakery_Base
{
};

class Keybro_Bakery_Lamington_Raspberry extends Keybro_Bakery_Base
{
};

class Keybro_Bakery_Pavlova extends Keybro_Bakery_Base
{
};

class Keybro_Bakery_Afghan extends Keybro_Bakery_Base
{
	// Dry baked chocolate cornflake biscuits keep without decaying like cream cakes
	override bool CanDecay()
	{
		return false;
	}
};

class Keybro_Bakery_CustardSquare_Passionfruit extends Keybro_Bakery_Base
{
};

class Keybro_Bakery_CustardSquare_Pink extends Keybro_Bakery_Base
{
};
