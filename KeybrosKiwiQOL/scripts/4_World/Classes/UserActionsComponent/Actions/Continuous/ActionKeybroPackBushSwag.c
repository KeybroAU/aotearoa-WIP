// KeybrosKiwiQOL -- Continuous pack-up action for Canvas Bush Swag
// Packs an empty deployed Keybro_BushSwag_Base back into its matching rolled Keybro_BushSwag_Kit_*.

class ActionKeybroPackBushSwagCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(4.0);
	}
};

class ActionKeybroPackBushSwag extends ActionContinuousBase
{
	void ActionKeybroPackBushSwag()
	{
		m_CallbackClass = ActionKeybroPackBushSwagCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DEPLOY_2HD;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_MEDIUM;
		m_Text = "Roll Up Bush Swag";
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

		Keybro_BushSwag_Base swag = Keybro_BushSwag_Base.Cast(target.GetObject());
		if (!swag || swag.IsRuined())
			return false;

		return swag.IsSwagCargoEmpty();
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;

		Keybro_BushSwag_Base swag = Keybro_BushSwag_Base.Cast(action_data.m_Target.GetObject());
		if (!swag || !swag.IsSwagCargoEmpty())
			return;

		string kitType = swag.GetPackedKitClassname();
		if (kitType == "")
			return;

		vector pos = swag.GetPosition();
		vector ori = swag.GetOrientation();
		float healthFrac = swag.GetHealth01("", "");

		Object kitObj = GetGame().CreateObjectEx(kitType, pos, ECE_PLACE_ON_SURFACE);
		ItemBase kit = ItemBase.Cast(kitObj);
		if (kit)
		{
			kit.SetPosition(pos);
			kit.SetOrientation(ori);
			kit.SetHealth01("", "", Math.Clamp(healthFrac, 0.25, 1.0));
		}

		swag.DeleteSafe();
	}
};
