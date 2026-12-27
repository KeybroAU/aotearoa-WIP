// KeybrosKiwiQOL - Portable Gas BBQ / Camp Grill (DayZ 1.26+)
// Hooded 2-burner portable Kiwi/Aussie camp BBQ:
//   - Runs off attached LargeGasCanister or SmallGasCanister via ComponentEnergyManager.
//   - Cooks up to 4 attached meats / snags / pies simultaneously (DirectCookingA..D)
//     with no giant campfire smoke column.
//   - Hinged clamshell lid ("LidOpen" animation source) boosts heat efficiency when closed.

class Keybro_GasBBQLight extends PointLightBase
{
	void Keybro_GasBBQLight()
	{
		SetVisibleDuringDaylight(false);
		SetRadiusTo(2.8);
		SetBrightnessTo(0.85);
		SetCastShadow(false);
		SetFadeOutTime(0.25);
		SetAmbientColor(0.35, 0.55, 1.0);
		SetDiffuseColor(1.0, 0.58, 0.24);
		SetFlareVisible(false);
	}
}

class ActionKeybroToggleBBQLid extends ActionInteractBase
{
	void ActionKeybroToggleBBQLid()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_Text = "#open";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override string GetText()
	{
		return m_Text;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;

		Keybro_GasBBQ_ColorBase bbq;
		if (!Class.CastTo(bbq, target.GetObject()))
			return false;

		if (bbq.GetHierarchyParent())
			return false;

		if (bbq.IsLidOpen())
			m_Text = "Close BBQ Lid";
		else
			m_Text = "Open BBQ Lid";

		return true;
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;

		Keybro_GasBBQ_ColorBase bbq;
		if (Class.CastTo(bbq, action_data.m_Target.GetObject()))
		{
			bbq.ToggleLid();
		}
	}
}

class Keybro_GasBBQ_ColorBase extends ItemBase
{
	static const float GRILL_TARGET_TEMP_OPEN = 165.0;
	static const float GRILL_TARGET_TEMP_CLOSED = 195.0;
	static const float HEAT_STEP_PER_TICK = 18.0;
	static const float WORK_UPDATE_INTERVAL = 3.0;
	static const float RAW_TO_BAKED_SECONDS = 36.0;
	static const float BAKED_TO_BURNED_SECONDS = 135.0;

	protected bool m_IsLidOpen;
	protected bool m_IsFlameSynced;
	protected Keybro_GasBBQLight m_FlameLight;

	void Keybro_GasBBQ_ColorBase()
	{
		m_IsLidOpen = false;
		m_IsFlameSynced = false;
		RegisterNetSyncVariableBool("m_IsLidOpen");
		RegisterNetSyncVariableBool("m_IsFlameSynced");
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		DestroyFlameLight();
	}

	bool IsLidOpen()
	{
		return m_IsLidOpen;
	}

	void ToggleLid()
	{
		if (!GetGame().IsServer())
			return;

		m_IsLidOpen = !m_IsLidOpen;
		ApplyLidAnimation();
		SetSynchDirty();
	}

	protected void ApplyLidAnimation()
	{
		if (m_IsLidOpen)
			SetAnimationPhase("LidOpen", 1.0);
		else
			SetAnimationPhase("LidOpen", 0.0);
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		return !IsBurningGas();
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		if (!super.CanPutIntoHands(parent))
			return false;

		return !IsBurningGas();
	}

	bool IsBurningGas()
	{
		ComponentEnergyManager em = GetCompEM();
		if (em && em.IsWorking())
			return true;

		return false;
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;

		if (!attachment)
			return false;

		if (attachment.IsKindOf("LargeGasCanister") || attachment.IsKindOf("SmallGasCanister"))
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
			m_IsFlameSynced = true;
			SetSynchDirty();
		}

		UpdateFlameLight(true);
	}

	override void OnWorkStop()
	{
		super.OnWorkStop();

		if (GetGame().IsServer())
		{
			m_IsFlameSynced = false;
			SetSynchDirty();
		}

		UpdateFlameLight(false);
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		ApplyLidAnimation();
		UpdateFlameLight(m_IsFlameSynced);
	}

	protected void UpdateFlameLight(bool turnOn)
	{
		if (GetGame().IsDedicatedServer())
			return;

		if (turnOn)
		{
			if (!m_FlameLight)
			{
				vector localPos = GetMemoryPointPos("flame_point");
				if (localPos == vector.Zero)
					localPos = "0 0.185 0";

				m_FlameLight = Keybro_GasBBQLight.Cast(ScriptedLightBase.CreateLight(Keybro_GasBBQLight, "0 0 0"));
				if (m_FlameLight)
					m_FlameLight.AttachOnObject(this, localPos);
			}
		}
		else
		{
			DestroyFlameLight();
		}
	}

	protected void DestroyFlameLight()
	{
		if (m_FlameLight)
		{
			m_FlameLight.FadeOut();
			m_FlameLight = null;
		}
	}

	override void OnWork(float consumed_energy)
	{
		super.OnWork(consumed_energy);

		if (!GetGame().IsServer())
			return;

		if (!GetInventory())
			return;

		// Closed hood traps convection heat like a real portable camp grill (+25% faster)
		float lidSpeedMult = 1.0;
		float targetTemp = GRILL_TARGET_TEMP_OPEN;
		if (!m_IsLidOpen)
		{
			lidSpeedMult = 1.25;
			targetTemp = GRILL_TARGET_TEMP_CLOSED;
		}

		int attCount = GetInventory().AttachmentCount();
		for (int i = 0; i < attCount; i++)
		{
			EntityAI att = GetInventory().GetAttachmentFromIndex(i);
			if (!att)
				continue;

			Edible_Base edible;
			if (!Class.CastTo(edible, att))
				continue;

			CookAttachedFood(edible, targetTemp, lidSpeedMult);
		}
	}

	protected void CookAttachedFood(Edible_Base edible, float targetTemp, float speedMult)
	{
		if (!edible)
			return;

		FoodStage stage = edible.GetFoodStage();
		if (!stage)
			return;

		if (edible.IsFoodRotten() || edible.IsFoodBurned())
			return;

		// Dry off wet meat/pastries quickly on hot cast-iron grates
		if (edible.GetWet() > 0.0)
		{
			float nextWet = Math.Max(0.0, edible.GetWet() - 0.25);
			edible.SetWet(nextWet);
		}

		float curTemp = edible.GetTemperature();
		if (curTemp < targetTemp)
		{
			float nextTemp = Math.Min(curTemp + (HEAT_STEP_PER_TICK * speedMult), targetTemp);
			edible.SetTemperatureDirect(nextTemp);
		}

		float dt = WORK_UPDATE_INTERVAL * speedMult;
		float nextTime = stage.GetCookingTime() + dt;

		if (edible.IsFoodRaw())
		{
			if (nextTime >= RAW_TO_BAKED_SECONDS)
			{
				edible.ChangeFoodStage(FoodStageType.BAKED);
				stage.SetCookingTime(0.0);
			}
			else
			{
				stage.SetCookingTime(nextTime);
			}
		}
		else if (edible.IsFoodBaked() || edible.IsFoodBoiled() || edible.IsFoodDried())
		{
			if (nextTime >= BAKED_TO_BURNED_SECONDS)
			{
				edible.ChangeFoodStage(FoodStageType.BURNED);
				stage.SetCookingTime(0.0);
			}
			else
			{
				stage.SetCookingTime(nextTime);
			}
		}
	}

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionKeybroToggleBBQLid);
		AddAction(ActionTurnOnWhileOnGround);
		AddAction(ActionTurnOffWhileOnGround);
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
}

class Keybro_GasBBQ_Black extends Keybro_GasBBQ_ColorBase
{
}

class Keybro_GasBBQ_Red extends Keybro_GasBBQ_ColorBase
{
}
