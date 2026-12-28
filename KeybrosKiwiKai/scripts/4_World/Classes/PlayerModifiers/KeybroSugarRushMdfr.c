// KeybrosKiwiKai -- Sugar Rush Stamina Boost (DayZ 1.30)
// Registers dedicated EStaminaMultiplierTypes entries on StaminaHandler so Sugar Rush
// composes cleanly with vanilla modifiers and KeybrosVStaminaMdfr (EPINEPHRINE) and syncs
// stamina recovery/depletion multipliers cleanly to multiplayer clients.

modded enum EStaminaMultiplierTypes
{
	KEYBRO_SUGAR_RUSH_LIGHT = 92101,
	KEYBRO_SUGAR_RUSH_HIGH = 92102,
	KEYBRO_SUGAR_RUSH_ENERGY = 92103
};

modded class StaminaHandler
{
	override void Init()
	{
		super.Init();

		if (m_RegisteredRecoveryModifiers)
		{
			m_RegisteredRecoveryModifiers.Insert(EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_LIGHT, KeybroSugarRushHelper.RECOVERY_MULT_LIGHT);
			m_RegisteredRecoveryModifiers.Insert(EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_HIGH, KeybroSugarRushHelper.RECOVERY_MULT_HIGH);
			m_RegisteredRecoveryModifiers.Insert(EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_ENERGY, KeybroSugarRushHelper.RECOVERY_MULT_ENERGY);
		}

		if (m_RegisteredDepletionModifiers)
		{
			m_RegisteredDepletionModifiers.Insert(EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_LIGHT, KeybroSugarRushHelper.DEPLETION_MULT_LIGHT);
			m_RegisteredDepletionModifiers.Insert(EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_HIGH, KeybroSugarRushHelper.DEPLETION_MULT_HIGH);
			m_RegisteredDepletionModifiers.Insert(EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_ENERGY, KeybroSugarRushHelper.DEPLETION_MULT_ENERGY);
		}
	}
};

class KeybroSugarRushMdfr : ModifierBase
{
	static const int NOTIFY_COOLDOWN_MS = 20000;

	protected float m_RemainingTime;
	protected int m_ActiveTierRank;
	protected EStaminaMultiplierTypes m_ActiveMultiplierType;
	protected bool m_HasActiveMultiplier;
	protected int m_LastNotifyTimeMs;

	override void Init()
	{
		m_TrackActivatedTime = true;
		// Keep non-persistent: short-lived buff does not need save serialization and
		// avoids vanilla ModifiersManager.OnStoreLoad issues if a mod is ever removed.
		m_IsPersistent = false;
		m_ID = eModifiers.MDF_KEYBROS_SUGAR_RUSH;
		m_TickIntervalInactive = DEFAULT_TICK_TIME_INACTIVE;
		m_TickIntervalActive = 1.0;
		DisableActivateCheck();
	}

	override bool ActivateCondition(PlayerBase player)
	{
		return false;
	}

	override void OnReconnect(PlayerBase player)
	{
		OnActivate(player);
	}

	override string GetDebugText()
	{
		float remaining = Math.Max(0.0, m_RemainingTime);
		return remaining.ToString();
	}

	override void OnActivate(PlayerBase player)
	{
		if (!player)
			return;

		if (m_ActiveTierRank <= 0)
		{
			m_ActiveTierRank = KeybroSugarRushHelper.TIER_LIGHT;
			m_ActiveMultiplierType = EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_LIGHT;
			if (m_RemainingTime <= 0.0)
				m_RemainingTime = KeybroSugarRushHelper.DURATION_LIGHT_S;
		}

		ActivateCurrentMultiplier(player);
	}

	override void OnTick(PlayerBase player, float deltaT)
	{
		if (m_RemainingTime > 0.0)
			m_RemainingTime -= deltaT;
	}

	override void OnDeactivate(PlayerBase player)
	{
		DeactivateCurrentMultiplier(player);
		m_ActiveTierRank = 0;
		m_RemainingTime = 0.0;
	}

	override bool DeactivateCondition(PlayerBase player)
	{
		return m_RemainingTime <= 0.0;
	}

	protected void ActivateCurrentMultiplier(PlayerBase player)
	{
		if (!player || m_HasActiveMultiplier || m_ActiveTierRank <= 0)
			return;

		StaminaHandler handler = player.GetStaminaHandler();
		if (!handler)
			return;

		handler.ActivateRecoveryModifier(m_ActiveMultiplierType);
		handler.ActivateDepletionModifier(m_ActiveMultiplierType);
		m_HasActiveMultiplier = true;
	}

	protected void DeactivateCurrentMultiplier(PlayerBase player)
	{
		if (!m_HasActiveMultiplier)
			return;

		if (player)
		{
			StaminaHandler handler = player.GetStaminaHandler();
			if (handler)
			{
				handler.DeactivateRecoveryModifier(m_ActiveMultiplierType);
				handler.DeactivateDepletionModifier(m_ActiveMultiplierType);
			}
		}

		m_HasActiveMultiplier = false;
	}

	protected void TryNotifyPlayer(PlayerBase player, int tierRank)
	{
		if (!player || !player.IsAlive())
			return;

		if (GetGame().IsMultiplayer() && !player.GetIdentity())
			return;

		int nowMs = GetGame().GetTime();
		if (m_LastNotifyTimeMs > 0 && nowMs >= m_LastNotifyTimeMs && (nowMs - m_LastNotifyTimeMs) < NOTIFY_COOLDOWN_MS)
			return;

		m_LastNotifyTimeMs = nowMs;
		player.MessageStatus(KeybroSugarRushHelper.GetStatusMessage(tierRank));
	}

	void ApplySugarRush(PlayerBase player, int tierRank, EStaminaMultiplierTypes multType, float durationSec, float instantStaminaBoost)
	{
		if (!GetGame().IsServer())
			return;

		if (!player || !player.IsAlive())
			return;

		ModifiersManager mods = player.GetModifiersManager();
		if (!mods)
			return;

		// 1. Immediate stamina kick, clamped safely to the player's load-adjusted stamina cap
		StaminaHandler handler = player.GetStaminaHandler();
		if (handler && instantStaminaBoost > 0.0)
		{
			float maxStamina = handler.GetStaminaMax();
			float cap = handler.GetStaminaCap();
			if (cap > 0.0 && cap < maxStamina)
				maxStamina = cap;
			if (maxStamina <= 0.0)
				maxStamina = 100.0;

			float curStamina = handler.GetStamina();
			if (curStamina < maxStamina)
			{
				float nextStamina = Math.Min(maxStamina, curStamina + instantStaminaBoost);
				handler.SetStamina(nextStamina);
			}
		}

		// 2. Timed stamina recovery/depletion buff (refreshes cleanly without infinite stacking or tier downgrade)
		bool wasActive = mods.IsModifierActive(eModifiers.MDF_KEYBROS_SUGAR_RUSH);
		bool shouldNotify = false;

		if (!wasActive)
		{
			m_ActiveTierRank = tierRank;
			m_ActiveMultiplierType = multType;
			m_RemainingTime = durationSec;
			mods.ActivateModifier(eModifiers.MDF_KEYBROS_SUGAR_RUSH);
			shouldNotify = true;
		}
		else if (tierRank > m_ActiveTierRank)
		{
			DeactivateCurrentMultiplier(player);
			m_ActiveTierRank = tierRank;
			m_ActiveMultiplierType = multType;
			ActivateCurrentMultiplier(player);
			m_RemainingTime = Math.Max(m_RemainingTime, durationSec);
			shouldNotify = true;
		}
		else if (tierRank == m_ActiveTierRank)
		{
			m_RemainingTime = Math.Max(m_RemainingTime, durationSec);
		}

		if (shouldNotify)
			TryNotifyPlayer(player, tierRank);
	}
};

class KeybroSugarRushHelper
{
	static const int TIER_LIGHT = 1;
	static const int TIER_HIGH = 2;
	static const int TIER_ENERGY = 3;

	// Immediate stamina boost per standard (~50 unit) bite/sip
	static const float INSTANT_BOOST_LIGHT = 10.0;
	static const float INSTANT_BOOST_HIGH = 15.0;
	static const float INSTANT_BOOST_ENERGY = 25.0;

	// Reference consume chunk used to scale immediate stamina boost gently on partial bites/sips
	static const float REFERENCE_CONSUME_AMOUNT = 50.0;
	static const float MIN_CONSUME_SCALE = 0.4;
	static const float MAX_CONSUME_SCALE = 1.25;

	// Timed Sugar Rush durations (seconds)
	static const float DURATION_LIGHT_S = 45.0;
	static const float DURATION_HIGH_S = 55.0;
	static const float DURATION_ENERGY_S = 65.0;

	// StaminaHandler recovery & depletion multipliers per tier
	static const float RECOVERY_MULT_LIGHT = 1.35;
	static const float RECOVERY_MULT_HIGH = 1.55;
	static const float RECOVERY_MULT_ENERGY = 1.85;

	static const float DEPLETION_MULT_LIGHT = 0.85;
	static const float DEPLETION_MULT_HIGH = 0.75;
	static const float DEPLETION_MULT_ENERGY = 0.65;

	protected static ref map<string, int> s_SugarItems;

	protected static void RegisterSugarItem(string className, int tier)
	{
		string key = className;
		key.ToLower();
		s_SugarItems.Set(key, tier);
	}

	protected static void EnsureInitialized()
	{
		if (s_SugarItems)
			return;

		s_SugarItems = new map<string, int>();

		// --- Tier 3: Energy Drinks (3 items) ---
		// Note: Keybro_SodaCan_V also keeps its existing 300s KeybrosVStaminaMdfr without conflict.
		RegisterSugarItem("Keybro_SodaCan_LiftPlus", TIER_ENERGY);
		RegisterSugarItem("Keybro_SodaCan_WhiteMonster", TIER_ENERGY);
		RegisterSugarItem("Keybro_SodaCan_V", TIER_ENERGY);

		// --- Tier 2: Soft Drinks (5 items) ---
		RegisterSugarItem("Keybro_SodaCan_LnP", TIER_HIGH);
		RegisterSugarItem("Keybro_SodaCan_FreshUpApple", TIER_HIGH);
		RegisterSugarItem("Keybro_SodaCan_FoxtonCreamingSoda", TIER_HIGH);
		RegisterSugarItem("Keybro_SodaCan_BundabergLLB", TIER_HIGH);
		RegisterSugarItem("Keybro_SodaCan_BundabergPassionfruit", TIER_HIGH);

		// --- Tier 2: Lolly Pouches & Candy (12 lolly pouches + Spaceman candy sticks = 13 items) ---
		RegisterSugarItem("Keybro_Crackers_Jetplanes", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_Minties", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_WineGums", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_FruitBurst", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_LollyScramble", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_PineappleLumps", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_HokeyPokey", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_MilkBottles", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_Milkshakes", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_SnakesAlive", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_DarrellLeaLiquorice", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_Jaffas", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_Spaceman", TIER_HIGH);

		// --- Tier 2: Chocolate Blocks, Single Chocolate Bars & Aeroplane Jelly (13 items) ---
		RegisterSugarItem("Keybro_Zagorky_CM", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_DarkW", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_PS", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_DairyMilkHazelnut", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_CherryRipe", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_Crunchie", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_Picnic", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_CadburyTwirl", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_CadburyBoost", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_Flake", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_CaramelloKoala", TIER_HIGH);
		RegisterSugarItem("Keybro_Zagorky_VioletCrumble", TIER_HIGH);
		RegisterSugarItem("Keybro_Crackers_AeroplaneJelly", TIER_HIGH);

		// --- Tier 2: Kiwi Bakery Treats (6 items) ---
		RegisterSugarItem("Keybro_Bakery_Lamington_Chocolate", TIER_HIGH);
		RegisterSugarItem("Keybro_Bakery_Lamington_Raspberry", TIER_HIGH);
		RegisterSugarItem("Keybro_Bakery_Pavlova", TIER_HIGH);
		RegisterSugarItem("Keybro_Bakery_Afghan", TIER_HIGH);
		RegisterSugarItem("Keybro_Bakery_CustardSquare_Passionfruit", TIER_HIGH);
		RegisterSugarItem("Keybro_Bakery_CustardSquare_Pink", TIER_HIGH);

		// --- Tier 2: Concentrated Sweet Staples (2 items) ---
		RegisterSugarItem("Keybro_Honey_Manuka", TIER_HIGH);
		RegisterSugarItem("Keybro_Can_MiloPowder_Opened", TIER_HIGH);

		// --- Tier 1: Sweet Biscuits & Cookies (15 items -- excludes savory SAO, Jatz, Shapes) ---
		RegisterSugarItem("Keybro_Zagorky_TimTam", TIER_LIGHT);
		RegisterSugarItem("Keybro_Zagorky_TimTamDoubleCoat", TIER_LIGHT);
		RegisterSugarItem("Keybro_Biscuit_IcedVoVo", TIER_LIGHT);
		RegisterSugarItem("Keybro_Zagorky_MintSlice", TIER_LIGHT);
		RegisterSugarItem("Keybro_Zagorky_MonteCarlo", TIER_LIGHT);
		RegisterSugarItem("Keybro_Zagorky_Kingston", TIER_LIGHT);
		RegisterSugarItem("Keybro_Zagorky_DeltaCream", TIER_LIGHT);
		RegisterSugarItem("Keybro_Biscuit_ScotchFinger", TIER_LIGHT);
		RegisterSugarItem("Keybro_Biscuit_Gingernuts", TIER_LIGHT);
		RegisterSugarItem("Keybro_Crackers_ToffeePops", TIER_LIGHT);
		RegisterSugarItem("Keybro_Crackers_Shrewsbury", TIER_LIGHT);
		RegisterSugarItem("Keybro_Crackers_SaltedThins", TIER_LIGHT);
		RegisterSugarItem("Keybro_Biscuit_CookieTime", TIER_LIGHT);
		RegisterSugarItem("Keybro_Crackers_WagonWheels", TIER_LIGHT);
		RegisterSugarItem("Keybro_Crackers_TinyTeddy", TIER_LIGHT);

		// --- Tier 1: Sweet Cereals & Sweet Tinned Fruit (5 items -- excludes Weet-Bix & Rice Bubbles) ---
		RegisterSugarItem("Keybro_Cereal_HoneyPuffs", TIER_LIGHT);
		RegisterSugarItem("Keybro_Cereal_Milo", TIER_LIGHT);
		RegisterSugarItem("Keybro_Cereal_NutriGrain", TIER_LIGHT);
		RegisterSugarItem("Keybro_Can_WattiesPeaches_Opened", TIER_LIGHT);
		RegisterSugarItem("Keybro_Can_PamsFruitSalad_Opened", TIER_LIGHT);
	}

	static int GetSugarTier(Edible_Base item)
	{
		if (!item)
			return 0;

		EnsureInitialized();

		string key = item.GetType();
		key.ToLower();
		if (s_SugarItems.Contains(key))
			return s_SugarItems.Get(key);

		return 0;
	}

	static string GetStatusMessage(int tierRank)
	{
		if (tierRank == TIER_ENERGY)
			return "Energy kick! Stamina surging.";

		if (tierRank == TIER_HIGH)
			return "Sugar rush! Feeling a burst of energy.";

		return "Sweet boost! Stamina picking up.";
	}

	static void TryApplySugarRush(Edible_Base item, float amount, PlayerBase consumer)
	{
		if (!GetGame().IsServer())
			return;

		if (!item || !consumer || !consumer.IsAlive())
			return;

		if (amount <= 0.0)
			return;

		if (item.GetFoodStage() && item.IsFoodRotten())
			return;

		int tier = GetSugarTier(item);
		if (tier <= 0)
			return;

		ModifiersManager mods = consumer.GetModifiersManager();
		if (!mods)
			return;

		KeybroSugarRushMdfr mdfr = mods.Keybro_GetSugarRushModifier();
		if (!mdfr)
			return;

		float scale = Math.Clamp(amount / REFERENCE_CONSUME_AMOUNT, MIN_CONSUME_SCALE, MAX_CONSUME_SCALE);

		if (tier == TIER_ENERGY)
		{
			mdfr.ApplySugarRush(consumer, TIER_ENERGY, EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_ENERGY, DURATION_ENERGY_S, INSTANT_BOOST_ENERGY * scale);
			return;
		}

		if (tier == TIER_HIGH)
		{
			mdfr.ApplySugarRush(consumer, TIER_HIGH, EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_HIGH, DURATION_HIGH_S, INSTANT_BOOST_HIGH * scale);
			return;
		}

		mdfr.ApplySugarRush(consumer, TIER_LIGHT, EStaminaMultiplierTypes.KEYBRO_SUGAR_RUSH_LIGHT, DURATION_LIGHT_S, INSTANT_BOOST_LIGHT * scale);
	}
};
