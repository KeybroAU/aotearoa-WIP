// KeybrosKiwiQOL -- 20L Heavy-Duty Utility Bucket (Hammer & Snag / Keybrobi)
// DayZ 1.26+ Enforce Script:
//   - Bottle_Base open-top 20000 ml (20L) liquid container.
//   - Fills smoothly from wells, rivers/ponds, and Keybro_RainwaterTank.
//   - Transfers liquid cleanly to canteens, water bottles, cooking pots, and garden plots.

class Keybro_UtilityBucket_ColorBase extends Bottle_Base
{
	override bool IsOpen()
	{
		return true;
	}

	override bool IsDeployable()
	{
		return true;
	}

	override float GetLiquidThroughputCoef()
	{
		// Faster pour/fill rate befitting a wide-mouth 20L tradie bucket
		return 2.5;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		if (!super.CanPutInCargo(parent))
			return false;

		// Prevent sloshing a mostly-full 20L open bucket inside a backpack
		if (GetQuantity() > 2000.0)
			return false;

		return true;
	}

	override string GetPouringSoundset()
	{
		return "emptyVessle_CanisterGasoline_SoundSet";
	}

	override string GetEmptyingLoopSoundsetHard()
	{
		return "pour_HardGround_CanisterGasoline_SoundSet";
	}

	override string GetEmptyingLoopSoundsetSoft()
	{
		return "pour_SoftGround_CanisterGasoline_SoundSet";
	}

	override string GetEmptyingLoopSoundsetWater()
	{
		return "pour_Water_CanisterGasoline_SoundSet";
	}

	override string GetEmptyingEndSoundsetHard()
	{
		return "pour_End_HardGround_CanisterGasoline_SoundSet";
	}

	override string GetEmptyingEndSoundsetSoft()
	{
		return "pour_End_SoftGround_CanisterGasoline_SoundSet";
	}

	override string GetEmptyingEndSoundsetWater()
	{
		return "pour_End_Water_CanisterGasoline_SoundSet";
	}

	override void SetActions()
	{
		super.SetActions();

		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
	}
};

class Keybro_UtilityBucket_Green extends Keybro_UtilityBucket_ColorBase
{
};

class Keybro_UtilityBucket_Keybrobi extends Keybro_UtilityBucket_ColorBase
{
};
