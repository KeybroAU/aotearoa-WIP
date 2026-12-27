// KeybrosKiwiQOL - Servo Pie Warmer (DayZ 1.26+)
// Powered countertop stainless-steel pie warmer:
//   - Connects to PowerGenerator / CableReel (mains) OR runs off an attached CarBattery.
//   - Gently bakes RAW attached Edible_Base / Keybro_WrappedFood_Base items to BAKED
//     and holds them warm at ~65 C without ever progressing to BURNED.
//   - Synced warm amber interior PointLightBase at Memory LOD point "light_interior".

class Keybro_PieWarmerLight extends PointLightBase
{
	void Keybro_PieWarmerLight()
	{
		SetVisibleDuringDaylight(true);
		SetRadiusTo(4.0);
		SetBrightnessTo(1.25);
		SetCastShadow(false);
		SetFadeOutTime(0.35);
		SetAmbientColor(1.0, 0.52, 0.14);
		SetDiffuseColor(1.0, 0.56, 0.16);
		SetFlareVisible(false);
	}
}

class Keybro_ServoPieWarmer extends ItemBase
{
	static const float TARGET_HOLD_TEMP = 65.0;
	static const float HEAT_STEP_PER_TICK = 6.5;
	static const float RAW_TO_BAKED_SECONDS = 45.0;
	static const float WORK_UPDATE_INTERVAL = 5.0;

	protected bool m_IsWarmingSynced;
	protected Keybro_PieWarmerLight m_InteriorLight;

	void Keybro_ServoPieWarmer()
	{
		m_IsWarmingSynced = false;
		RegisterNetSyncVariableBool("m_IsWarmingSynced");
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		DestroyInteriorLight();
	}

	override bool IsElectricAppliance()
	{
		return true;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		return CanRelocateWarmer();
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		if (!super.CanPutIntoHands(parent))
			return false;

		return CanRelocateWarmer();
	}

	protected bool CanRelocateWarmer()
	{
		ComponentEnergyManager em = GetCompEM();
		if (em)
		{
			if (em.IsWorking())
				return false;

			if (em.IsPlugged())
				return false;
		}

		return true;
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;

		if (!attachment)
			return false;

		// Allow CarBattery in its dedicated battery slot and Edible_Base foods on pie racks
		if (attachment.IsKindOf("CarBattery"))
			return true;

		Edible_Base edible;
		if (Class.CastTo(edible, attachment))
		{
			return edible.CanBeCooked();
		}

		return false;
	}

	override void OnWorkStart()
	{
		super.OnWorkStart();

		if (GetGame().IsServer())
		{
			m_IsWarmingSynced = true;
			SetSynchDirty();
		}

		UpdateInteriorLight(true);
	}

	override void OnWorkStop()
	{
		super.OnWorkStop();

		if (GetGame().IsServer())
		{
			m_IsWarmingSynced = false;
			SetSynchDirty();
		}

		UpdateInteriorLight(false);
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		UpdateInteriorLight(m_IsWarmingSynced);
	}

	protected void UpdateInteriorLight(bool turnOn)
	{
		if (GetGame().IsDedicatedServer())
			return;

		if (turnOn)
		{
			if (!m_InteriorLight)
			{
				vector localPos = GetMemoryPointPos("light_interior");
				if (localPos == vector.Zero)
					localPos = "0 0.365 -0.02";

				m_InteriorLight = Keybro_PieWarmerLight.Cast(ScriptedLightBase.CreateLight(Keybro_PieWarmerLight, "0 0 0"));
				if (m_InteriorLight)
					m_InteriorLight.AttachOnObject(this, localPos);
			}
		}
		else
		{
			DestroyInteriorLight();
		}
	}

	protected void DestroyInteriorLight()
	{
		if (m_InteriorLight)
		{
			m_InteriorLight.FadeOut();
			m_InteriorLight = null;
		}
	}

	override void OnWork(float consumed_energy)
	{
		super.OnWork(consumed_energy);

		if (!GetGame().IsServer())
			return;

		if (!GetInventory())
			return;

		int attCount = GetInventory().AttachmentCount();
		for (int i = 0; i < attCount; i++)
		{
			EntityAI att = GetInventory().GetAttachmentFromIndex(i);
			if (!att)
				continue;

			Edible_Base edible;
			if (!Class.CastTo(edible, att))
				continue;

			WarmAttachedFood(edible);
		}
	}

	protected void WarmAttachedFood(Edible_Base edible)
	{
		if (!edible)
			return;

		FoodStage stage = edible.GetFoodStage();
		if (!stage)
			return;

		if (edible.IsFoodRotten())
			return;

		// Dry out damp pastry inside the warm cabinet
		if (edible.GetWet() > 0.0)
		{
			float nextWet = Math.Max(0.0, edible.GetWet() - 0.12);
			edible.SetWet(nextWet);
		}

		// Gently raise temperature up to ~65 C and hold steady (never overheats)
		float curTemp = edible.GetTemperature();
		if (curTemp < TARGET_HOLD_TEMP)
		{
			float nextTemp = Math.Min(curTemp + HEAT_STEP_PER_TICK, TARGET_HOLD_TEMP);
			edible.SetTemperatureDirect(nextTemp);
		}
		else if (curTemp > TARGET_HOLD_TEMP + 2.0)
		{
			edible.SetTemperatureDirect(TARGET_HOLD_TEMP);
		}

		// Gently bake RAW pies / sausage rolls / meats to BAKED, then hold without ever burning
		if (edible.IsFoodRaw())
		{
			float nextTime = stage.GetCookingTime() + WORK_UPDATE_INTERVAL;
			if (nextTime >= RAW_TO_BAKED_SECONDS)
			{
				edible.ChangeFoodStage(FoodStageType.BAKED);
				stage.SetCookingTime(0.0);
				edible.SetTemperatureDirect(TARGET_HOLD_TEMP);
			}
			else
			{
				stage.SetCookingTime(nextTime);
			}
		}
		else if (edible.IsFoodBaked() || edible.IsFoodBoiled() || edible.IsFoodDried())
		{
			// Explicitly pin cooking progress at 0 so held items NEVER advance to BURNED
			if (stage.GetCookingTime() > 0.0)
				stage.SetCookingTime(0.0);
		}
	}

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionPlugIn);
		AddAction(ActionUnplugThisByCord);
		AddAction(ActionTurnOnWhileOnGround);
		AddAction(ActionTurnOffWhileOnGround);
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
}
