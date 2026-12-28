// KeybrosKiwiKai -- Screw-Top Glass Spread Jars (Closed & Opened)
// Replaces UnknownFoodCan / UnknownFoodCan_Opened (which injected eAgents.FOOD_POISON)
// with authentic bare-handed twist-lid jars inheriting from vanilla Marmalade.
//
// Behaviour:
//   - Closed jars (Keybro_SpreadJar_Closed_Base) cannot be eaten directly.
//     Players twist the screw-top lid off bare-handed via vanilla ActionOpen (no can opener needed),
//     swapping cleanly to "<Classname>_Opened" via ReplaceEdibleWithNew().
//   - Opened jars (Keybro_SpreadJar_Opened_Base extends Marmalade) expose ActionEatBig & ActionForceFeed,
//     use glass-jar sound events, do not decay, and carry ZERO food-poisoning agents.

class Keybro_SpreadJar_Closed_Base extends Marmalade
{
	override bool IsOpen()
	{
		return false;
	}

	override bool CanDecay()
	{
		return false;
	}

	override void Open()
	{
		ReplaceEdibleWithNew(GetType() + "_Opened");
	}

	override void SetActions()
	{
		super.SetActions();

		// Sealed screw-top jar: remove eating actions until lid is twisted off
		RemoveAction(ActionEat);
		RemoveAction(ActionEatBig);
		RemoveAction(ActionEatSmall);
		RemoveAction(ActionForceFeed);
		RemoveAction(ActionForceFeedSmall);

		AddAction(ActionOpen);
	}
};

class Keybro_SpreadJar_Opened_Base extends Marmalade
{
	override bool IsOpen()
	{
		return true;
	}

	override bool CanDecay()
	{
		return false;
	}
};

// Concrete classes (linked 1:1 to CfgVehicles entries in config.cpp)
class Keybro_Can_PB extends Keybro_SpreadJar_Closed_Base {};
class Keybro_Can_PB_Opened extends Keybro_SpreadJar_Opened_Base {};

class Keybro_Can_BegaPeanutButter extends Keybro_SpreadJar_Closed_Base {};
class Keybro_Can_BegaPeanutButter_Opened extends Keybro_SpreadJar_Opened_Base {};

class Keybro_Jar_Vegemite extends Keybro_SpreadJar_Closed_Base {};
class Keybro_Jar_Vegemite_Opened extends Keybro_SpreadJar_Opened_Base {};

class Keybro_Jar_MarmiteNZ extends Keybro_SpreadJar_Closed_Base {};
class Keybro_Jar_MarmiteNZ_Opened extends Keybro_SpreadJar_Opened_Base {};

class Keybro_Jar_Promite extends Keybro_SpreadJar_Closed_Base {};
class Keybro_Jar_Promite_Opened extends Keybro_SpreadJar_Opened_Base {};

class Keybro_Jar_Bonox extends Keybro_SpreadJar_Closed_Base {};
class Keybro_Jar_Bonox_Opened extends Keybro_SpreadJar_Opened_Base {};

// Pop-top dry powder tins (bare-handed open -> _Opened, zero UnknownFoodCan poison, zero sliced peaches)
class Keybro_MiloTin_Closed_Base extends Keybro_SpreadJar_Closed_Base {};
class Keybro_MiloTin_Opened_Base extends Keybro_SpreadJar_Opened_Base {};

class Keybro_Can_MiloPowder extends Keybro_MiloTin_Closed_Base {};
class Keybro_Can_MiloPowder_Opened extends Keybro_MiloTin_Opened_Base {};
