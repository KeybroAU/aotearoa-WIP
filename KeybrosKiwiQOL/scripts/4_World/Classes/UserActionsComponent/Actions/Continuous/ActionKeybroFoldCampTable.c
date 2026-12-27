// KeybrosKiwiQOL -- Continuous fold-up action for 1.8m Camp Trestle Table
// Folds a deployed Keybro_CampTable cleanly back into Keybro_CampTable_Kit preserving health.

class ActionKeybroFoldCampTableCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(3.5);
	}
};

class ActionKeybroFoldCampTable extends ActionContinuousBase
{
	void ActionKeybroFoldCampTable()
	{
		m_CallbackClass = ActionKeybroFoldCampTableCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DEPLOY_2HD;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_MEDIUM;
		m_Text = "Fold Camp Table";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone();
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override typename GetInputType()
	{
		return ContinuousInteractActionInput;
	}

	override bool HasProgress()
	{
		return true;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target)
			return false;

		if (player.GetItemInHands() != null)
			return false;

		Keybro_CampTable table = Keybro_CampTable.Cast(target.GetObject());
		if (!table || table.IsRuined())
			return false;

		return true;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;

		Keybro_CampTable table = Keybro_CampTable.Cast(action_data.m_Target.GetObject());
		if (!table)
			return;

		vector pos = table.GetPosition();
		vector ori = table.GetOrientation();
		float healthFrac = table.GetHealth01("", "");

		Object kitObj = GetGame().CreateObjectEx("Keybro_CampTable_Kit", pos, ECE_PLACE_ON_SURFACE);
		ItemBase kit = ItemBase.Cast(kitObj);
		if (kit)
		{
			kit.SetPosition(pos);
			kit.SetOrientation(ori);
			kit.SetHealth01("", "", Math.Clamp(healthFrac, 0.25, 1.0));
		}

		table.DeleteSafe();
	}
};
