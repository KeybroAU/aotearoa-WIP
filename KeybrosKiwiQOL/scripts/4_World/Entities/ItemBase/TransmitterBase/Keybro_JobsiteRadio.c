// KeybrosKiwiQOL -- KEYBROBI 18V+ & Southern Iron 18V Jobsite Radio
// DayZ 1.26+ Enforce Script:
//   - Inherits cleanly from vanilla BaseRadio (TransmitterBase -> ItemTransmitter), preserving
//     full DayZ radio broadcast/receive, static noise, and tuned frequency persistence.
//   - Runs off canonical BatteryD (Battery9V), CarBattery, or PowerGenerator / CableReel.
//   - Swaps the "screen" selection between backlit ON and unlit OFF .rvmat materials.
//   - Adds ground/tabletop interact actions so survivors can toggle and tune the radio
//     right on top of a Camp Trestle Table without picking it up.

class Keybro_JobsiteRadio_ColorBase extends BaseRadio
{
	static const int    SCREEN_SELECTION_IDX = 1;
	static const string SCREEN_RVMAT_ON      = "KeybrosKiwiQOL\\data\\jobsite_radio_screen_on.rvmat";
	static const string SCREEN_RVMAT_OFF     = "KeybrosKiwiQOL\\data\\jobsite_radio_screen_off.rvmat";

	protected bool m_KeybroScreenLit;

	void Keybro_JobsiteRadio_ColorBase()
	{
		m_KeybroScreenLit = false;
		RegisterNetSyncVariableBool("m_KeybroScreenLit");
	}

	override void EEInit()
	{
		super.EEInit();
		Keybro_UpdateScreenVisual();
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		Keybro_UpdateScreenVisual();
	}

	override void OnWorkStart()
	{
		super.OnWorkStart();
		m_KeybroScreenLit = true;
		SetSynchDirty();
		Keybro_UpdateScreenVisual();
	}

	override void OnWorkStop()
	{
		super.OnWorkStop();
		m_KeybroScreenLit = false;
		SetSynchDirty();
		Keybro_UpdateScreenVisual();
	}

	protected void Keybro_UpdateScreenVisual()
	{
		if (m_KeybroScreenLit)
		{
			SetObjectMaterial(SCREEN_SELECTION_IDX, SCREEN_RVMAT_ON);
		}
		else
		{
			SetObjectMaterial(SCREEN_SELECTION_IDX, SCREEN_RVMAT_OFF);
		}
	}

	override void OnDebugSpawn()
	{
		GetInventory().CreateInInventory("Battery9V");
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroTurnOnJobsiteRadio);
		AddAction(ActionKeybroTurnOffJobsiteRadio);
		AddAction(ActionKeybroTuneJobsiteRadio);
	}
};

class Keybro_JobsiteRadio_Keybrobi extends Keybro_JobsiteRadio_ColorBase {};
class Keybro_JobsiteRadio_TradieRed extends Keybro_JobsiteRadio_ColorBase {};
