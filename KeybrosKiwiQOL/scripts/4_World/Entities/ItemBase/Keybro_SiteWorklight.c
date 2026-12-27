// KeybrosKiwiQOL -- Keybrobi 18V Cordless LED Site Worklight
// DayZ 1.26+ Enforce Script:
//   - Runs off attached Battery9V (BatteryD slot), CarBattery (CarBattery slot),
//     or external power plugged into PowerGenerator / CableReel via EnergyManager.
//   - Switches crisp cool-white wide-angle SpotLightBase floodlight on/off at "light_pos" -> "light_dir".
//   - Swaps frosted LED lens material between site_worklight_glass_on.rvmat and site_worklight_glass_off.rvmat.

class Keybro_SiteWorklight_Base extends ItemBase
{
	static const string GLASS_SELECTION = "glass";
	static const string GLASS_MAT_ON = "KeybrosKiwiQOL\\data\\site_worklight_glass_on.rvmat";
	static const string GLASS_MAT_OFF = "KeybrosKiwiQOL\\data\\site_worklight_glass_off.rvmat";

	protected bool m_IsWorklightOn;
	protected Keybro_SiteWorklightLight m_WorklightBeam;

	void Keybro_SiteWorklight_Base()
	{
		m_IsWorklightOn = false;
		RegisterNetSyncVariableBool("m_IsWorklightOn");
	}

	override void EEDelete(EntityAI parent)
	{
		DestroyWorklightBeam();
		super.EEDelete(parent);
	}

	override bool IsElectricAppliance()
	{
		return true;
	}

	override bool IsDeployable()
	{
		return true;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		// Prevent stuffing into cargo while plugged into generator/cable reel or carrying a heavy CarBattery
		ComponentEnergyManager em = GetCompEM();
		if (em && em.IsPlugged())
			return false;

		if (FindAttachmentBySlotName("CarBattery"))
			return false;

		return true;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		if (!super.CanPutIntoHands(parent))
			return false;

		ComponentEnergyManager em = GetCompEM();
		if (em && em.IsPlugged())
			return false;

		return true;
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;

		if (!attachment)
			return false;

		return (attachment.IsKindOf("Battery9V") || attachment.IsKindOf("CarBattery"));
	}

	override void OnWorkStart()
	{
		super.OnWorkStart();

#ifdef SERVER
		m_IsWorklightOn = true;
		SetSynchDirty();
#endif

		UpdateWorklightVisuals(true);
	}

	override void OnWorkStop()
	{
		super.OnWorkStop();

#ifdef SERVER
		m_IsWorklightOn = false;
		SetSynchDirty();
#endif

		UpdateWorklightVisuals(false);
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		UpdateWorklightVisuals(m_IsWorklightOn);
	}

	override void OnInventoryEnter(Man player)
	{
		super.OnInventoryEnter(player);

		// Keep lens visuals accurate when moving between ground, hands, and cargo
		ComponentEnergyManager em = GetCompEM();
		bool active = (em && em.IsWorking());
		UpdateWorklightVisuals(active);
	}

	protected void SetLensEmissiveMaterial(bool turnOn)
	{
		TStringArray selections = GetHiddenSelections();
		if (!selections)
			return;

		int glassIdx = selections.Find(GLASS_SELECTION);
		if (glassIdx < 0)
			return;

		if (turnOn)
			SetObjectMaterial(glassIdx, GLASS_MAT_ON);
		else
			SetObjectMaterial(glassIdx, GLASS_MAT_OFF);
	}

	protected void UpdateWorklightVisuals(bool turnOn)
	{
		SetLensEmissiveMaterial(turnOn);

		if (GetGame().IsDedicatedServer())
			return;

		if (turnOn)
		{
			if (!m_WorklightBeam)
			{
				m_WorklightBeam = Keybro_SiteWorklightLight.Cast(ScriptedLightBase.CreateLight(Keybro_SiteWorklightLight, "0 0 0"));
				if (m_WorklightBeam)
				{
					if (MemoryPointExists("light_pos") && MemoryPointExists("light_dir"))
					{
						m_WorklightBeam.AttachOnMemoryPoint(this, "light_pos", "light_dir");
					}
					else
					{
						vector fallbackPos = "0 0.21 -0.08";
						m_WorklightBeam.AttachOnObject(this, fallbackPos, "0 8 0");
					}
				}
			}
		}
		else
		{
			DestroyWorklightBeam();
		}
	}

	protected void DestroyWorklightBeam()
	{
		if (m_WorklightBeam)
		{
			m_WorklightBeam.FadeOut();
			m_WorklightBeam = null;
		}
	}

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionPlugIn);
		AddAction(ActionUnplugThisByCord);
		AddAction(ActionTurnOnWhileInHands);
		AddAction(ActionTurnOffWhileInHands);
		AddAction(ActionTurnOnWhileOnGround);
		AddAction(ActionTurnOffWhileOnGround);
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
};

class Keybro_SiteWorklight_Keybrobi extends Keybro_SiteWorklight_Base
{
};
