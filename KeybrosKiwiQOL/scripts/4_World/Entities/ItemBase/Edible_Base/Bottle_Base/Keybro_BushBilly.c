// KeybrosKiwiQOL -- Bush Billy / 2L Stainless Steel Camp Kettle
// Inherits vanilla Pot (cooking equipment, boiling, tripod/stove mounting) and adds:
//   - Optional "Keybro_WrappingPaper" attachment slot (accepts vanilla Paper)
//   - Beer-Battered Fish & Chips recipe helpers used by ActionKeybroCraftFishAndChips
//     (in-hands) and ActionKeybroCraftFishAndChipsTarget (ground / cooking stand).
//
// Safe to load standalone without KeybrosKiwiKai via GetGame().ConfigIsExisting() guards.

class Keybro_BushBilly extends Pot
{
	static const string SLOT_WRAPPING_PAPER = "Keybro_WrappingPaper";
	static const string RESULT_WRAPPED      = "Keybro_FishAndChips_Wrapped";
	static const string RESULT_UNWRAPPED    = "Keybro_FishAndChips_Unwrapped";

	static const int   REQUIRED_POTATOES     = 2;
	static const int   REQUIRED_FISH_FILLETS = 2;
	static const float MIN_FILLET_QTY_NORM   = 0.5;
	static const float MIN_BEER_QTY_NORM     = 0.5;

	protected static ref TStringArray s_KeybroBeerClassesLower;

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionKeybroCraftFishAndChips);
		AddAction(ActionKeybroCraftFishAndChipsTarget);
	}

	static TStringArray GetKeybroBeerClassesLower()
	{
		if (!s_KeybroBeerClassesLower)
		{
			s_KeybroBeerClassesLower = new TStringArray();

			// Live in KeybrosKiwiKai\config.cpp (11 NZ/AU beers)
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_4x");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_xxxxbitter");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_exportgold");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_greatnorthern");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_speights");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_steinlager");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_taranaki");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_tooheys");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_tui");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_carltondry");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_pureblonde");

			// Aussie Wave 2 staged (config_wave2_snippet.cpp)
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_cooperspaleale");

			// Planned / KEY-100 NZ/AU beers (forward-compatible string matches; safe if unloaded)
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_vb");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_tooheysnew");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_hahnsuperdry");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_lionred");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_lionbrown");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_monteithsoriginal");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_dbdraught");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_waikato");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_waikatodraught");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_macsgold");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_xxxxgold");
			s_KeybroBeerClassesLower.Insert("keybro_sodacan_coronaextra");
		}

		return s_KeybroBeerClassesLower;
	}

	static bool IsKeybroBeerCan(ItemBase item)
	{
		if (!item || item.IsRuined())
			return false;

		string typeName = item.GetType();
		typeName.ToLower();

		TStringArray beers = GetKeybroBeerClassesLower();
		if (beers.Find(typeName) == -1)
			return false;

		// Require at least 50% of the beer can remaining for the batter
		if (item.GetQuantityMax() > 0 && item.GetQuantityNormalized() < MIN_BEER_QTY_NORM)
			return false;

		return true;
	}

	static bool IsQualifyingPotato(ItemBase item)
	{
		if (!item || item.IsRuined())
			return false;

		if (!item.IsKindOf("Potato"))
			return false;

		Edible_Base edible = Edible_Base.Cast(item);
		if (!edible)
			return false;

		if (edible.IsFoodRotten() || edible.IsFoodBurned())
			return false;

		if (edible.GetQuantityMax() > 0 && edible.GetQuantity() <= 0)
			return false;

		return true;
	}

	static bool IsQualifyingRawFishFillet(ItemBase item)
	{
		if (!item || item.IsRuined())
			return false;

		bool isFishFillet = item.IsKindOf("CarpFilletMeat") || item.IsKindOf("MackerelFilletMeat") || item.IsKindOf("SteelheadTroutFilletMeat") || item.IsKindOf("WalleyePollockFilletMeat");

		if (!isFishFillet)
			return false;

		Edible_Base edible = Edible_Base.Cast(item);
		if (!edible || !edible.GetFoodStage())
			return false;

		if (edible.GetFoodStageType() != FoodStageType.RAW)
			return false;

		if (edible.IsFoodRotten() || edible.IsFoodBurned())
			return false;

		if (edible.GetQuantityNormalized() < MIN_FILLET_QTY_NORM)
			return false;

		return true;
	}

	ItemBase GetAttachedWrappingPaper()
	{
		ItemBase paper = ItemBase.Cast(FindAttachmentBySlotName(SLOT_WRAPPING_PAPER));
		if (!paper || paper.IsRuined())
			return null;

		if (!paper.IsKindOf("Paper"))
			return null;

		return paper;
	}

	string GetFishAndChipsResultClassname()
	{
		if (GetAttachedWrappingPaper())
			return RESULT_WRAPPED;

		return RESULT_UNWRAPPED;
	}

	bool FindFishAndChipsIngredients(out array<ItemBase> potatoes, out array<ItemBase> fillets, out ItemBase beerCan, out ItemBase paperAttachment)
	{
		potatoes = new array<ItemBase>();
		fillets = new array<ItemBase>();
		beerCan = null;
		paperAttachment = GetAttachedWrappingPaper();

		if (IsRuined() || !GetInventory())
			return false;

		CargoBase cargo = GetInventory().GetCargo();
		if (!cargo)
			return false;

		int itemCount = cargo.GetItemCount();
		for (int i = 0; i < itemCount; i++)
		{
			ItemBase cargoItem = ItemBase.Cast(cargo.GetItem(i));
			if (!cargoItem || cargoItem.IsRuined())
				continue;

			if (potatoes.Count() < REQUIRED_POTATOES && IsQualifyingPotato(cargoItem))
			{
				potatoes.Insert(cargoItem);
				continue;
			}

			if (fillets.Count() < REQUIRED_FISH_FILLETS && IsQualifyingRawFishFillet(cargoItem))
			{
				fillets.Insert(cargoItem);
				continue;
			}

			if (!beerCan && IsKeybroBeerCan(cargoItem))
			{
				beerCan = cargoItem;
				continue;
			}
		}

		return (potatoes.Count() >= REQUIRED_POTATOES && fillets.Count() >= REQUIRED_FISH_FILLETS && beerCan != null);
	}

	bool CanCraftFishAndChips(out bool hasWrappingPaper)
	{
		hasWrappingPaper = (GetAttachedWrappingPaper() != null);

		string resultClass = RESULT_UNWRAPPED;
		if (hasWrappingPaper)
			resultClass = RESULT_WRAPPED;

		// Cross-mod guard: safely no-op if KeybrosKiwiKai is not loaded
		if (!GetGame().ConfigIsExisting("CfgVehicles " + resultClass))
			return false;

		array<ItemBase> potatoes;
		array<ItemBase> fillets;
		ItemBase beerCan;
		ItemBase paperAtt;
		return FindFishAndChipsIngredients(potatoes, fillets, beerCan, paperAtt);
	}

	bool CraftFishAndChipsServer(PlayerBase player)
	{
		if (!GetGame().IsServer() || !player)
			return false;

		array<ItemBase> potatoes;
		array<ItemBase> fillets;
		ItemBase beerCan;
		ItemBase paperAtt;
		if (!FindFishAndChipsIngredients(potatoes, fillets, beerCan, paperAtt))
			return false;

		string resultClass = RESULT_UNWRAPPED;
		if (paperAtt)
			resultClass = RESULT_WRAPPED;

		if (!GetGame().ConfigIsExisting("CfgVehicles " + resultClass))
			return false;

		// Consume exact recipe ingredients synchronously before spawning result into Billy cargo
		int i;
		for (i = 0; i < REQUIRED_POTATOES; i++)
		{
			GetGame().ObjectDelete(potatoes[i]);
		}
		for (i = 0; i < REQUIRED_FISH_FILLETS; i++)
		{
			GetGame().ObjectDelete(fillets[i]);
		}
		GetGame().ObjectDelete(beerCan);

		if (paperAtt)
		{
			GetGame().ObjectDelete(paperAtt);
		}

		EntityAI spawned = GetInventory().CreateInInventory(resultClass);
		if (!spawned)
		{
			// Fallback: drop at player's feet if unrelated items blocked Billy cargo space
			spawned = EntityAI.Cast(GetGame().CreateObjectEx(resultClass, player.GetPosition(), ECE_PLACE_ON_SURFACE));
		}

		Edible_Base resultFood = Edible_Base.Cast(spawned);
		if (resultFood)
		{
			if (resultFood.GetFoodStage())
			{
				resultFood.ChangeFoodStage(FoodStageType.RAW);
			}
			resultFood.SetQuantityMax();
			resultFood.UpdateVisualsEx(true);
			resultFood.Synchronize();
		}

		return (spawned != null);
	}
};
