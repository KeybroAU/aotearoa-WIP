// KeybrosKiwiKai — Wrapped & Unwrapped NZ/AU Meat Pies and Sausage Rolls

// Verified against DayZ 1.26+ P:\scripts\4_World\entities\itembase\edible_base.c



class Keybro_WrappedFood_Base extends Edible_Base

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

		return false;

	}



	string GetUnwrappedClassname()

	{

		return "";

	}



	bool CanUnwrapFood()

	{

		if (!GetFoodStage())

			return false;



		if (IsFoodRaw() || IsFoodRotten())

			return false;



		return (IsFoodBaked() || IsFoodBoiled() || IsFoodDried() || IsFoodBurned());

	}



	override void SetActions()

	{

		super.SetActions();



		// Cannot eat while wrapped — defensively strip eating actions and expose Unwrap once cooked

		RemoveAction(ActionEat);

		RemoveAction(ActionEatBig);

		RemoveAction(ActionEatSmall);

		RemoveAction(ActionEatMeat);

		RemoveAction(ActionForceFeed);

		RemoveAction(ActionForceFeedSmall);



		AddAction(ActionKeybroUnwrapFood);

	}

};



class Keybro_MeatPie_Wrapped_Base extends Keybro_WrappedFood_Base

{

	override string GetUnwrappedClassname()

	{

		return "Keybro_MeatPie_Unwrapped";

	}

};



class Keybro_SausageRoll_Wrapped_Base extends Keybro_WrappedFood_Base

{

	override string GetUnwrappedClassname()

	{

		return "Keybro_SausageRoll_Unwrapped";

	}

};



class Keybro_UnwrappedPastry_Base extends Edible_Base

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

		AddAction(ActionEatBig);

	}

};



class Keybro_MeatPie_Unwrapped extends Keybro_UnwrappedPastry_Base

{

};



class Keybro_SausageRoll_Unwrapped extends Keybro_UnwrappedPastry_Base

{

};

