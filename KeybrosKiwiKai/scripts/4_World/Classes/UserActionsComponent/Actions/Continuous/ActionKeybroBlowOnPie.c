// KeybrosKiwiKai -- Blow on Hot Unwrapped Pie / Sausage Roll Action
// Cools a piping-hot (>= 60 C) unwrapped meat pie or sausage roll faster (-18 C per blow).
// Verified against DayZ 1.30 ActionContinuousBase / DayZPlayerConstants.CMD_ACTIONMOD_EAT.

class ActionKeybroBlowOnPieCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(1.5);
	}
};

class ActionKeybroBlowOnPie : ActionContinuousBase
{
	void ActionKeybroBlowOnPie()
	{
		m_CallbackClass = ActionKeybroBlowOnPieCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_EAT;
		m_CommandUIDProne = DayZPlayerConstants.CMD_ACTIONFB_EAT;
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_LOW;
		m_Text = "Blow on Pie";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTNone;
	}

	override bool HasProneException()
	{
		return true;
	}

	override bool HasTarget()
	{
		return false;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		Keybro_UnwrappedPastry_Base pastry = Keybro_UnwrappedPastry_Base.Cast(item);
		if (!pastry || !pastry.IsHotPastryWarningEnabled())
			return false;

		if (!pastry.CanHaveTemperature())
			return false;

		if (pastry.GetTemperature() < KeybroHotPastryHelper.HOT_THRESHOLD_C)
			return false;

		if (pastry.IsSausageRollPastry())
			m_Text = "Blow on Sausage Roll";
		else
			m_Text = "Blow on Pie";

		return true;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player)
			return;

		Keybro_UnwrappedPastry_Base pastry = Keybro_UnwrappedPastry_Base.Cast(action_data.m_MainItem);
		if (!pastry || !pastry.IsHotPastryWarningEnabled())
			return;

		if (pastry.GetHierarchyRootPlayer() != action_data.m_Player)
			return;

		if (!pastry.CanHaveTemperature())
			return;

		float curTemp = pastry.GetTemperature();
		if (curTemp < KeybroHotPastryHelper.HOT_THRESHOLD_C)
			return;

		float cooledTemp = Math.Max(KeybroHotPastryHelper.MIN_COOLED_TEMP_C, curTemp - KeybroHotPastryHelper.BLOW_COOLING_DELTA_C);
		pastry.SetTemperatureDirect(cooledTemp);
		pastry.Synchronize();

		if (action_data.m_Player.IsAlive())
		{
			if (!GetGame().IsMultiplayer() || action_data.m_Player.GetIdentity())
			{
				action_data.m_Player.MessageFriendly("Safer communities together.");
			}
		}
	}
};
