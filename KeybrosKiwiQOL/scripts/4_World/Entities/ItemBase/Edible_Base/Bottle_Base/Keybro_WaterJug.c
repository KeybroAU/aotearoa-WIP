// KeybrosKiwiQOL -- 10L Insulated Tradie Water Cooler Jug
// Bottle_Base liquid container (10,000 ml capacity) supporting direct drinking,
// filling from wells/streams/Keybro_RainwaterTank, pouring/transferring into
// canteens & water bottles, and upright surface placement.

class Keybro_WaterJug_ColorBase extends Bottle_Base
{
	override bool IsOpen()
	{
		return true;
	}

	override void EEInit()
	{
		super.EEInit();

		// Ensure spawned jugs with initial water have LIQUID_WATER synced server-side
		if (GetGame().IsServer() && GetQuantity() > 0 && GetLiquidType() == 0)
		{
			SetLiquidType(LIQUID_WATER, true);
		}
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
};

class Keybro_WaterJug_Red extends Keybro_WaterJug_ColorBase {};
class Keybro_WaterJug_Keybrobi extends Keybro_WaterJug_ColorBase {};
