// KeybrosKiwiQOL -- Open / Close Lid Interact Actions for Portable Chilly Bin

class ActionKeybroOpenChillyBin : ActionInteractBase
{
	void ActionKeybroOpenChillyBin()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Open Chilly Bin";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		Keybro_ChillyBin_Base chillyBin = Keybro_ChillyBin_Base.Cast(target.GetObject());
		if (!chillyBin)
			return false;
		if (chillyBin.IsRuined())
			return false;
		return !chillyBin.IsOpen();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;
		Keybro_ChillyBin_Base chillyBin = Keybro_ChillyBin_Base.Cast(action_data.m_Target.GetObject());
		if (chillyBin && !chillyBin.IsRuined())
		{
			chillyBin.Open();
		}
	}
};

class ActionKeybroCloseChillyBin : ActionInteractBase
{
	void ActionKeybroCloseChillyBin()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Close Chilly Bin";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		Keybro_ChillyBin_Base chillyBin = Keybro_ChillyBin_Base.Cast(target.GetObject());
		if (!chillyBin)
			return false;
		return chillyBin.IsOpen();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;
		Keybro_ChillyBin_Base chillyBin = Keybro_ChillyBin_Base.Cast(action_data.m_Target.GetObject());
		if (chillyBin)
		{
			chillyBin.Close();
		}
	}
};
