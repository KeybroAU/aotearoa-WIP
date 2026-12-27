// KeybrosKiwiQOL -- Continuous Crafting Actions for Beer-Battered Fish & Chips in Keybro_BushBilly
// Verified against DayZ 1.26+ ActionContinuousBase / ContinuousDefaultActionInput / ContinuousInteractActionInput.
//
// Provides two synchronized entry points sharing Keybro_BushBilly's recipe helpers:
//   1. ActionKeybroCraftFishAndChips       -- Billy held in hands (ContinuousDefaultActionInput, hold LMB ~3.0s)
//   2. ActionKeybroCraftFishAndChipsTarget -- Billy on ground or cooking stand/tripod (ContinuousInteractActionInput, hold F ~3.0s)
//
// Optional Paper attachment in slot "Keybro_WrappingPaper":
//   - Attached Paper -> consumes Paper + spawns Keybro_FishAndChips_Wrapped   ("Craft & Wrap Fish & Chips")
//   - No Paper       -> spawns Keybro_FishAndChips_Unwrapped                  ("Craft Fish & Chips")

class ActionKeybroCraftFishAndChipsCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(3.0);
	}
};

// -----------------------------------------------------------------------------
// 1. In-Hands Continuous Action (Billy held in hands)
// -----------------------------------------------------------------------------
class ActionKeybroCraftFishAndChips : ActionContinuousBase
{
	void ActionKeybroCraftFishAndChips()
	{
		m_CallbackClass = ActionKeybroCraftFishAndChipsCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_LOW;
		m_Text = "Craft Fish & Chips";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTNone;
	}

	override bool HasTarget()
	{
		return false;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		Keybro_BushBilly billy = Keybro_BushBilly.Cast(item);
		if (!billy)
			return false;

		bool hasPaper;
		if (!billy.CanCraftFishAndChips(hasPaper))
			return false;

		if (hasPaper)
			m_Text = "Craft & Wrap Fish & Chips";
		else
			m_Text = "Craft Fish & Chips";

		return true;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player)
			return;

		Keybro_BushBilly billy = Keybro_BushBilly.Cast(action_data.m_MainItem);
		if (!billy)
			return;

		if (billy.GetHierarchyRootPlayer() != action_data.m_Player)
			return;

		billy.CraftFishAndChipsServer(action_data.m_Player);
	}
};

// -----------------------------------------------------------------------------
// 2. World / Ground / Cooking-Stand Target Continuous Action (empty hands, look at Billy)
// -----------------------------------------------------------------------------
class ActionKeybroCraftFishAndChipsTarget : ActionContinuousBase
{
	void ActionKeybroCraftFishAndChipsTarget()
	{
		m_CallbackClass = ActionKeybroCraftFishAndChipsCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_CRAFTING;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_LOW;
		m_Text = "Craft Fish & Chips";
	}

	override typename GetInputType()
	{
		return ContinuousInteractActionInput;
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTNonRuined(UAMaxDistances.DEFAULT);
	}

	override bool HasTarget()
	{
		return true;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target || !target.GetObject())
			return false;

		Keybro_BushBilly billy = Keybro_BushBilly.Cast(target.GetObject());
		if (!billy)
			return false;

		// Only show world target action when Billy is placed in world or mounted on a cooking stand/fireplace
		if (billy.GetHierarchyRootPlayer() != null)
			return false;

		bool hasPaper;
		if (!billy.CanCraftFishAndChips(hasPaper))
			return false;

		if (hasPaper)
			m_Text = "Craft & Wrap Fish & Chips";
		else
			m_Text = "Craft Fish & Chips";

		return true;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_Target)
			return;

		Keybro_BushBilly billy = Keybro_BushBilly.Cast(action_data.m_Target.GetObject());
		if (!billy)
			return;

		if (billy.GetHierarchyRootPlayer() != null)
			return;

		billy.CraftFishAndChipsServer(action_data.m_Player);
	}
};
