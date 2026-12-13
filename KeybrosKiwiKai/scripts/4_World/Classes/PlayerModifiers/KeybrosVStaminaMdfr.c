// Stamina boost for Keybros V energy cans. Mirrors vanilla EpinephrineMdfr
// (fill stamina + zero depletion via EStaminaMultiplierTypes.EPINEPHRINE) but
// lasts LIFETIME seconds and does not touch shock / healings count.
class KeybrosVStaminaMdfr: ModifierBase
{
	// Tune duration here (seconds). 300 = 5 minutes.
	const int LIFETIME = 300;

	override void Init()
	{
		m_TrackActivatedTime = true;
		m_IsPersistent = true;
		m_ID = eModifiers.MDF_KEYBROS_V_STAMINA;
		m_TickIntervalInactive = DEFAULT_TICK_TIME_INACTIVE;
		m_TickIntervalActive = 1;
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
		return (LIFETIME - GetAttachedTime()).ToString();
	}

	override void OnActivate(PlayerBase player)
	{
		if (!player)
			return;

		StaminaHandler handler = player.GetStaminaHandler();
		if (!handler)
			return;

		// Same fill target as vanilla EpinephrineMdfr.
		handler.SetStamina(100);
		// Reuses registered epi depletion multiplier (0) — no stamina drain while active.
		handler.ActivateDepletionModifier(EStaminaMultiplierTypes.EPINEPHRINE);
	}

	override void OnDeactivate(PlayerBase player)
	{
		if (!player)
			return;

		StaminaHandler handler = player.GetStaminaHandler();
		if (!handler)
			return;

		handler.DeactivateDepletionModifier(EStaminaMultiplierTypes.EPINEPHRINE);
	}

	override bool DeactivateCondition(PlayerBase player)
	{
		return GetAttachedTime() >= LIFETIME;
	}
};
