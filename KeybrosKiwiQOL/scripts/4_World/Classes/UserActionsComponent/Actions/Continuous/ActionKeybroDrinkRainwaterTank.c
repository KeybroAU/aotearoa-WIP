// KeybrosKiwiQOL -- Drink directly from Corrugated Iron Rainwater Tank brass bib-cock tap
// Works alongside vanilla bottle/canteen filling (ActionFillBottleBase in 1.26-1.29 / ActionObtainLiquidBase in 1.30+)

class ActionKeybroDrinkRainwaterTankCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousRepeat(UATimeSpent.DRINK_WELL);
	}
};

class ActionKeybroDrinkRainwaterTank : ActionContinuousBase
{
	protected static const float SIP_ML = 200.0;

	void ActionKeybroDrinkRainwaterTank()
	{
		m_CallbackClass = ActionKeybroDrinkRainwaterTankCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DRINKWELL;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_Text = "Drink from Tap";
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

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target || !target.GetObject())
			return false;

		if (item)
			return false;

		Keybro_RainwaterTank tank = Keybro_RainwaterTank.Cast(target.GetObject());
		if (!tank || tank.IsRuined())
			return false;

		if (tank.GetQuantity() < 25.0)
			return false;

		return (tank.GetLiquidType() == LIQUID_WATER);
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_Target)
			return;

		Keybro_RainwaterTank tank = Keybro_RainwaterTank.Cast(action_data.m_Target.GetObject());
		if (!tank || tank.IsRuined() || tank.GetQuantity() <= 0.0)
			return;

		float drinkMl = Math.Min(SIP_ML, tank.GetQuantity());
		if (drinkMl <= 0.0)
			return;

		tank.AddQuantity(-drinkMl);

		PlayerConsumeData consumeData = new PlayerConsumeData();
		consumeData.m_Type = EConsumeType.ENVIRO_WELL;
		consumeData.m_Amount = drinkMl;
		consumeData.m_Source = null;
		consumeData.m_Agents = action_data.m_Player.GetBloodyHandsPenaltyAgents();
		consumeData.m_LiquidType = LIQUID_CLEANWATER;
		action_data.m_Player.Consume(consumeData);
	}
};

modded class PlayerBase
{
	override void SetActions(out TInputActionMap InputActionMap)
	{
		super.SetActions(InputActionMap);
		AddAction(ActionKeybroDrinkRainwaterTank, InputActionMap);
	}
};
