// KeybrosKiwiQOL -- Cantilever Metal Tradie Toolbox
// DayZ 1.26+ Enforce Script:
//   - DeployableContainer_Base subclass with 8x5 (40-slot) internal cargo and 3 dedicated
//     quick-access base-building tool slots (Hammer, Pliers, Nails).
//   - Hinged lid (`LidOpen` rotation source in model.cfg) with net-synced & version-persisted
//     open/closed state. Carryable in hands or cargo when latched closed; blocks recursive nesting.

class Keybro_TradieToolbox_Base extends DeployableContainer_Base
{
	static const int SAVE_VERSION = 1;

	protected bool m_IsOpened;

	void Keybro_TradieToolbox_Base()
	{
		m_IsOpened = false;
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
		if (item && item.IsKindOf("Keybro_TradieToolbox_Base"))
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
		if (parent && parent.IsKindOf("Keybro_TradieToolbox_Base"))
			return false;
		return true;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		if (!super.CanPutIntoHands(parent))
			return false;
		return true;
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroOpenTradieToolbox);
		AddAction(ActionKeybroCloseTradieToolbox);
	}
};

class Keybro_TradieToolbox_HammerSnag extends Keybro_TradieToolbox_Base {};
class Keybro_TradieToolbox_SouthernIron extends Keybro_TradieToolbox_Base {};
