// KeybrosKiwiQOL -- Corrugated Iron Rainwater Tank & Deployable Kit
// DayZ 1.26+ Enforce Script (server-authoritative rain collection, liquid container, kit deployment)

class Keybro_RainwaterTank extends Container_Base
{
	protected static const float RAIN_TICK_SECONDS = 15.0;
	protected static const float RAIN_MAX_ML_PER_TICK = 125.0; // ~500 ml/min in heavy downpour (~100 min to fill 50L)
	protected static const float RAIN_MIN_THRESHOLD = 0.05;

	protected ref Timer m_RainFillTimer;

	void Keybro_RainwaterTank()
	{
		if (GetGame().IsServer())
		{
			m_RainFillTimer = new Timer(CALL_CATEGORY_SYSTEM);
			m_RainFillTimer.Run(RAIN_TICK_SECONDS, this, "TickRainCollection", null, true);
		}
	}

	void ~Keybro_RainwaterTank()
	{
		StopRainCollectionTimer();
	}

	override void EEDelete(EntityAI parent)
	{
		StopRainCollectionTimer();
		super.EEDelete(parent);
	}

	protected void StopRainCollectionTimer()
	{
		if (m_RainFillTimer)
		{
			m_RainFillTimer.Stop();
			m_RainFillTimer = null;
		}
	}

	override void EEInit()
	{
		super.EEInit();

		// Ensure liquid type is initialized to clean water on server
		if (GetGame().IsServer() && GetQuantity() > 0 && GetLiquidType() == 0)
		{
			SetLiquidType(LIQUID_WATER, true);
		}
	}

	override bool IsOpen()
	{
		return true;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		return false;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		return false;
	}

	override bool IsTakeable()
	{
		return false;
	}

	override bool IsActionTargetVisible()
	{
		return true;
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		// Dedicated liquid rainwater tank (no loose item cargo)
		return false;
	}

	override bool CanReleaseCargo(EntityAI cargo)
	{
		return false;
	}

	override bool IsLiquidContainer()
	{
		return true;
	}

	override float GetLiquidThroughputCoef()
	{
		return LIQUID_THROUGHPUT_WELL;
	}

	// Server-only periodic rain collector: fills clean potable rainwater outdoors when raining
	protected void TickRainCollection()
	{
		if (!GetGame() || !GetGame().IsServer())
			return;

		if (IsRuined())
			return;

		float maxQty = GetQuantityMax();
		if (maxQty <= 0.0 || GetQuantity() >= maxQty)
			return;

		Weather weather = GetGame().GetWeather();
		if (!weather || !weather.GetRain())
			return;

		float rainActual = weather.GetRain().GetActual();
		if (rainActual < RAIN_MIN_THRESHOLD)
			return;

		// Only collect rain when exposed to open sky (not placed under a shed or roof)
		if (MiscGameplayFunctions.IsUnderRoof(this))
			return;

		// Only top up clean rainwater (do not overwrite if tank was somehow contaminated with non-water liquid)
		int curLiquid = GetLiquidType();
		if (GetQuantity() > 0.0 && curLiquid != 0 && curLiquid != LIQUID_WATER)
			return;

		float addMl = Math.Clamp(rainActual, 0.0, 1.0) * RAIN_MAX_ML_PER_TICK;
		if (addMl <= 0.0)
			return;

		if (GetQuantity() <= 0.0 || curLiquid == 0)
		{
			SetLiquidType(LIQUID_WATER, true);
		}

		AddQuantity(addMl);
	}

	override void SetActions()
	{
		super.SetActions();
	}
};

class Keybro_RainwaterTank_Galv extends Keybro_RainwaterTank
{
};

class Keybro_RainwaterTank_HeritageGreen extends Keybro_RainwaterTank
{
};

// =============================================================================
// DEPLOYABLE RAINWATER TANK KIT (folded corrugated iron + timber stand bundle)
// =============================================================================

class Keybro_RainwaterTank_Kit extends KitBase
{
	string GetDeployedTankClassname()
	{
		return "Keybro_RainwaterTank_Galv";
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		return false;
	}

	// These kit models have no Inventory/Placing proxy parts and take no rope,
	// so skip the vanilla KitBase setup for them.
	override void UpdateVisuals() {}

	override void UpdatePhysics() {}

	override void AssembleKit() {}

	override bool DisassembleOnLastDetach()
	{
		return false;
	}

	override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
	{
		super.OnPlacementComplete(player, position, orientation);

		if (!GetGame().IsServer())
			return;

		string tankType = GetDeployedTankClassname();
		if (tankType == "")
			return;

		Object obj = GetGame().CreateObjectEx(tankType, position, ECE_PLACE_ON_SURFACE);
		Keybro_RainwaterTank tank = Keybro_RainwaterTank.Cast(obj);
		if (tank)
		{
			tank.SetPosition(position);
			tank.SetOrientation(orientation);
			tank.SetQuantity(0);
			tank.SetLiquidType(LIQUID_WATER, true);

			// Preserve proportional health from kit to deployed tank
			float healthFrac = GetHealth01("", "");
			tank.SetHealth01("", "", Math.Clamp(healthFrac, 0.25, 1.0));
		}

		DeleteSafe();
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionDeployObject);
	}
};

class Keybro_RainwaterTank_Kit_Galv extends Keybro_RainwaterTank_Kit
{
	override string GetDeployedTankClassname()
	{
		return "Keybro_RainwaterTank_Galv";
	}
};

class Keybro_RainwaterTank_Kit_HeritageGreen extends Keybro_RainwaterTank_Kit
{
	override string GetDeployedTankClassname()
	{
		return "Keybro_RainwaterTank_HeritageGreen";
	}
};
