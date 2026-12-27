// KeybrosKiwiQOL -- Ground / Tabletop Interact Actions for Jobsite Radio
// Allows players to power on/off and tune a Jobsite Radio resting on a trestle table or ground.

class ActionKeybroTurnOnJobsiteRadio : ActionInteractBase
{
	void ActionKeybroTurnOnJobsiteRadio()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Turn On Jobsite Radio";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		Keybro_JobsiteRadio_ColorBase radio = Keybro_JobsiteRadio_ColorBase.Cast(target.GetObject());
		if (!radio || radio.IsRuined())
			return false;
		if (!radio.HasEnergyManager())
			return false;
		return radio.GetCompEM().CanSwitchOn() && radio.GetCompEM().CanWork();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;
		Keybro_JobsiteRadio_ColorBase radio = Keybro_JobsiteRadio_ColorBase.Cast(action_data.m_Target.GetObject());
		if (radio && radio.HasEnergyManager() && radio.GetCompEM().CanWork())
		{
			radio.GetCompEM().SwitchOn();
		}
	}
};

class ActionKeybroTurnOffJobsiteRadio : ActionInteractBase
{
	void ActionKeybroTurnOffJobsiteRadio()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Turn Off Jobsite Radio";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		Keybro_JobsiteRadio_ColorBase radio = Keybro_JobsiteRadio_ColorBase.Cast(target.GetObject());
		if (!radio)
			return false;
		if (!radio.HasEnergyManager())
			return false;
		return radio.GetCompEM().CanSwitchOff();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;
		Keybro_JobsiteRadio_ColorBase radio = Keybro_JobsiteRadio_ColorBase.Cast(action_data.m_Target.GetObject());
		if (radio && radio.HasEnergyManager())
		{
			radio.GetCompEM().SwitchOff();
		}
	}
};

class ActionKeybroTuneJobsiteRadio : ActionInteractBase
{
	void ActionKeybroTuneJobsiteRadio()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Tune Frequency";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		Keybro_JobsiteRadio_ColorBase radio = Keybro_JobsiteRadio_ColorBase.Cast(target.GetObject());
		if (!radio || radio.IsRuined())
			return false;
		if (!radio.HasEnergyManager())
			return false;
		return radio.GetCompEM().IsWorking();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;
		Keybro_JobsiteRadio_ColorBase radio = Keybro_JobsiteRadio_ColorBase.Cast(action_data.m_Target.GetObject());
		if (radio && radio.HasEnergyManager() && radio.GetCompEM().IsWorking())
		{
			radio.SetNextFrequency(action_data.m_Player);
		}
	}
};
