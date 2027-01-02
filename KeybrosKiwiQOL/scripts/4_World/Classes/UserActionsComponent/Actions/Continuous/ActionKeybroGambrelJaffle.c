class ActionKeybroHangCarcassCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(3.0);
	}
};

class ActionKeybroHangCarcass extends ActionContinuousBase
{
	void ActionKeybroHangCarcass()
	{
		m_CallbackClass = ActionKeybroHangCarcassCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Hang carcass";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override typename GetInputType()
	{
		return ContinuousInteractActionInput;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target)
			return false;
		Keybro_GambrelRail rail = Keybro_GambrelRail.Cast(target.GetObject());
		if (!rail || rail.IsRuined() || !rail.IsPlaced() || rail.HasHungCarcass())
			return false;
		return rail.FindCarcassToHang(player) != null;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_Target)
			return;
		Keybro_GambrelRail rail = Keybro_GambrelRail.Cast(action_data.m_Target.GetObject());
		if (!rail)
			return;
		EntityAI carcass = rail.FindCarcassToHang(action_data.m_Player);
		if (carcass)
			rail.HangCarcass(carcass);
	}
};

class ActionKeybroTakeDownCarcassCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(2.0);
	}
};

class ActionKeybroTakeDownCarcass extends ActionContinuousBase
{
	void ActionKeybroTakeDownCarcass()
	{
		m_CallbackClass = ActionKeybroTakeDownCarcassCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Take carcass down";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override typename GetInputType()
	{
		return ContinuousInteractActionInput;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		Keybro_GambrelRail rail = Keybro_GambrelRail.Cast(target.GetObject());
		if (!rail)
			return false;
		return rail.HasHungCarcass();
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;
		Keybro_GambrelRail rail = Keybro_GambrelRail.Cast(action_data.m_Target.GetObject());
		if (rail)
			rail.ReleaseCarcass();
	}
};

class ActionKeybroCookJaffleCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(8.0);
	}
};

class ActionKeybroCookJaffle extends ActionContinuousBase
{
	void ActionKeybroCookJaffle()
	{
		m_CallbackClass = ActionKeybroCookJaffleCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Cook jaffle";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		return Keybro_JaffleUtil.CanCook(player, item, target.GetObject());
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_MainItem || !action_data.m_Target)
			return;
		if (!Keybro_JaffleUtil.CanCook(action_data.m_Player, action_data.m_MainItem, action_data.m_Target.GetObject()))
			return;
		Keybro_JaffleUtil.CookJaffle(action_data.m_Player);
	}
};
