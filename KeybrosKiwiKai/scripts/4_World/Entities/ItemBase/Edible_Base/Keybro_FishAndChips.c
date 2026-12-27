// KeybrosKiwiKai -- Fish & Chips Newspaper Parcel (Wrapped & Unwrapped)
// Drop-in 4_World script alongside Keybro_PiesAndRolls.c and ActionKeybroUnwrapFood.c.
// Verified against DayZ 1.26+ Edible_Base and Keybro_WrappedFood_Base / Keybro_UnwrappedPastry_Base.
//
// Lifecycle:
//   1. Keybro_FishAndChips_Wrapped spawns cold/raw wrapped in chippy newsprint (cannot be eaten wrapped).
//   2. Cooks/bakes on campfire stick, tripod pot, frying pan, gas stove, or smoker (CanBeCooked = true).
//   3. Once Baked/Boiled/Dried/Burned, ActionKeybroUnwrapFood ("Unwrap", 1.8s continuous) replaces it
//      in hands with Keybro_FishAndChips_Unwrapped via KeybroUnwrapFoodLambda, preserving exact
//      FoodStage, Temperature (SetTemperatureDirect), Health, and high-calorie squad meal quantity.
//   4. Keybro_FishAndChips_Unwrapped supports ActionEatBig and ActionForceFeed.

class Keybro_FishAndChips_Wrapped extends Keybro_WrappedFood_Base
{
	override string GetUnwrappedClassname()
	{
		return "Keybro_FishAndChips_Unwrapped";
	}
};

class Keybro_FishAndChips_Unwrapped extends Keybro_UnwrappedPastry_Base
{
};
