// KeybrosKiwiQOL -- Portable Solar Power Box / Battery Charger ("KEYBROBI 12V SOLAR")
// DayZ 1.26+ Enforce Script (server-authoritative daylight battery recharge + animated solar_lid)

class Keybro_SolarCharger extends ItemBase
{
	protected static const float CHARGE_TICK_SECONDS = 10.0;

	// Balanced clear-sun charge rates per 10s tick (scaled smoothly by overcast & rain)
	// CarBattery max=500 (~33 min), TruckBattery max=1500 (~62 min), Battery9V max=50 (~10 min)
	protected static const float RATE_CAR_BATTERY = 2.5;
	protected static const float RATE_TRUCK_BATTERY = 4.0;
	protected static const float RATE_BATTERY_9V = 0.8;

	protected ref Timer m_SolarChargeTimer;

	void Keybro_SolarCharger()
	{
		if (GetGame().IsServer())
		{
			m_SolarChargeTimer = new Timer(CALL_CATEGORY_SYSTEM);
			m_SolarChargeTimer.Run(CHARGE_TICK_SECONDS, this, "TickSolarRecharge", null, true);
		}
	}

	void ~Keybro_SolarCharger()
	{
		StopSolarTimer();
	}

	override void EEDelete(EntityAI parent)
	{
		StopSolarTimer();
		super.EEDelete(parent);
	}

	protected void StopSolarTimer()
	{
		if (m_SolarChargeTimer)
		{
			m_SolarChargeTimer.Stop();
			m_SolarChargeTimer = null;
		}
	}

	override void EEInit()
	{
		super.EEInit();
		UpdateSolarLidState();
	}

	override void OnInventoryEnter(Man player)
	{
		super.OnInventoryEnter(player);
		// Fold hinged monocrystalline solar panel lid safely closed while carried in hands/cargo
		SetAnimationPhase("solar_lid", 0.0);
	}

	override void OnInventoryExit(Man player)
	{
		super.OnInventoryExit(player);
		UpdateSolarLidState();
	}

	override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
	{
		super.OnPlacementComplete(player, position, orientation);
		UpdateSolarLidState();
	}

	protected void UpdateSolarLidState()
	{
		// Open solar panel lid to face the sky whenever placed flat on the ground and intact
		if (!GetHierarchyParent() && !IsRuined())
		{
			SetAnimationPhase("solar_lid", 1.0);
		}
		else
		{
			SetAnimationPhase("solar_lid", 0.0);
		}
	}

	override bool IsDeployable()
	{
		return true;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		// Prevent stuffing box into a backpack while heavy Car/Truck batteries are attached
		if (FindAttachmentBySlotName("CarBattery") || FindAttachmentBySlotName("TruckBattery"))
			return false;

		return true;
	}

	// Returns solar efficiency factor in [0.0, 1.0] based on daylight, sky exposure, and weather
	protected float ComputeSolarFactor()
	{
		if (!GetGame() || !GetGame().GetWorld())
			return 0.0;

		// No solar output at night
		if (GetGame().GetWorld().IsNight())
			return 0.0;

		// Must be placed on ground outdoors (not inside inventory or under a roof)
		if (GetHierarchyParent())
			return 0.0;

		if (MiscGameplayFunctions.IsUnderRoof(this))
			return 0.0;

		float overcast = 0.0;
		float rain = 0.0;
		Weather weather = GetGame().GetWeather();
		if (weather)
		{
			if (weather.GetOvercast())
				overcast = Math.Clamp(weather.GetOvercast().GetActual(), 0.0, 1.0);
			if (weather.GetRain())
				rain = Math.Clamp(weather.GetRain().GetActual(), 0.0, 1.0);
		}

		// Full rate in clear sun, gentler trickle in heavy overcast / storm
		return Math.Clamp(1.0 - (overcast * 0.55) - (rain * 0.35), 0.15, 1.0);
	}

	protected void ChargeBatteryItem(EntityAI att, float baseRate, float sunFactor)
	{
		if (!att || att.IsRuined())
			return;

		if (!att.HasEnergyManager())
			return;

		ComponentEnergyManager em = att.GetCompEM();
		if (!em)
			return;

		float maxEnergy = em.GetEnergyMax();
		float curEnergy = em.GetEnergy();
		if (maxEnergy <= 0.0 || curEnergy >= maxEnergy)
			return;

		float delta = Math.Min(baseRate * sunFactor, maxEnergy - curEnergy);
		if (delta > 0.0)
		{
			em.AddEnergy(delta);
		}
	}

	protected void TickSolarRecharge()
	{
		if (!GetGame() || !GetGame().IsServer())
			return;

		if (IsRuined())
		{
			SetAnimationPhase("solar_lid", 0.0);
			return;
		}

		float sunFactor = ComputeSolarFactor();
		if (sunFactor <= 0.0)
			return;

		// Ensure deployed box keeps its solar panel lid open toward the sky
		if (GetAnimationPhase("solar_lid") < 0.5)
		{
			SetAnimationPhase("solar_lid", 1.0);
		}

		// Recharge all 3 supported battery attachment slots (CarBattery, TruckBattery, Battery9V / BatteryD)
		EntityAI carBat = FindAttachmentBySlotName("CarBattery");
		if (carBat)
			ChargeBatteryItem(carBat, RATE_CAR_BATTERY, sunFactor);

		EntityAI truckBat = FindAttachmentBySlotName("TruckBattery");
		if (truckBat)
			ChargeBatteryItem(truckBat, RATE_TRUCK_BATTERY, sunFactor);

		EntityAI bat9v = FindAttachmentBySlotName("BatteryD");
		if (bat9v)
			ChargeBatteryItem(bat9v, RATE_BATTERY_9V, sunFactor);
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
};
