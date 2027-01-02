class ActionKBPickFruitCB: ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(UATimeSpent.DEFAULT_PICK);
	}
}

// Look at the leaves of a fruit tree, vine or bush and hold the action key to pick a handful.
class ActionKBPickFruit: ActionContinuousBase
{
	void ActionKBPickFruit()
	{
		m_CallbackClass = ActionKBPickFruitCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_LOW;
		m_Text = "#harvest";
	}

	override typename GetInputType()
	{
		return ContinuousInteractActionInput;
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override void OnActionInfoUpdate(PlayerBase player, ActionTarget target, ItemBase item)
	{
		m_Text = "#harvest";

		KB_FruitPlant_Base plant = KB_FruitPlant_Base.Cast(target.GetObject());
		if (plant)
			m_Text = m_Text + " " + MiscGameplayFunctions.GetItemDisplayNameKey(plant.KBGetFruitType());
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		KB_FruitPlant_Base plant = KB_FruitPlant_Base.Cast(target.GetObject());
		return plant && plant.KBGetFruitType() != "";
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		KB_FruitPlant_Base plant = KB_FruitPlant_Base.Cast(action_data.m_Target.GetObject());
		if (!plant)
			return;

		PlayerBase player = action_data.m_Player;
		int picked = plant.KBTakeFruit();
		if (picked == 0)
		{
			player.MessageAction("Nothing ripe left. Give it some time to grow back.");
			return;
		}

		string type = plant.KBGetFruitType();
		for (int i = 0; i < picked; i++)
		{
			// Into your pockets or bag if there is room, otherwise by your feet.
			if (!player.GetInventory().CreateInInventory(type))
				player.SpawnEntityOnGroundRaycastDispersed(type, DEFAULT_SPAWN_DISTANCE, UAItemsSpreadRadius.VERY_NARROW);
		}
	}
}

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);

		actions.Insert(ActionKBPickFruit);
	}
}
