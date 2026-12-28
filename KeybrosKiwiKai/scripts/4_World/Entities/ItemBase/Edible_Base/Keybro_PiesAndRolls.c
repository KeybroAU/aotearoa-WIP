// KeybrosKiwiKai -- Wrapped & Unwrapped NZ/AU Meat Pies and Sausage Rolls
// Verified against DayZ 1.30 P:\scripts\4_World\entities\itembase\edible_base.c
// Includes NZ Police Ten 7 "Always blow on the pie" hot-pastry warnings (>= 60 C hot, >= 80 C thermonuclear).

class KeybroHotPastryHelper
{
	static const float HOT_THRESHOLD_C = 60.0;
	static const float THERMONUCLEAR_THRESHOLD_C = 80.0;
	static const int WARNING_COOLDOWN_MS = 9000;
	static const float BLOW_COOLING_DELTA_C = 18.0;
	static const float MIN_COOLED_TEMP_C = 20.0;
	static const int MAX_TRACKED_PLAYERS = 256;

	protected static ref map<string, int> s_LastWarnTimeMs;

	static string GetPlayerCooldownKey(PlayerBase player)
	{
		if (!player)
			return "";

		PlayerIdentity id = player.GetIdentity();
		if (id)
			return id.GetId();

		int netLow = 0;
		int netHigh = 0;
		player.GetNetworkID(netLow, netHigh);
		return "local_" + netLow.ToString() + "_" + netHigh.ToString();
	}

	static string BuildWarningMessage(float tempC, bool isSausageRoll)
	{
		if (tempC >= THERMONUCLEAR_THRESHOLD_C)
		{
			if (isSausageRoll)
				return "Thermonuclear! Always blow on the pie... and the sausage roll. Safer communities together.";

			return "Thermonuclear! Always blow on the pie. Safer communities together.";
		}

		if (isSausageRoll)
			return "Too hot, mate! Always blow on the sausage roll. Safer communities together.";

		return "Whoa, piping hot! Always blow on the pie. Safer communities together.";
	}

	static bool TryWarnHotPastry(Edible_Base pastry, PlayerBase player, bool isSausageRoll)
	{
		if (!GetGame().IsServer())
			return false;

		if (!pastry || !player || !player.IsAlive())
			return false;

		if (GetGame().IsMultiplayer() && !player.GetIdentity())
			return false;

		if (!pastry.CanHaveTemperature())
			return false;

		float tempC = pastry.GetTemperature();
		if (tempC < HOT_THRESHOLD_C)
			return false;

		string playerKey = GetPlayerCooldownKey(player);
		if (playerKey == "")
			return false;

		int nowMs = GetGame().GetTime();
		if (!s_LastWarnTimeMs)
			s_LastWarnTimeMs = new map<string, int>();

		if (s_LastWarnTimeMs.Contains(playerKey))
		{
			int lastWarnMs = s_LastWarnTimeMs.Get(playerKey);
			if (nowMs >= lastWarnMs && (nowMs - lastWarnMs) < WARNING_COOLDOWN_MS)
				return false;
		}

		if (s_LastWarnTimeMs.Count() >= MAX_TRACKED_PLAYERS)
			s_LastWarnTimeMs.Clear();

		s_LastWarnTimeMs.Set(playerKey, nowMs);

		string msg = BuildWarningMessage(tempC, isSausageRoll);
		player.MessageImportant(msg);
		return true;
	}
};

class KeybroMeatPieHealthHelper
{
	static const float FULL_PIE_HEALTH_COLD = 15.0;
	static const float FULL_PIE_HEALTH_WARM = 18.0;
	static const float WARM_THRESHOLD_C = 40.0;
	static const float DEFAULT_PIE_MAX_QUANTITY = 200.0;

	static bool TryApplyPieHealthBoost(Edible_Base pie, float amount, PlayerBase consumer)
	{
		if (!GetGame().IsServer())
			return false;

		if (!pie || !consumer || !consumer.IsAlive())
			return false;

		if (amount <= 0.0)
			return false;

		// Only properly cooked (Baked, Boiled, Dried) pies grant comfort-food health recovery
		if (!pie.GetFoodStage())
			return false;

		if (pie.IsFoodRaw() || pie.IsFoodRotten() || pie.IsFoodBurned())
			return false;

		float maxHealth = consumer.GetMaxHealth("", "Health");
		float curHealth = consumer.GetHealth("", "Health");
		if (maxHealth <= 0.0 || curHealth <= 0.0 || curHealth >= maxHealth)
			return false;

		float maxQty = pie.GetQuantityMax();
		if (maxQty <= 0.0)
			maxQty = DEFAULT_PIE_MAX_QUANTITY;

		float fullPieHeal = FULL_PIE_HEALTH_COLD;
		if (pie.CanHaveTemperature() && pie.GetTemperature() >= WARM_THRESHOLD_C)
			fullPieHeal = FULL_PIE_HEALTH_WARM;

		float fraction = Math.Clamp(amount / maxQty, 0.0, 1.0);
		float healAmount = fullPieHeal * fraction;
		float actualHeal = Math.Min(healAmount, maxHealth - curHealth);
		if (actualHeal <= 0.0)
			return false;

		consumer.AddHealth("", "Health", actualHeal);
		return true;
	}
};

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

	bool IsHotPastryWarningEnabled()
	{
		return false;
	}

	bool IsSausageRollPastry()
	{
		return false;
	}

	void Keybro_TryWarnHotPastry(PlayerBase player)
	{
		if (!IsHotPastryWarningEnabled())
			return;

		KeybroHotPastryHelper.TryWarnHotPastry(this, player, IsSausageRollPastry());
	}

	bool CanUnwrapFood()
	{
		if (!GetFoodStage())
			return false;

		if (IsFoodRaw() || IsFoodRotten())
			return false;

		return (IsFoodBaked() || IsFoodBoiled() || IsFoodDried() || IsFoodBurned());
	}

	override void EEItemLocationChanged(notnull InventoryLocation oldLoc, notnull InventoryLocation newLoc)
	{
		super.EEItemLocationChanged(oldLoc, newLoc);

		if (!GetGame().IsServer())
			return;

		if (!IsHotPastryWarningEnabled())
			return;

		if (newLoc.GetType() == InventoryLocationType.HANDS && oldLoc.GetType() != InventoryLocationType.HANDS && oldLoc.GetType() != InventoryLocationType.TEMP)
		{
			if (newLoc.GetParent())
			{
				PlayerBase newPlayer = PlayerBase.Cast(newLoc.GetParent().GetHierarchyRootPlayer());
				if (newPlayer)
				{
					Keybro_TryWarnHotPastry(newPlayer);
				}
			}
		}
	}

	override void SetActions()
	{
		super.SetActions();

		// Cannot eat while wrapped -- defensively strip eating actions and expose Unwrap once cooked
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

	override bool IsHotPastryWarningEnabled()
	{
		return true;
	}

	override void OnConsume(float amount, PlayerBase consumer)
	{
		super.OnConsume(amount, consumer);

		KeybroMeatPieHealthHelper.TryApplyPieHealthBoost(this, amount, consumer);
	}
};

class Keybro_SausageRoll_Wrapped_Base extends Keybro_WrappedFood_Base
{
	override string GetUnwrappedClassname()
	{
		return "Keybro_SausageRoll_Unwrapped";
	}

	override bool IsHotPastryWarningEnabled()
	{
		return true;
	}

	override bool IsSausageRollPastry()
	{
		return true;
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

	bool IsHotPastryWarningEnabled()
	{
		return false;
	}

	bool IsSausageRollPastry()
	{
		return false;
	}

	bool IsMeatPieHealthBoostEnabled()
	{
		return false;
	}

	void Keybro_TryWarnHotPastry(PlayerBase player)
	{
		if (!IsHotPastryWarningEnabled())
			return;

		KeybroHotPastryHelper.TryWarnHotPastry(this, player, IsSausageRollPastry());
	}

	override void EEItemLocationChanged(notnull InventoryLocation oldLoc, notnull InventoryLocation newLoc)
	{
		super.EEItemLocationChanged(oldLoc, newLoc);

		if (!GetGame().IsServer())
			return;

		if (!IsHotPastryWarningEnabled())
			return;

		if (newLoc.GetType() == InventoryLocationType.HANDS && oldLoc.GetType() != InventoryLocationType.HANDS && oldLoc.GetType() != InventoryLocationType.TEMP)
		{
			if (newLoc.GetParent())
			{
				PlayerBase newPlayer = PlayerBase.Cast(newLoc.GetParent().GetHierarchyRootPlayer());
				if (newPlayer)
				{
					Keybro_TryWarnHotPastry(newPlayer);
				}
			}
		}
	}

	override void OnConsume(float amount, PlayerBase consumer)
	{
		super.OnConsume(amount, consumer);

		if (!GetGame().IsServer())
			return;

		if (!consumer)
			return;

		if (IsHotPastryWarningEnabled())
			Keybro_TryWarnHotPastry(consumer);

		if (IsMeatPieHealthBoostEnabled())
			KeybroMeatPieHealthHelper.TryApplyPieHealthBoost(this, amount, consumer);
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
	override bool IsHotPastryWarningEnabled()
	{
		return true;
	}

	override bool IsMeatPieHealthBoostEnabled()
	{
		return true;
	}

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionKeybroBlowOnPie);
	}
};

class Keybro_SausageRoll_Unwrapped extends Keybro_UnwrappedPastry_Base
{
	override bool IsHotPastryWarningEnabled()
	{
		return true;
	}

	override bool IsSausageRollPastry()
	{
		return true;
	}

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionKeybroBlowOnPie);
	}
};
