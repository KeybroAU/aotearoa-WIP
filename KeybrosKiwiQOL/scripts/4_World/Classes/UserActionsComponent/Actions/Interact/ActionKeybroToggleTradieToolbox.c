// KeybrosKiwiQOL -- Open / Close Lid Interact Actions for Cantilever Tradie Toolbox

class ActionKeybroOpenTradieToolbox : ActionInteractBase
{
	void ActionKeybroOpenTradieToolbox()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Open Tradie Toolbox";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		Keybro_TradieToolbox_Base toolbox = Keybro_TradieToolbox_Base.Cast(target.GetObject());
		if (!toolbox)
			return false;
		if (toolbox.IsRuined())
			return false;
		return !toolbox.IsOpen();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;
		Keybro_TradieToolbox_Base toolbox = Keybro_TradieToolbox_Base.Cast(action_data.m_Target.GetObject());
		if (toolbox && !toolbox.IsRuined())
		{
			toolbox.Open();
		}
	}
};

class ActionKeybroCloseTradieToolbox : ActionInteractBase
{
	void ActionKeybroCloseTradieToolbox()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Close Tradie Toolbox";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		Keybro_TradieToolbox_Base toolbox = Keybro_TradieToolbox_Base.Cast(target.GetObject());
		if (!toolbox)
			return false;
		return toolbox.IsOpen();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;
		Keybro_TradieToolbox_Base toolbox = Keybro_TradieToolbox_Base.Cast(action_data.m_Target.GetObject());
		if (toolbox)
		{
			toolbox.Close();
		}
	}
};
