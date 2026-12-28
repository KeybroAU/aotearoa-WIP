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

	// Flat Nutrition block (no FoodStages): keep IsMeat() false so Edible_Base.ProcessDecay()
	// uses the non-FoodStage food-poisoning decay path instead of dereferencing null m_FoodStage.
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
