class ActionKeybroJumpStartCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(4.0);
	}
};

class ActionKeybroJumpStart extends ActionContinuousBase
{
	void ActionKeybroJumpStart()
	{
		m_CallbackClass = ActionKeybroJumpStartCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Jump start battery";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target || !item || !item.IsKindOf("Keybro_JumpLeads"))
			return false;
		ItemBase receiver = Keybro_KeepUtil.ResolveTargetBattery(target.GetObject());
		if (!receiver || receiver.IsRuined() || !receiver.GetCompEM())
			return false;
		if (receiver.GetCompEM().GetEnergy() >= receiver.GetCompEM().GetEnergyMax() - 1.0)
			return false;
		ItemBase donor = Keybro_KeepUtil.FindChargedBattery(player, receiver);
		return donor != null;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_Target)
			return;
		ItemBase receiver = Keybro_KeepUtil.ResolveTargetBattery(action_data.m_Target.GetObject());
		ItemBase donor = Keybro_KeepUtil.FindChargedBattery(action_data.m_Player, receiver);
		Keybro_KeepUtil.TransferCharge(donor, receiver);
	}
};

class ActionKeybroSiphonFuelCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(6.0);
	}
};

class ActionKeybroSiphonFuel extends ActionContinuousBase
{
	void ActionKeybroSiphonFuel()
	{
		m_CallbackClass = ActionKeybroSiphonFuelCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Siphon fuel";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target || !item || !item.IsKindOf("Keybro_FuelSiphon"))
			return false;
		Car car = Car.Cast(target.GetObject());
		if (!car)
			return false;
		if (car.GetFluidFraction(CarFluid.FUEL) <= 0.01)
			return false;
		return Keybro_KeepUtil.FindFuelCan(player) != null;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_Target)
			return;
		Car car = Car.Cast(action_data.m_Target.GetObject());
		ItemBase can = Keybro_KeepUtil.FindFuelCan(action_data.m_Player);
		if (!car || !can)
			return;

		float available = car.GetFluidCapacity(CarFluid.FUEL) * car.GetFluidFraction(CarFluid.FUEL) * 1000.0;
		float space = can.GetQuantityMax() - can.GetQuantity();
		float move = 2000.0;
		if (available < move)
			move = available;
		if (space < move)
			move = space;
		if (move <= 1.0)
			return;

		car.Leak(CarFluid.FUEL, move * 0.001);
		if (can.GetQuantity() <= 0)
			can.SetLiquidType(LIQUID_GASOLINE);
		can.AddQuantity(move);
	}
};

class ActionKeybroFitSpareWheelCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(6.0);
	}
};

class ActionKeybroFitSpareWheel extends ActionContinuousBase
{
	void ActionKeybroFitSpareWheel()
	{
		m_CallbackClass = ActionKeybroFitSpareWheelCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Fit spare wheel";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target || !item || !item.IsKindOf("Keybro_SpareWheel"))
			return false;
		if (!Keybro_KeepUtil.PlayerHasLugWrench(player))
			return false;
		Car car = Car.Cast(target.GetObject());
		return Keybro_KeepUtil.FindRuinedWheel(car) != null;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_Target || !action_data.m_MainItem)
			return;
		if (!Keybro_KeepUtil.PlayerHasLugWrench(action_data.m_Player))
			return;
		Car car = Car.Cast(action_data.m_Target.GetObject());
		EntityAI ruined = Keybro_KeepUtil.FindRuinedWheel(car);
		if (!car || !ruined)
			return;
		string goodType = Keybro_KeepUtil.GoodWheelType(ruined.GetType());
		if (goodType == "")
			return;

		InventoryLocation il = new InventoryLocation;
		if (!ruined.GetInventory().GetCurrentInventoryLocation(il))
			return;
		int slotId = il.GetSlot();
		GetGame().ObjectDelete(ruined);
		EntityAI fitted = car.GetInventory().CreateAttachmentEx(goodType, slotId);
		if (fitted)
			action_data.m_MainItem.Delete();
	}
};

class ActionKeybroFilterWaterCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(4.0);
	}
};

class ActionKeybroFilterWater extends ActionContinuousBase
{
	void ActionKeybroFilterWater()
	{
		m_CallbackClass = ActionKeybroFilterWaterCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Filter water";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!item || !item.IsKindOf("Keybro_WaterFilter") || item.GetQuantity() <= 0)
			return false;
		ItemBase bottle = ItemBase.Cast(target.GetObject());
		if (!bottle || !bottle.IsLiquidContainer() || bottle.GetQuantity() <= 0)
			return false;
		if ((bottle.GetLiquidContainerMask() & LIQUID_CLEANWATER) == 0)
			return false;
		return Keybro_KeepUtil.IsDirtyWater(bottle.GetLiquidType());
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_MainItem || !action_data.m_Target)
			return;
		ItemBase filter = action_data.m_MainItem;
		ItemBase bottle = ItemBase.Cast(action_data.m_Target.GetObject());
		if (!filter || !bottle || filter.GetQuantity() <= 0)
			return;
		if (!Keybro_KeepUtil.IsDirtyWater(bottle.GetLiquidType()))
			return;

		bottle.SetLiquidType(LIQUID_CLEANWATER);
		float wear = bottle.GetQuantity() / 40.0;
		if (wear < 1.0)
			wear = 1.0;
		filter.AddQuantity(-wear);
	}
};

class ActionKeybroSetCrayPotCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(2.0);
	}
};

class ActionKeybroSetCrayPot extends ActionContinuousBase
{
	void ActionKeybroSetCrayPot()
	{
		m_CallbackClass = ActionKeybroSetCrayPotCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Set cray pot";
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
		Keybro_CrayPot pot = Keybro_CrayPot.Cast(item);
		if (!player || !pot)
			return false;
		vector pos = player.GetPosition();
		if (GetGame().SurfaceIsSea(pos[0], pos[2]))
			return true;
		if (GetGame().SurfaceIsPond(pos[0], pos[2]))
			return true;
		return GetGame().GetWaterDepth(pos) > 0.2;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_MainItem)
			return;
		Keybro_CrayPot pot = Keybro_CrayPot.Cast(action_data.m_MainItem);
		if (!pot)
			return;
		vector pos = action_data.m_Player.GetPosition();
		vector dir = action_data.m_Player.GetDirection();
		pos = pos + (dir * 1.2);
		pos[1] = GetGame().SurfaceY(pos[0], pos[2]);
		action_data.m_Player.ServerDropEntity(pot);
		pot.SetPosition(pos);
	}
};

class ActionKeybroLightSmokerCB extends ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(3.0);
	}
};

class ActionKeybroLightSmoker extends ActionContinuousBase
{
	void ActionKeybroLightSmoker()
	{
		m_CallbackClass = ActionKeybroLightSmokerCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Light smoker";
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
		Keybro_MeatSmoker smoker = Keybro_MeatSmoker.Cast(target.GetObject());
		if (!smoker)
			return false;
		return smoker.CanStartSmoke();
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target)
			return;
		Keybro_MeatSmoker smoker = Keybro_MeatSmoker.Cast(action_data.m_Target.GetObject());
		if (smoker)
			smoker.StartSmoke();
	}
};
