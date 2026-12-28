// KeybrosKiwiKai — Unwrap Cooked Pie / Sausage Roll Action

// Replaces wrapped cooked item in hands with unwrapped edible pastry, preserving FoodStage,

// temperature (SetTemperatureDirect), health, quantity, and agents on both server and client.



class ActionKeybroUnwrapFoodCB : ActionContinuousBaseCB

{

	override void CreateActionComponent()

	{

		m_ActionData.m_ActionComponent = new CAContinuousTime(1.8);

	}

};



class ActionKeybroUnwrapFood : ActionContinuousBase

{

	void ActionKeybroUnwrapFood()

	{

		m_CallbackClass = ActionKeybroUnwrapFoodCB;

		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_OPENITEM;

		m_CommandUIDProne = DayZPlayerConstants.CMD_ACTIONFB_OPENITEM;

		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_LOW;

		m_Text = "Unwrap";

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

		Keybro_WrappedFood_Base wrapped = Keybro_WrappedFood_Base.Cast(item);

		if (!wrapped)

			return false;



		if (wrapped.GetUnwrappedClassname() == "")

			return false;



		return wrapped.CanUnwrapFood();

	}



	override void OnFinishProgressServer(ActionData action_data)

	{

		Keybro_WrappedFood_Base wrapped = Keybro_WrappedFood_Base.Cast(action_data.m_MainItem);

		if (!wrapped || !action_data.m_Player)

			return;



		if (wrapped.GetHierarchyRootPlayer() != action_data.m_Player)

			return;



		if (!wrapped.CanUnwrapFood())

			return;



		string unwrappedType = wrapped.GetUnwrappedClassname();

		if (unwrappedType == "")

			return;



		KeybroUnwrapFoodLambda lambda = new KeybroUnwrapFoodLambda(wrapped, unwrappedType, action_data.m_Player);

		action_data.m_Player.ServerReplaceItemInHandsWithNew(lambda);

	}

};



class KeybroUnwrapFoodLambda : TurnItemIntoItemLambda
{
	protected PlayerBase m_UnwrapPlayer;

	void KeybroUnwrapFoodLambda(EntityAI old_item, string new_item_type, PlayerBase player)
	{
		m_UnwrapPlayer = player;
		SetTransferParams(true, true, true, false, -1);
	}

	override void CopyOldPropertiesToNew(notnull EntityAI old_item, EntityAI new_item)
	{
		super.CopyOldPropertiesToNew(old_item, new_item);

		Edible_Base oldFood = Edible_Base.Cast(old_item);
		Edible_Base newFood = Edible_Base.Cast(new_item);
		if (oldFood && newFood)
		{
			// Explicit FoodStage transfer (MiscGameplayFunctions only auto-transfers when both CanDecay())
			if (oldFood.GetFoodStage() && newFood.GetFoodStage())
			{
				newFood.TransferFoodStage(oldFood);
			}

			// Carry over exact cooking temperature using DayZ 1.26+ non-obsolete API
			newFood.SetTemperatureDirect(oldFood.GetTemperature());

			// Preserve full health & quantity proportion if max quantities ever differ
			float maxOld = oldFood.GetQuantityMax();
			float maxNew = newFood.GetQuantityMax();
			if (maxOld > 0 && maxNew > 0)
			{
				float ratio = oldFood.GetQuantity() / maxOld;
				newFood.SetQuantity(Math.Clamp(ratio * maxNew, 0, maxNew));
			}

			newFood.UpdateVisualsEx(true);
			newFood.Synchronize();

			Keybro_UnwrappedPastry_Base unwrappedPastry = Keybro_UnwrappedPastry_Base.Cast(newFood);
			if (unwrappedPastry && m_UnwrapPlayer)
			{
				unwrappedPastry.Keybro_TryWarnHotPastry(m_UnwrapPlayer);
			}
		}
	}
};

