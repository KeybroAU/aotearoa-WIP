// KeybrosKiwiQOL gambrel rail and jaffle iron.
// The rail pins a nearby carcass in the world so it can still be skinned.
// The iron cooks a jaffle from bread plus a filling beside a lit heat source.

class Keybro_GambrelRail extends ItemBase
{
	static const int SAVE_VERSION = 1;
	static const float HANG_LIFETIME = 7200.0;
	static const float TICK_SECONDS = 2.0;
	static ref map<EntityAI, ref Keybro_GambrelRail> s_HungCarcasses;

	protected EntityAI m_Hung;
	protected bool m_HasHung;
	protected bool m_RestorePending;
	protected int m_RestoreTries;
	protected int m_HungId1;
	protected int m_HungId2;
	protected int m_HungId3;
	protected int m_HungId4;
	protected string m_HungType;
	protected vector m_HungPos;
	protected ref Timer m_HangTimer;

	void Keybro_GambrelRail()
	{
		m_HasHung = false;
		m_RestorePending = false;
		m_RestoreTries = 0;
		ClearHungIds();
		RegisterNetSyncVariableBool("m_HasHung");
		if (!s_HungCarcasses)
			s_HungCarcasses = new map<EntityAI, ref Keybro_GambrelRail>;
		if (GetGame().IsServer())
		{
			m_HangTimer = new Timer(CALL_CATEGORY_SYSTEM);
			m_HangTimer.Run(TICK_SECONDS, this, "TickHang", null, true);
		}
	}

	void ~Keybro_GambrelRail()
	{
		if (m_HangTimer)
			m_HangTimer.Stop();
	}

	override void EEDelete(EntityAI parent)
	{
		ReleaseCarcass();
		if (m_HangTimer)
			m_HangTimer.Stop();
		super.EEDelete(parent);
	}

	override bool IsDeployable()
	{
		return true;
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
		AddAction(ActionKeybroHangCarcass);
		AddAction(ActionKeybroTakeDownCarcass);
	}

	override void EEItemLocationChanged(notnull InventoryLocation oldLoc, notnull InventoryLocation newLoc)
	{
		super.EEItemLocationChanged(oldLoc, newLoc);
		if (!GetGame().IsServer())
			return;
		if (newLoc.GetType() != InventoryLocationType.GROUND)
			ReleaseCarcass();
	}

	static bool IsCarcassHung(EntityAI carcass)
	{
		if (!s_HungCarcasses || !carcass)
			return false;
		Keybro_GambrelRail rail;
		if (!s_HungCarcasses.Find(carcass, rail))
			return false;
		if (!rail || rail.IsRuined())
			return false;
		return true;
	}

	static bool CanHangEntity(EntityAI ent)
	{
		if (!ent || ent.IsRuined() || ent.IsSetForDeletion())
			return false;
		if (ent.IsInherited(AnimalBase) && !ent.IsAlive())
			return !ent.IsSkinned();
		if (ent.IsCorpse() && ent.GetType().IndexOf("Dead") == 0)
			return !ent.IsSkinned();
		return false;
	}

	bool HasHungCarcass()
	{
		return m_HasHung;
	}

	bool IsPlaced()
	{
		if (GetHierarchyParent())
			return false;
		return true;
	}

	EntityAI FindCarcassToHang(PlayerBase player)
	{
		if (player)
		{
			EntityAI hands = player.GetEntityInHands();
			if (CanHangEntity(hands) && !IsCarcassHung(hands))
				return hands;
		}

		array<Object> objects = new array<Object>;
		array<CargoBase> proxy = new array<CargoBase>;
		GetGame().GetObjectsAtPosition3D(GetPosition(), 3.5, objects, proxy);
		EntityAI best;
		float bestDist = 3.6;
		int i = 0;
		for (i = 0; i < objects.Count(); i++)
		{
			EntityAI ent = EntityAI.Cast(objects.Get(i));
			if (!CanHangEntity(ent) || IsCarcassHung(ent))
				continue;
			if (ent.GetHierarchyParent())
				continue;
			float dist = vector.Distance(GetPosition(), ent.GetPosition());
			if (dist < bestDist)
			{
				bestDist = dist;
				best = ent;
			}
		}
		return best;
	}

	void HangCarcass(EntityAI carcass)
	{
		if (!GetGame().IsServer())
			return;
		if (!IsPlaced() || IsRuined() || m_Hung)
			return;
		if (!CanHangEntity(carcass) || IsCarcassHung(carcass))
			return;

		PlayerBase holder = PlayerBase.Cast(carcass.GetHierarchyRootPlayer());
		if (holder)
			holder.ServerDropEntity(carcass);

		m_Hung = carcass;
		m_HasHung = true;
		m_RestorePending = false;
		RememberHungCarcass(carcass);
		if (!s_HungCarcasses)
			s_HungCarcasses = new map<EntityAI, ref Keybro_GambrelRail>;
		s_HungCarcasses.Set(carcass, this);
		carcass.DisableSimulation(true);
		PinCarcass();
		carcass.SetLifetimeMax(HANG_LIFETIME);
		carcass.SetLifetime(HANG_LIFETIME);
		SetSynchDirty();
	}

	void ReleaseCarcass()
	{
		if (!GetGame().IsServer())
			return;
		if (m_Hung)
		{
			m_Hung.DisableSimulation(false);
			vector dropPos = m_Hung.GetPosition();
			dropPos[1] = GetGame().SurfaceY(dropPos[0], dropPos[2]);
			m_Hung.SetPosition(dropPos);
			if (s_HungCarcasses)
				s_HungCarcasses.Remove(m_Hung);
		}
		m_Hung = null;
		m_HasHung = false;
		m_RestorePending = false;
		ClearHungIds();
		SetSynchDirty();
	}

	void PinCarcass()
	{
		if (!m_Hung)
			return;
		vector pos = GetPosition();
		vector dir = GetDirection();
		pos = pos + (dir * 0.15);
		pos[1] = pos[1] + 0.55;
		m_Hung.SetPosition(pos);
	}

	void ClearHungIds()
	{
		m_HungId1 = 0;
		m_HungId2 = 0;
		m_HungId3 = 0;
		m_HungId4 = 0;
		m_HungType = "";
		m_HungPos = "0 0 0";
	}

	void RememberHungCarcass(EntityAI carcass)
	{
		if (!carcass)
		{
			ClearHungIds();
			return;
		}
		carcass.GetPersistentID(m_HungId1, m_HungId2, m_HungId3, m_HungId4);
		m_HungType = carcass.GetType();
		m_HungPos = carcass.GetPosition();
	}

	bool HasSavedHungId()
	{
		if (m_HungId1 != 0 || m_HungId2 != 0 || m_HungId3 != 0 || m_HungId4 != 0)
			return true;
		return m_HungType != "";
	}

	EntityAI FindSavedCarcassNearby()
	{
		if (m_HungType == "")
			return null;
		array<Object> objects = new array<Object>;
		array<CargoBase> proxy = new array<CargoBase>;
		GetGame().GetObjectsAtPosition3D(m_HungPos, 2.5, objects, proxy);
		int i = 0;
		for (i = 0; i < objects.Count(); i++)
		{
			EntityAI ent = EntityAI.Cast(objects.Get(i));
			if (!ent || ent.GetType() != m_HungType)
				continue;
			if (!CanHangEntity(ent) || IsCarcassHung(ent))
				continue;
			if (ent.GetHierarchyParent())
				continue;
			return ent;
		}
		return null;
	}

	void TryRestoreHung()
	{
		if (!GetGame().IsServer() || !m_RestorePending)
			return;
		if (m_Hung)
		{
			m_RestorePending = false;
			return;
		}

		EntityAI carcass;
		if (m_HungId1 != 0 || m_HungId2 != 0 || m_HungId3 != 0 || m_HungId4 != 0)
			carcass = GetGame().GetEntityByPersitentID(m_HungId1, m_HungId2, m_HungId3, m_HungId4);
		if (!carcass)
			carcass = FindSavedCarcassNearby();
		if (carcass && CanHangEntity(carcass) && !IsCarcassHung(carcass))
		{
			HangCarcass(carcass);
			if (m_Hung)
			{
				m_RestorePending = false;
				return;
			}
		}

		m_RestoreTries = m_RestoreTries + 1;
		if (m_RestoreTries < 8)
			return;

		m_RestorePending = false;
		m_HasHung = false;
		ClearHungIds();
		SetSynchDirty();
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		if (m_Hung)
			RememberHungCarcass(m_Hung);
		ctx.Write(SAVE_VERSION);
		ctx.Write(m_HungId1);
		ctx.Write(m_HungId2);
		ctx.Write(m_HungId3);
		ctx.Write(m_HungId4);
		ctx.Write(m_HungType);
		ctx.Write(m_HungPos);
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
			if (!ctx.Read(m_HungId1))
				return false;
			if (!ctx.Read(m_HungId2))
				return false;
			if (!ctx.Read(m_HungId3))
				return false;
			if (!ctx.Read(m_HungId4))
				return false;
			if (!ctx.Read(m_HungType))
				return false;
			if (!ctx.Read(m_HungPos))
				return false;
			if (HasSavedHungId())
			{
				m_RestorePending = true;
				m_RestoreTries = 0;
				m_HasHung = true;
			}
		}
		return true;
	}

	override void EEOnAfterLoad()
	{
		super.EEOnAfterLoad();
		TryRestoreHung();
	}

	void TickHang()
	{
		if (!GetGame().IsServer())
			return;
		if (m_RestorePending)
		{
			TryRestoreHung();
			return;
		}
		if (!m_Hung)
		{
			if (m_HasHung)
			{
				m_HasHung = false;
				SetSynchDirty();
			}
			return;
		}
		if (m_Hung.IsSetForDeletion() || m_Hung.IsRuined() || m_Hung.IsSkinned() || !IsPlaced() || IsRuined())
		{
			ReleaseCarcass();
			return;
		}
		PinCarcass();
		m_Hung.SetLifetimeMax(HANG_LIFETIME);
		m_Hung.SetLifetime(HANG_LIFETIME);
	}
};

class Keybro_JaffleIron extends ItemBase
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionKeybroCookJaffle);
	}
};

class Keybro_JaffleUtil
{
	static bool IsBread(EntityAI item)
	{
		if (!item || item.IsRuined())
			return false;
		if (item.IsKindOf("Keybro_Bread"))
			return true;
		if (item.IsKindOf("SlicedBread"))
			return true;
		if (item.IsKindOf("Bread"))
			return true;
		return false;
	}

	static bool IsFilling(EntityAI item)
	{
		if (!item || item.IsRuined())
			return false;
		if (item.IsKindOf("Keybro_SpreadJar_Opened_Base"))
			return true;
		if (item.IsKindOf("Marmalade"))
			return true;
		if (item.IsKindOf("Tomato"))
			return true;
		if (item.IsKindOf("Keybro_Can_HellersBacon_Opened"))
			return true;
		if (item.IsKindOf("Keybro_Can_SealordTuna_Opened"))
			return true;
		if (item.IsKindOf("Keybro_Can_PamsSardines_Opened"))
			return true;
		if (item.IsKindOf("Keybro_Can_WattiesBeans_Opened"))
			return true;
		if (item.IsKindOf("TacticalBaconCan_Opened"))
			return true;
		if (item.IsKindOf("TunaCan_Opened"))
			return true;
		return false;
	}

	static bool IsHotCooker(Object obj)
	{
		if (!obj)
			return false;
		FireplaceBase fire = FireplaceBase.Cast(obj);
		if (fire && fire.IsBurning())
			return true;
		PortableGasStove stove = PortableGasStove.Cast(obj);
		if (stove && stove.GetCompEM() && stove.GetCompEM().IsWorking())
			return true;
		Keybro_GasBBQ_ColorBase bbq = Keybro_GasBBQ_ColorBase.Cast(obj);
		if (bbq && bbq.IsBurningGas())
			return true;
		return false;
	}

	static EntityAI FindInInventory(PlayerBase player, bool wantBread)
	{
		if (!player)
			return null;
		array<EntityAI> items = new array<EntityAI>;
		player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);
		int i = 0;
		for (i = 0; i < items.Count(); i++)
		{
			EntityAI item = items.Get(i);
			if (wantBread && IsBread(item))
				return item;
			if (!wantBread && IsFilling(item))
				return item;
		}
		return null;
	}

	static bool CanCook(PlayerBase player, ItemBase iron, Object cooker)
	{
		if (!player || !iron || iron.IsRuined() || !iron.IsKindOf("Keybro_JaffleIron"))
			return false;
		if (!IsHotCooker(cooker))
			return false;
		if (!FindInInventory(player, true))
			return false;
		if (!FindInInventory(player, false))
			return false;
		return GetGame().ConfigIsExisting("CfgVehicles Keybro_Jaffle");
	}

	static void ConsumeOne(EntityAI item, float quantity)
	{
		if (!item)
			return;
		ItemBase baseItem = ItemBase.Cast(item);
		if (baseItem && baseItem.HasQuantity() && baseItem.GetQuantity() > quantity)
		{
			baseItem.AddQuantity(-quantity);
			return;
		}
		GetGame().ObjectDelete(item);
	}

	static void CookJaffle(PlayerBase player)
	{
		if (!GetGame().IsServer() || !player)
			return;
		EntityAI bread = FindInInventory(player, true);
		EntityAI filling = FindInInventory(player, false);
		if (!bread || !filling)
			return;
		if (!GetGame().ConfigIsExisting("CfgVehicles Keybro_Jaffle"))
			return;

		GetGame().ObjectDelete(bread);
		ConsumeOne(filling, 25.0);

		EntityAI cooked = player.GetInventory().CreateInInventory("Keybro_Jaffle");
		if (!cooked)
			cooked = EntityAI.Cast(GetGame().CreateObjectEx("Keybro_Jaffle", player.GetPosition(), ECE_PLACE_ON_SURFACE));
	}
};
