// KeybrosKiwiKai - Craft Hardware Store Sausage Sizzle
// Recipe: Cooked Keybro_ButcherSnag (Baked, Boiled, or Dried; never Raw/Rotten/Burned)
//       + Bread / Crackers / Pastry / Tomato / Onion (optional modded classes guarded cleanly).

class CraftKeybroSausageSizzle extends RecipeBase
{
	override void Init()
	{
		m_Name = "Make Hardware Sausage Sizzle";
		m_IsInstaRecipe = false;
		m_AnimationLength = 1.6;
		m_Specialty = 0.0;

		m_MinDamageIngredient[0] = -1;
		m_MaxDamageIngredient[0] = 3;
		m_MinQuantityIngredient[0] = 70;
		m_MaxQuantityIngredient[0] = -1;

		m_MinDamageIngredient[1] = -1;
		m_MaxDamageIngredient[1] = 3;
		m_MinQuantityIngredient[1] = -1;
		m_MaxQuantityIngredient[1] = -1;

		// Ingredient 0: Cooked Kiwi/Aussie Butcher Snag
		InsertIngredient(0, "Keybro_ButcherSnag");
		m_IngredientAddHealth[0] = 0;
		m_IngredientSetHealth[0] = -1;
		m_IngredientAddQuantity[0] = 0;
		m_IngredientDestroy[0] = true;
		m_IngredientUseSoftSkills[0] = false;

		// Ingredient 1: Vanilla Crackers / Tomato + optional modded bread/onion/pastry classes (safe guards)
		InsertIngredient(1, "Crackers");
		InsertIngredient(1, "Tomato");
		if (GetGame().ConfigIsExisting("CfgVehicles SlicedBread"))
		{
			InsertIngredient(1, "SlicedBread");
		}
		if (GetGame().ConfigIsExisting("CfgVehicles Bread"))
		{
			InsertIngredient(1, "Bread");
		}
		if (GetGame().ConfigIsExisting("CfgVehicles Onion"))
		{
			InsertIngredient(1, "Onion");
		}
		if (GetGame().ConfigIsExisting("CfgVehicles Keybro_Crackers_SaltedThins"))
		{
			InsertIngredient(1, "Keybro_Crackers_SaltedThins");
		}

		m_IngredientAddHealth[1] = 0;
		m_IngredientSetHealth[1] = -1;
		m_IngredientAddQuantity[1] = 0;
		m_IngredientDestroy[1] = true;
		m_IngredientUseSoftSkills[1] = false;

		// Result: Hardware Store Sausage Sizzle
		AddResult("Keybro_SausageSizzle");
		m_ResultSetFullQuantity[0] = true;
		m_ResultSetQuantity[0] = -1;
		m_ResultSetHealth[0] = -1;
		m_ResultInheritsHealth[0] = -1;
		m_ResultInheritsColor[0] = -1;
		m_ResultToInventory[0] = -2;
		m_ResultUseSoftSkills[0] = false;
		m_ResultReplacesIngredient[0] = -1;
	}

	override bool CanDo(ItemBase ingredients[], PlayerBase player)
	{
		if (!GetGame().ConfigIsExisting("CfgVehicles Keybro_SausageSizzle"))
			return false;

		Edible_Base snag = Edible_Base.Cast(ingredients[0]);
		if (!snag || snag.IsRuined())
			return false;

		// Must be freshly cooked (Baked, Boiled, or Dried) - reject Raw, Rotten, or Burned snags
		if (snag.IsFoodRaw() || snag.IsFoodRotten() || snag.IsFoodBurned())
			return false;

		ItemBase accompaniment = ingredients[1];
		if (!accompaniment || accompaniment.IsRuined())
			return false;

		Edible_Base edibleAcc = Edible_Base.Cast(accompaniment);
		if (edibleAcc && (edibleAcc.IsFoodRotten() || edibleAcc.IsFoodBurned()))
			return false;

		return true;
	}

	override void Do(ItemBase ingredients[], PlayerBase player, array<ItemBase> results, float specialty_weight)
	{
		if (!results || results.Count() == 0)
			return;

		Edible_Base snag = Edible_Base.Cast(ingredients[0]);
		Edible_Base sizzle = Edible_Base.Cast(results[0]);
		if (!sizzle)
			return;

		// Carry over warm BBQ temperature from the freshly grilled snag
		if (snag && snag.CanHaveTemperature() && sizzle.CanHaveTemperature())
		{
			float warmTemp = snag.GetTemperature();
			if (warmTemp > 25.0)
			{
				sizzle.SetTemperatureDirect(Math.Clamp(warmTemp, 25.0, 80.0));
			}
		}

		sizzle.SetQuantityMax();
	}
};
