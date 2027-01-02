// KeybrosKiwiQOL keep-batch items.
// Fridge stops food decay only while a charged car battery is attached.
// Other containers filter cargo. Tools and stations do the job named in config.

class Keybro_CarFridge extends DeployableContainer_Base
{
	static const float DRAIN_PER_TICK = 1.5;
	static const float TICK_SECONDS = 10.0;
	protected ref Timer m_DrainTimer;

	void Keybro_CarFridge()
	{
		if (GetGame().IsServer())
		{
			m_DrainTimer = new Timer(CALL_CATEGORY_SYSTEM);
			m_DrainTimer.Run(TICK_SECONDS, this, "TickFridgeDrain", null, true);
		}
	}

	void ~Keybro_CarFridge()
	{
		if (m_DrainTimer)
			m_DrainTimer.Stop();
	}

	override void EEDelete(EntityAI parent)
	{
		if (m_DrainTimer)
			m_DrainTimer.Stop();
		super.EEDelete(parent);
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;
		if (!attachment)
			return false;
		return attachment.IsKindOf("CarBattery");
	}

	bool IsCooling()
	{
		if (IsRuined())
			return false;
		ItemBase battery = ItemBase.Cast(FindAttachmentBySlotName("CarBattery"));
		if (!battery || battery.IsRuined() || !battery.GetCompEM())
			return false;
		return battery.GetCompEM().GetEnergy() > 1.0;
	}

	void TickFridgeDrain()
	{
		if (!GetGame().IsServer())
			return;
		if (!IsCooling())
			return;
		ItemBase battery = ItemBase.Cast(FindAttachmentBySlotName("CarBattery"));
		if (!battery || !battery.GetCompEM())
			return;
		battery.GetCompEM().AddEnergy(-DRAIN_PER_TICK);
	}
};

class Keybro_JumpLeads extends ItemBase
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroJumpStart);
	}
};

class Keybro_FuelSiphon extends ItemBase
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroSiphonFuel);
	}
};

class Keybro_SpareWheel extends ItemBase
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroFitSpareWheel);
	}
};

class Keybro_WaterFilter extends ItemBase
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroFilterWater);
	}
};

class Keybro_Wheelbarrow extends DeployableContainer_Base
{
	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		if (!super.CanReceiveItemIntoCargo(item))
			return false;
		return Keybro_KeepUtil.IsBuildingMat(item);
	}

	override bool CanLoadItemIntoCargo(EntityAI item)
	{
		if (!super.CanLoadItemIntoCargo(item))
			return false;
		return Keybro_KeepUtil.IsBuildingMat(item);
	}
};

class Keybro_TackleBox extends Container_Base
{
	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;
		if (!attachment)
			return false;
		string slotName = InventorySlots.GetSlotName(slotId);
		if (slotName.IndexOf("Keybro_TackleHook") == 0)
			return attachment.IsKindOf("Hook");
		if (slotName.IndexOf("Keybro_TackleLine") == 0)
			return attachment.IsKindOf("Rope");
		if (slotName.IndexOf("Keybro_TackleBait") == 0)
			return attachment.IsKindOf("Worm");
		return true;
	}
};

class Keybro_GameBag extends Container_Base
{
	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		if (!super.CanReceiveItemIntoCargo(item))
			return false;
		return Keybro_KeepUtil.IsGameBagItem(item);
	}

	override bool CanLoadItemIntoCargo(EntityAI item)
	{
		if (!super.CanLoadItemIntoCargo(item))
			return false;
		return Keybro_KeepUtil.IsGameBagItem(item);
	}
};

class Keybro_CrayPot extends Container_Base
{
	static const int SAVE_VERSION = 1;
	static const float CATCH_SECONDS = 180.0;
	static const float TICK_SECONDS = 15.0;
	protected float m_SoakSeconds;
	protected bool m_HasCatch;
	protected ref Timer m_SoakTimer;

	void Keybro_CrayPot()
	{
		m_SoakSeconds = 0;
		m_HasCatch = false;
		if (GetGame().IsServer())
		{
			m_SoakTimer = new Timer(CALL_CATEGORY_SYSTEM);
			m_SoakTimer.Run(TICK_SECONDS, this, "TickCrayPot", null, true);
		}
	}

	void ~Keybro_CrayPot()
	{
		if (m_SoakTimer)
			m_SoakTimer.Stop();
	}

	override void EEDelete(EntityAI parent)
	{
		if (m_SoakTimer)
			m_SoakTimer.Stop();
		super.EEDelete(parent);
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroSetCrayPot);
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;
		if (!attachment)
			return false;
		return attachment.IsKindOf("Worm");
	}

	bool IsInWater()
	{
		vector pos = GetPosition();
		if (GetGame().SurfaceIsSea(pos[0], pos[2]))
			return true;
		if (GetGame().SurfaceIsPond(pos[0], pos[2]))
			return true;
		return GetGame().GetWaterDepth(pos) > 0.15;
	}

	void TickCrayPot()
	{
		if (!GetGame().IsServer())
			return;
		if (IsRuined() || m_HasCatch)
			return;
		if (GetHierarchyRootPlayer())
			return;
		if (!IsInWater())
			return;
		EntityAI bait = FindAttachmentBySlotName("Trap_Bait");
		if (!bait || bait.IsRuined())
			return;

		m_SoakSeconds = m_SoakSeconds + TICK_SECONDS;
		if (m_SoakSeconds < CATCH_SECONDS)
			return;

		string catchType = "Mackerel";
		int roll = Math.RandomInt(0, 3);
		if (roll == 1)
			catchType = "Carp";
		if (roll == 2)
			catchType = "Shrimp";

		EntityAI caught = GetInventory().CreateInInventory(catchType);
		if (!caught)
			caught = EntityAI.Cast(GetGame().CreateObjectEx(catchType, GetPosition(), ECE_PLACE_ON_SURFACE));
		if (!caught)
			return;

		m_HasCatch = true;
		bait.Delete();
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		ctx.Write(SAVE_VERSION);
		ctx.Write(m_SoakSeconds);
		ctx.Write(m_HasCatch);
	}

	override bool OnStoreLoad(ParamsReadContext ctx, int version)
	{
		if (!super.OnStoreLoad(ctx, version))
			return false;
		int saved = 0;
		if (!ctx.Read(saved))
			return false;
		if (saved >= 1)
		{
			if (!ctx.Read(m_SoakSeconds))
				return false;
			if (!ctx.Read(m_HasCatch))
				return false;
		}
		return true;
	}
};

class Keybro_MeatSmoker extends DeployableContainer_Base
{
	static const int SAVE_VERSION = 1;
	static const float SMOKE_SECONDS = 90.0;
	static const float TICK_SECONDS = 5.0;
	protected float m_SmokeSeconds;
	protected bool m_Smoking;
	protected ref Timer m_SmokeTimer;

	void Keybro_MeatSmoker()
	{
		m_SmokeSeconds = 0;
		m_Smoking = false;
		RegisterNetSyncVariableBool("m_Smoking");
		if (GetGame().IsServer())
		{
			m_SmokeTimer = new Timer(CALL_CATEGORY_SYSTEM);
			m_SmokeTimer.Run(TICK_SECONDS, this, "TickSmoker", null, true);
		}
	}

	void ~Keybro_MeatSmoker()
	{
		if (m_SmokeTimer)
			m_SmokeTimer.Stop();
	}

	override void EEDelete(EntityAI parent)
	{
		if (m_SmokeTimer)
			m_SmokeTimer.Stop();
		super.EEDelete(parent);
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroLightSmoker);
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;
		if (!attachment)
			return false;
		return attachment.IsKindOf("Firewood");
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		if (!super.CanReceiveItemIntoCargo(item))
			return false;
		Edible_Base food = Edible_Base.Cast(item);
		if (!food)
			return false;
		return food.IsMeat() || food.IsKindOf("Mackerel") || food.IsKindOf("Carp");
	}

	bool CanStartSmoke()
	{
		if (IsRuined() || m_Smoking)
			return false;
		ItemBase wood = ItemBase.Cast(FindAttachmentBySlotName("Firewood"));
		if (!wood || wood.IsRuined() || wood.GetQuantity() < 1)
			return false;
		return HasSmokeableFood();
	}

	bool HasSmokeableFood()
	{
		CargoBase cargo = GetInventory().GetCargo();
		if (!cargo)
			return false;
		int i = 0;
		for (i = 0; i < cargo.GetItemCount(); i++)
		{
			Edible_Base food = Edible_Base.Cast(cargo.GetItem(i));
			if (food && food.GetFoodStage() && food.CanChangeToNewStage(CookingMethodType.DRYING))
				return true;
		}
		return false;
	}

	void StartSmoke()
	{
		if (!GetGame().IsServer())
			return;
		if (!CanStartSmoke())
			return;
		ItemBase wood = ItemBase.Cast(FindAttachmentBySlotName("Firewood"));
		wood.AddQuantity(-1);
		m_Smoking = true;
		m_SmokeSeconds = 0;
		SetSynchDirty();
	}

	void TickSmoker()
	{
		if (!GetGame().IsServer() || !m_Smoking)
			return;
		m_SmokeSeconds = m_SmokeSeconds + TICK_SECONDS;
		if (m_SmokeSeconds < SMOKE_SECONDS)
			return;

		CargoBase cargo = GetInventory().GetCargo();
		if (cargo)
		{
			int i = 0;
			for (i = 0; i < cargo.GetItemCount(); i++)
			{
				Edible_Base food = Edible_Base.Cast(cargo.GetItem(i));
				if (!food || !food.GetFoodStage())
					continue;
				if (!food.CanChangeToNewStage(CookingMethodType.DRYING))
					continue;
				FoodStageType nextStage = food.GetNextFoodStageType(CookingMethodType.DRYING);
				if (nextStage != FoodStageType.NONE)
					food.ChangeFoodStage(nextStage);
			}
		}
		m_Smoking = false;
		m_SmokeSeconds = 0;
		SetSynchDirty();
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		ctx.Write(SAVE_VERSION);
		ctx.Write(m_SmokeSeconds);
		ctx.Write(m_Smoking);
	}

	override bool OnStoreLoad(ParamsReadContext ctx, int version)
	{
		if (!super.OnStoreLoad(ctx, version))
			return false;
		int saved = 0;
		if (!ctx.Read(saved))
			return false;
		if (saved >= 1)
		{
			if (!ctx.Read(m_SmokeSeconds))
				return false;
			if (!ctx.Read(m_Smoking))
				return false;
		}
		return true;
	}
};

class Keybro_GunRodRack extends ItemBase
{
	override bool IsDeployable()
	{
		return true;
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;
		if (!attachment)
			return false;
		string slotName = InventorySlots.GetSlotName(slotId);
		if (slotName == "Keybro_RackShotgun")
			return attachment.IsKindOf("Shotgun_Base");
		if (slotName.IndexOf("Keybro_RackRifle") == 0)
			return attachment.IsKindOf("Rifle_Base") && !attachment.IsKindOf("Shotgun_Base");
		if (slotName.IndexOf("Keybro_RackRod") == 0)
			return attachment.IsKindOf("FishingRod_Base_New");
		return false;
	}
};

class Keybro_KeepUtil
{
	static bool IsBuildingMat(EntityAI item)
	{
		if (!item)
			return false;
		if (item.IsKindOf("WoodenLog"))
			return true;
		if (item.IsKindOf("WoodenPlank"))
			return true;
		if (item.IsKindOf("MetalPlate"))
			return true;
		if (item.IsKindOf("Stone"))
			return true;
		if (item.IsKindOf("Nail"))
			return true;
		if (item.IsKindOf("NailBox"))
			return true;
		return false;
	}

	static bool IsGameBagItem(EntityAI item)
	{
		if (!item)
			return false;
		if (item.IsKindOf("Pelt_Base"))
			return true;
		if (item.IsKindOf("Guts"))
			return true;
		if (item.IsKindOf("Lard"))
			return true;
		if (item.IsMeat())
			return true;
		return false;
	}

	static bool IsVehicleBattery(EntityAI item)
	{
		if (!item)
			return false;
		return item.IsKindOf("CarBattery") || item.IsKindOf("TruckBattery");
	}

	static ItemBase FindChargedBattery(PlayerBase player, EntityAI exclude)
	{
		if (!player)
			return null;
		array<EntityAI> items = new array<EntityAI>;
		player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);
		int i = 0;
		for (i = 0; i < items.Count(); i++)
		{
			ItemBase bat = ItemBase.Cast(items.Get(i));
			if (!bat || bat == exclude || !IsVehicleBattery(bat) || bat.IsRuined() || !bat.GetCompEM())
				continue;
			if (bat.GetCompEM().GetEnergy() > 20.0)
				return bat;
		}

		array<Object> nearby = new array<Object>;
		GetGame().GetObjectsAtPosition(player.GetPosition(), 6.0, nearby, null);
		for (i = 0; i < nearby.Count(); i++)
		{
			Car car = Car.Cast(nearby.Get(i));
			if (!car)
				continue;
			ItemBase carBat = BatteryOnCar(car);
			if (!carBat || carBat == exclude || carBat.IsRuined() || !carBat.GetCompEM())
				continue;
			if (carBat.GetCompEM().GetEnergy() > 20.0)
				return carBat;
		}
		return null;
	}

	static ItemBase BatteryOnCar(Car car)
	{
		if (!car)
			return null;
		ItemBase bat = ItemBase.Cast(car.FindAttachmentBySlotName("CarBattery"));
		if (!bat)
			bat = ItemBase.Cast(car.FindAttachmentBySlotName("TruckBattery"));
		return bat;
	}

	static ItemBase ResolveTargetBattery(Object target)
	{
		ItemBase direct = ItemBase.Cast(target);
		if (direct && IsVehicleBattery(direct))
			return direct;
		Car car = Car.Cast(target);
		if (car)
			return BatteryOnCar(car);
		return null;
	}

	static bool TransferCharge(ItemBase donor, ItemBase receiver)
	{
		if (!donor || !receiver || donor == receiver)
			return false;
		if (!donor.GetCompEM() || !receiver.GetCompEM())
			return false;
		float room = receiver.GetCompEM().GetEnergyMax() - receiver.GetCompEM().GetEnergy();
		float available = donor.GetCompEM().GetEnergy();
		if (room <= 1.0 || available <= 1.0)
			return false;
		float move = room;
		if (available < move)
			move = available;
		donor.GetCompEM().AddEnergy(-move);
		receiver.GetCompEM().AddEnergy(move);
		return true;
	}

	static ItemBase FindFuelCan(PlayerBase player)
	{
		if (!player)
			return null;
		array<EntityAI> items = new array<EntityAI>;
		player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);
		int i = 0;
		for (i = 0; i < items.Count(); i++)
		{
			ItemBase can = ItemBase.Cast(items.Get(i));
			if (!can || !can.IsLiquidContainer())
				continue;
			if ((can.GetLiquidContainerMask() & LIQUID_GASOLINE) == 0)
				continue;
			if (can.GetQuantity() >= can.GetQuantityMax())
				continue;
			if (can.GetQuantity() > 0 && can.GetLiquidType() != LIQUID_GASOLINE)
				continue;
			return can;
		}
		return null;
	}

	static bool PlayerHasLugWrench(PlayerBase player)
	{
		if (!player)
			return false;
		array<EntityAI> items = new array<EntityAI>;
		player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);
		int i = 0;
		for (i = 0; i < items.Count(); i++)
		{
			if (items.Get(i) && items.Get(i).IsKindOf("LugWrench") && !items.Get(i).IsRuined())
				return true;
		}
		return false;
	}

	static string GoodWheelType(string ruinedType)
	{
		if (ruinedType == "HatchbackWheel_Ruined")
			return "HatchbackWheel";
		if (ruinedType == "CivSedanWheel_Ruined")
			return "CivSedanWheel";
		if (ruinedType == "Hatchback_02_Wheel_Ruined")
			return "Hatchback_02_Wheel";
		if (ruinedType == "Sedan_02_Wheel_Ruined")
			return "Sedan_02_Wheel";
		if (ruinedType == "Truck_01_Wheel_Ruined")
			return "Truck_01_Wheel";
		if (ruinedType == "Truck_01_WheelDouble_Ruined")
			return "Truck_01_WheelDouble";
		if (ruinedType == "Offroad_02_Wheel_Ruined")
			return "Offroad_02_Wheel";
		return "";
	}

	static EntityAI FindRuinedWheel(Car car)
	{
		if (!car)
			return null;
		int i = 0;
		int count = car.GetInventory().AttachmentCount();
		for (i = 0; i < count; i++)
		{
			EntityAI att = car.GetInventory().GetAttachmentFromIndex(i);
			if (att && GoodWheelType(att.GetType()) != "")
				return att;
		}
		return null;
	}

	static bool IsDirtyWater(int liquidType)
	{
		if (liquidType == LIQUID_FRESHWATER)
			return true;
		if (liquidType == LIQUID_RIVERWATER)
			return true;
		if (liquidType == LIQUID_SALTWATER)
			return true;
		if (liquidType == LIQUID_STILLWATER)
			return true;
		if (liquidType == LIQUID_WATER)
			return true;
		return false;
	}
};
