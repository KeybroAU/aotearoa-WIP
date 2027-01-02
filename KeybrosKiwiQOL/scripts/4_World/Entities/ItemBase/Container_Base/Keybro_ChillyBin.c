// KeybrosKiwiQOL -- Portable Chilly Bin / Esky (30L)
// Verified against DayZ 1.26+ 4_World Container_Base / DeployableContainer_Base / Edible_Base APIs.
//
// Features:
//  - Container_Base / DeployableContainer_Base subclass (6x5 cargo, 5x4 item footprint).
//  - Hinged lid (`LidOpen` rotation source in model.cfg) with net-synced & persisted open/closed state.
//  - Carryable in hands and storable in vehicle trunks when lid is latched closed (even with food inside).
//  - Server-side food preservation: slows Edible_Base decay 5x when closed (2x when open) via
//    Edible_Base.ProcessDecay hook (zero per-entity repeating CallLater timers) and dampens
//    temperature drift of cargo items toward insulated chilled equilibrium on OnCEIterate.

class Keybro_ChillyBin_Base extends DeployableContainer_Base
{
	static const int   SAVE_VERSION        = 1;
	static const float DECAY_MULT_CLOSED   = 0.20; // 5x slower food decay with lid latched
	static const float DECAY_MULT_OPEN     = 0.50; // 2x slower food decay with lid open
	static const float CHILL_TARGET_TEMP_C = 6.0;  // insulated cool target temperature (deg C)
	static const float TEMP_TICK_INTERVAL  = 20.0; // seconds between insulated temp damping passes
	static const float TEMP_DAMP_RATE      = 0.12; // gentle pull toward chilled equilibrium per tick

	protected bool  m_IsOpened;
	protected float m_TempTickAccum;

	void Keybro_ChillyBin_Base()
	{
		m_IsOpened = false;
		m_TempTickAccum = 0.0;
		RegisterNetSyncVariableBool("m_IsOpened");
	}

	override void EEInit()
	{
		super.EEInit();
		UpdateVisualState();
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		UpdateVisualState();
	}

	override void Open()
	{
		if (m_IsOpened)
			return;
		m_IsOpened = true;
		SetSynchDirty();
		UpdateVisualState();
	}

	override void Close()
	{
		if (!m_IsOpened)
			return;
		m_IsOpened = false;
		SetSynchDirty();
		UpdateVisualState();
	}

	override bool IsOpen()
	{
		return m_IsOpened;
	}

	protected void UpdateVisualState()
	{
		if (m_IsOpened)
		{
			SetAnimationPhase("LidOpen", 1.0);
		}
		else
		{
			SetAnimationPhase("LidOpen", 0.0);
		}
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		ctx.Write(SAVE_VERSION);
		ctx.Write(m_IsOpened);
	}

	override bool OnStoreLoad(ParamsReadContext ctx, int version)
	{
		if (!super.OnStoreLoad(ctx, version))
			return false;

		int savedVersion = 0;
		if (!ctx.Read(savedVersion))
			return false;

		if (savedVersion >= 1)
		{
			if (!ctx.Read(m_IsOpened))
				return false;
		}
		return true;
	}

	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();
		SetSynchDirty();
		UpdateVisualState();
	}

	override bool CanDisplayCargo()
	{
		if (!super.CanDisplayCargo())
			return false;
		return m_IsOpened;
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		if (!super.CanReceiveItemIntoCargo(item))
			return false;
		if (!m_IsOpened)
			return false;
		if (item && item.IsKindOf("Keybro_ChillyBin_Base"))
			return false;
		return true;
	}

	override bool CanReleaseCargo(EntityAI cargo)
	{
		if (!super.CanReleaseCargo(cargo))
			return false;
		return m_IsOpened;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		if (m_IsOpened)
			return false;
		if (parent && parent.IsKindOf("Keybro_ChillyBin_Base"))
			return false;
		return true;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		if (!super.CanPutIntoHands(parent))
			return false;
		return true;
	}

	override void OnCEIterate(float currentTime, float elapsedTime)
	{
		super.OnCEIterate(currentTime, elapsedTime);

		if (!GetGame().IsServer())
			return;

		if (IsRuined())
			return;

		m_TempTickAccum = m_TempTickAccum + elapsedTime;
		if (m_TempTickAccum < TEMP_TICK_INTERVAL)
			return;

		m_TempTickAccum = 0.0;
		Keybro_DampenCargoTemperature();
	}

	protected void Keybro_DampenCargoTemperature()
	{
		GameInventory inv = GetInventory();
		if (!inv)
			return;

		CargoBase cargo = inv.GetCargo();
		if (!cargo)
			return;

		float rate = TEMP_DAMP_RATE;
		if (m_IsOpened)
		{
			rate = TEMP_DAMP_RATE * 0.35;
		}

		int count = cargo.GetItemCount();
		int i = 0;
		EntityAI ent = null;
		Edible_Base food = null;
		float curTemp = 0.0;
		float newTemp = 0.0;

		for (i = 0; i < count; i++)
		{
			ent = cargo.GetItem(i);
			food = Edible_Base.Cast(ent);
			if (!food)
				continue;

			if (!food.CanHaveTemperature())
				continue;

			curTemp = food.GetTemperature();
			if (curTemp > CHILL_TARGET_TEMP_C)
			{
				newTemp = curTemp - ((curTemp - CHILL_TARGET_TEMP_C) * rate);
				if (newTemp < CHILL_TARGET_TEMP_C)
				{
					newTemp = CHILL_TARGET_TEMP_C;
				}
				food.SetTemperatureDirect(newTemp);
			}
			else if (curTemp < 1.0 && !m_IsOpened)
			{
				// Prevent items from freezing solid inside the insulated chilly bin
				newTemp = curTemp + ((CHILL_TARGET_TEMP_C - curTemp) * rate);
				food.SetTemperatureDirect(newTemp);
			}
		}
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroOpenChillyBin);
		AddAction(ActionKeybroCloseChillyBin);
	}
};

class Keybro_ChillyBin_Blue extends Keybro_ChillyBin_Base {};
class Keybro_ChillyBin_Red extends Keybro_ChillyBin_Base {};
class Keybro_ChillyBin_Olive extends Keybro_ChillyBin_Base {};

// Server-side food decay slowdown for any Edible_Base stored inside a Keybro Chilly Bin
modded class Edible_Base
{
	protected Keybro_ChillyBin_Base Keybro_FindParentChillyBin()
	{
		EntityAI parent = GetHierarchyParent();
		int depth = 0;
		Keybro_ChillyBin_Base chillyBin = null;

		while (parent && depth < 3)
		{
			chillyBin = Keybro_ChillyBin_Base.Cast(parent);
			if (chillyBin)
				return chillyBin;
			parent = parent.GetHierarchyParent();
			depth++;
		}
		return null;
	}

	override void ProcessDecay(float delta, bool hasRootAsPlayer)
	{
		EntityAI parent = GetHierarchyParent();
		int depth = 0;
		while (parent && depth < 4)
		{
			Keybro_CarFridge fridge = Keybro_CarFridge.Cast(parent);
			if (fridge && fridge.IsCooling())
				return;

			Keybro_GameBag bag = Keybro_GameBag.Cast(parent);
			if (bag && !bag.IsRuined())
				delta = delta * 0.40;

			parent = parent.GetHierarchyParent();
			depth++;
		}

		if (Keybro_GambrelRail.IsCarcassHung(this))
			delta = delta * 0.35;

		Keybro_ChillyBin_Base chillyBin = Keybro_FindParentChillyBin();
		if (chillyBin && !chillyBin.IsRuined())
		{
			if (chillyBin.IsOpen())
			{
				delta = delta * Keybro_ChillyBin_Base.DECAY_MULT_OPEN;
			}
			else
			{
				delta = delta * Keybro_ChillyBin_Base.DECAY_MULT_CLOSED;
			}
		}
		super.ProcessDecay(delta, hasRootAsPlayer);
	}
};
