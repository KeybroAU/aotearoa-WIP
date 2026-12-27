class Animal_KakapoDE extends Animal_GallusGallusDomesticusF_Brown
{
	protected ref Timer m_DeathTimer;
	protected ref Timer m_RoamTimer;
	protected ref Timer m_CarryTimer;
	protected ref Timer m_ClientSoundTimer;
	protected EffectSound m_KakapoSound;
	protected EffectSound m_RustleSound;
	protected vector m_DeathPos;
	protected vector m_DeathOri;
	protected vector m_ThreatOrigin;
	protected float m_TargetHeading;
	protected float m_FleeDistanceGoal;
	protected float m_StealCooldown;
        protected float m_WanderTimer;
	protected float m_ClientFrightCooldown;
	protected float m_ClientCallCooldown;
	protected bool m_IsFleeing;
	protected bool m_IsApproaching;
	protected bool m_HasStolenItem;
	protected ItemBase m_StolenItem;
        protected bool m_IsWandering;

	void Animal_KakapoDE()
	{
		RegisterNetSyncVariableBool("m_IsFleeing");
                RegisterNetSyncVariableBool("m_HasStolenItem");
	}

	override void EEInit()
	{
		super.EEInit();

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			m_TargetHeading = Math.RandomFloat(-180.0, 180.0);
			m_IsFleeing = false;
			m_IsApproaching = false;
			m_HasStolenItem = false;
			m_FleeDistanceGoal = 45.0;
			m_StealCooldown = 0.0;
                        m_WanderTimer = Math.RandomFloat(2.0, 5.0);
			m_IsWandering = false;

			m_RoamTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_RoamTimer.Run(0.25, this, "UpdateServerMovement", NULL, true);

			m_CarryTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_CarryTimer.Run(0.05, this, "UpdateCarriedItem", NULL, true);
		}

		if (!GetGame().IsDedicatedServer())
		{
			m_ClientFrightCooldown = 0;
			m_ClientCallCooldown = Math.RandomFloat(4.0, 10.0);

			m_ClientSoundTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_ClientSoundTimer.Run(0.5, this, "UpdateClientSounds", NULL, true);
		}
	}

	void ~Animal_KakapoDE()
	{
		if (m_DeathTimer)
		{
			m_DeathTimer.Stop();
		}
		if (m_RoamTimer)
		{
			m_RoamTimer.Stop();
		}
		if (m_CarryTimer)
		{
			m_CarryTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
		}
		if (m_KakapoSound)
		{
			m_KakapoSound.SoundStop();
		}
		if (m_RustleSound)
		{
			m_RustleSound.SoundStop();
		}
	}

	void TriggerKakapoFlee(vector threatPos, float fleeDistance)
	{
		if (!IsAlive())
		{
			return;
		}

		m_ThreatOrigin = threatPos;
		m_FleeDistanceGoal = fleeDistance;
		m_IsFleeing = true;
		m_IsApproaching = false;
		SetSynchDirty();

		vector awayDir = GetPosition() - threatPos;
		awayDir[1] = 0;
		if (awayDir.Length() < 0.01)
		{
			awayDir = Vector(Math.RandomFloat(-1.0, 1.0), 0, Math.RandomFloat(-1.0, 1.0));
		}
		awayDir.Normalize();
		m_TargetHeading = awayDir.VectorToAngles()[0];
	}

	void UpdateCarriedItem()
	{
		if (!m_HasStolenItem || !m_StolenItem)
		{
			return;
		}

		if (!IsAlive())
		{
			DropStolenItemOnGround(false);
			return;
		}

		vector fwd = GetDirection();
		fwd[1] = 0;
		fwd.Normalize();

		vector beakPos = GetPosition() + (fwd * 0.44) + "0 0.41 0";
		vector ori = GetOrientation();
		m_StolenItem.SetPosition(beakPos);
		m_StolenItem.SetOrientation(Vector(ori[0], 0, 0));
	}

	void DropStolenItemOnGround(bool ruinIfNotFood)
	{
		if (m_StolenItem)
		{
			vector dropPos = GetPosition();
			dropPos[1] = GetGame().SurfaceY(dropPos[0], dropPos[2]) + 0.05;

			if (ruinIfNotFood)
			{
				if (m_StolenItem.IsInherited(Edible_Base) && !m_StolenItem.IsInherited(Bottle_Base))
				{
					GetGame().ObjectDelete(m_StolenItem);
					m_StolenItem = null;
					m_HasStolenItem = false;
					SetSynchDirty();
					return;
				}
				else
				{
					m_StolenItem.SetHealth("", "", 0.0);
				}
			}

			m_StolenItem.SetPosition(dropPos);
			m_StolenItem.PlaceOnSurface();
			m_StolenItem.SetTakeable(true);
			m_StolenItem.Update();
		}

		m_StolenItem = null;
		m_HasStolenItem = false;
		SetSynchDirty();
	}

	protected ItemBase FindSmallItemOnPlayer(PlayerBase player)
	{
		if (!player || !player.GetInventory())
		{
			return null;
		}

		array<EntityAI> allItems = new array<EntityAI>();
		player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, allItems);

		array<ItemBase> validSmallItems = new array<ItemBase>();
		for (int i = 0; i < allItems.Count(); i++)
		{
			ItemBase item = ItemBase.Cast(allItems.Get(i));
			if (!item || item == player)
			{
				continue;
			}

			if (item.IsInherited(Clothing) || item.IsInherited(Weapon_Base) || item.IsInherited(Magazine))
			{
				continue;
			}

			if (item.GetInventory() && item.GetInventory().GetCargo() && item.GetInventory().GetCargo().GetItemCount() > 0)
			{
				continue;
			}

			int w, h;
			GetGame().GetInventoryItemSize(item, w, h);
			if (w * h <= 4 && w <= 2 && h <= 2)
			{
				validSmallItems.Insert(item);
			}
		}

		if (validSmallItems.Count() > 0)
		{
			return validSmallItems.GetRandomElement();
		}

		return null;
	}

	protected void TryStealFromPlayer(PlayerBase player)
	{
		if (m_HasStolenItem || !player)
		{
			return;
		}

		m_StealCooldown = 60.0;

		if (Math.RandomFloat01() > 0.50)
		{
			return;
		}

		ItemBase targetItem = FindSmallItemOnPlayer(player);
		if (!targetItem)
		{
			return;
		}

		vector fwd = GetDirection();
		fwd[1] = 0;
		fwd.Normalize();
		vector beakPos = GetPosition() + (fwd * 0.44) + "0 0.41 0";

		if (player.ServerDropEntity(targetItem))
		{
			m_StolenItem = targetItem;
			m_HasStolenItem = true;
                        SetSynchDirty();
			m_StolenItem.SetPosition(beakPos);
			TriggerKakapoFlee(player.GetPosition(), 60.0);
		}
	}

	void UpdateServerMovement()
	{
		if (!IsAlive())
		{
			return;
		}

		DayZAnimalInputController input = GetInputController();
		if (!input)
		{
			return;
		}

		if (m_StealCooldown > 0.0)
		{
			m_StealCooldown -= 0.25;
		}

		vector myPos = GetPosition();
		float closestDist = 9999.0;
		PlayerBase closestPlayer = null;

		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);

		for (int i = 0; i < players.Count(); i++)
		{
			PlayerBase player = PlayerBase.Cast(players.Get(i));
			if (player && player.IsAlive())
			{
				float dist = vector.Distance(myPos, player.GetPosition());
				if (dist < closestDist)
				{
					closestDist = dist;
					closestPlayer = player;
				}
			}
		}

		if (closestDist > 450.0)
		{
			if (m_HasStolenItem)
			{
				DropStolenItemOnGround(true);
			}
			GetGame().ObjectDelete(this);
			return;
		}

		if (!m_IsFleeing)
		{
			array<Object> nearbyThreats = new array<Object>();
			GetGame().GetObjectsAtPosition3D(myPos, 12.0, nearbyThreats, NULL);
			for (int t = 0; t < nearbyThreats.Count(); t++)
			{
				EntityAI threat = EntityAI.Cast(nearbyThreats.Get(t));
				if (threat && threat.IsAlive() && (threat.IsInherited(ZombieBase) || threat.IsKindOf("Animal_CanisLupus") || threat.IsKindOf("Animal_UrsusArctos")))
				{
					TriggerKakapoFlee(threat.GetPosition(), 45.0);
					break;
				}
			}
		}

		if (m_IsFleeing)
		{
			float distFromThreat = vector.Distance(myPos, m_ThreatOrigin);
			if (distFromThreat >= m_FleeDistanceGoal)
			{
				m_IsFleeing = false;
				SetSynchDirty();
				if (m_HasStolenItem)
				{
					DropStolenItemOnGround(true);
				}

				input.OverrideAlertLevel(true, false, 0, 0.0);
				input.OverrideTurnSpeed(false, 0.0);
				input.OverrideHeading(false, 0.0);
				input.OverrideMovementSpeed(true, 0.0);
				GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(ReleaseKakapoOverrides, 1000, false);
				return;
			}

			vector awayDir = myPos - m_ThreatOrigin;
			awayDir[1] = 0;
			if (awayDir.Length() > 0.01)
			{
				awayDir.Normalize();
				m_TargetHeading = awayDir.VectorToAngles()[0];
			}

			input.OverrideAlertLevel(true, false, 0, 0.0);
			input.OverrideTurnSpeed(true, 360.0);
			input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 3.0);
			return;
		        }
			if (closestPlayer && (closestDist <= 15.0 || (m_IsApproaching && closestDist <= 22.0)) && !m_HasStolenItem && m_StealCooldown <= 0.0)
			{
				m_IsApproaching = true;
				vector pPos = closestPlayer.GetPosition();

				if (closestDist <= 1.2)
				{
					TryStealFromPlayer(closestPlayer);
					return;
				}

				vector towardDir = pPos - myPos;
				towardDir[1] = 0;
				if (towardDir.Length() > 0.01)
				{
					towardDir.Normalize();
					m_TargetHeading = towardDir.VectorToAngles()[0];
				}

				input.OverrideAlertLevel(true, false, 0, 0.0);
				input.OverrideTurnSpeed(true, 360.0);
				input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
				input.OverrideMovementSpeed(true, 3.0);
			}

		   else
		{
			if (m_IsApproaching)
			{
				m_IsApproaching = false;
				m_WanderTimer = 0.0;
			}

			m_WanderTimer -= 0.25;
			if (m_WanderTimer <= 0.0)
			{
				m_IsWandering = !m_IsWandering;
				if (m_IsWandering)
				{
					m_WanderTimer = Math.RandomFloat(3.0, 6.0);
					m_TargetHeading = Math.NormalizeAngle(GetOrientation()[0] + Math.RandomFloat(-100.0, 100.0));
				}
				else
				{
					m_WanderTimer = Math.RandomFloat(3.0, 7.0);
				}
			}

			if (m_IsWandering)
			{
				input.OverrideAlertLevel(true, false, 0, 0.0);
				input.OverrideTurnSpeed(true, 120.0);
				input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
				input.OverrideMovementSpeed(true, 2.0);
			}
			else
			{
				input.OverrideAlertLevel(true, false, 0, 0.0);
				input.OverrideTurnSpeed(false, 0.0);
				input.OverrideHeading(false, 0.0);
				input.OverrideMovementSpeed(true, 0.0);
			}
		    }
		}

	void ReleaseKakapoOverrides()
	{
		if (!IsAlive())
		{
			return;
		}

		DayZAnimalInputController input = GetInputController();
		if (input && !m_IsFleeing && !m_IsApproaching)
		{
			input.OverrideAlertLevel(false, false, 0, 0.0);
			input.OverrideMovementSpeed(false, 0.0);
		}
	}
	void UpdateClientSounds()
	{
		if (!IsAlive())
		{
			return;
		}

		if (m_ClientFrightCooldown > 0)
		{
			m_ClientFrightCooldown -= 0.5;
		}
		if (m_ClientCallCooldown > 0)
		{
			m_ClientCallCooldown -= 0.5;
		}

		PlayerBase localPlayer = PlayerBase.Cast(GetGame().GetPlayer());
		if (!localPlayer)
		{
			return;
		}

		vector myPos = GetPosition();
		float dist = vector.Distance(myPos, localPlayer.GetPosition());
		if (dist > 170.0)
		{
			return;
		}
                if (m_HasStolenItem)
		{
			return;
		}
		vector vel = GetVelocity(this);
		float moveSpeed = vel.Length();
		if (m_IsFleeing && m_ClientFrightCooldown <= 0)
		{
			m_ClientFrightCooldown = 8.0;
			m_ClientCallCooldown = 12.0;

			if (m_KakapoSound && m_KakapoSound.IsSoundPlaying())
			{
				m_KakapoSound.SoundStop();
			}
			if (m_RustleSound && m_RustleSound.IsSoundPlaying())
			{
				m_RustleSound.SoundStop();
			}

			m_KakapoSound = SEffectManager.PlaySound("KakapoDE_Frightened_SoundSet", myPos);
			if (m_KakapoSound)
			{
				m_KakapoSound.SetSoundAutodestroy(true);
			}
			m_RustleSound = SEffectManager.PlaySound("KiwiDE_KiwiRustle_SoundSet", myPos);
			if (m_RustleSound)
			{
				m_RustleSound.SetSoundAutodestroy(true);
			}
			return;
		}

		if (m_ClientCallCooldown <= 0 && m_ClientFrightCooldown <= 0)
		{
			m_ClientCallCooldown = Math.RandomFloat(14.0, 26.0);
			if (m_KakapoSound && m_KakapoSound.IsSoundPlaying())
			{
				m_KakapoSound.SoundStop();
			}

			int pick = Math.RandomInt(0, 3);
			if (pick == 0)
			{
				m_KakapoSound = SEffectManager.PlaySound("KakapoDE_Boom_SoundSet", myPos);
			}
			else if (pick == 1)
			{
				m_KakapoSound = SEffectManager.PlaySound("KakapoDE_Call_SoundSet", myPos);
			}
			else
			{
				m_KakapoSound = SEffectManager.PlaySound("KakapoDE_Chirp_SoundSet", myPos);
			}
			if (m_KakapoSound)
			{
				m_KakapoSound.SetSoundAutodestroy(true);
			}
		}
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			if (m_HasStolenItem)
			{
				DropStolenItemOnGround(false);
			}

			if (source)
			{
			TriggerKakapoFlee(source.GetPosition(), 45.0);
			  }
		   }
			if (!GetGame().IsDedicatedServer() && m_ClientFrightCooldown <= 0)
			{
				m_ClientFrightCooldown = 8.0;
				if (m_KakapoSound && m_KakapoSound.IsSoundPlaying())
				{
					m_KakapoSound.SoundStop();
				}
				m_KakapoSound = SEffectManager.PlaySound("KakapoDE_Frightened_SoundSet", GetPosition());
				if (m_KakapoSound)
				{
					m_KakapoSound.SetSoundAutodestroy(true);
				}
			}
		}

	override void EEKilled(Object killer)
   {
		if (m_KakapoSound)
		{
			m_KakapoSound.SoundStop();
		}
		if (m_RustleSound)
		{
			m_RustleSound.SoundStop();
		}
		if (m_RoamTimer)
		{
			m_RoamTimer.Stop();
		}
		if (m_CarryTimer)
		{
			m_CarryTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
		}

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			if (m_HasStolenItem)
			{
				DropStolenItemOnGround(false);
			}
		}

		m_DeathPos = GetPosition();
		m_DeathOri = GetOrientation();

		super.EEKilled(killer);

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			if (!m_DeathTimer)
			{
				m_DeathTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			}
			m_DeathTimer.Run(0.1, this, "SpawnDeadKakapoCorpse", NULL, false);
		}
	}

	void SpawnDeadKakapoCorpse()
	{
		Object deadKakapo = GetGame().CreateObjectEx("DeadKakapo_DE", m_DeathPos, ECE_PLACE_ON_SURFACE);
		if (deadKakapo)
		{
			vector pos = deadKakapo.GetPosition();
			pos[1] = GetGame().SurfaceY(pos[0], pos[2]) + 0.05;
			deadKakapo.SetPosition(pos);
			deadKakapo.SetOrientation(Vector(m_DeathOri[0], 0, 85));
		}

		GetGame().ObjectDelete(this);
	}
}

class DeadKakapo_DE extends DeadChicken_Brown
{
	protected ref Timer m_LayTimer;

	override void EEInit()
	{
		super.EEInit();
		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			m_LayTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_LayTimer.Run(0.05, this, "LayOnSide", NULL, false);
		}
	}

	void ~DeadKakapo_DE()
	{
		if (m_LayTimer)
		{
			m_LayTimer.Stop();
		}
	}

	void LayOnSide()
	{
		vector pos = GetPosition();
		pos[1] = GetGame().SurfaceY(pos[0], pos[2]) + 0.05;
		SetPosition(pos);
		vector ori = GetOrientation();
		SetOrientation(Vector(ori[0], 0, 85));
	}

	override void EEDelete(EntityAI parent)
	{
		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			vector dropPos = GetPosition();
			GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(SwapSkinnedDrops, 50, false, dropPos);
		}
		super.EEDelete(parent);
	}

	static void SwapSkinnedDrops(vector dropPos)
	{
		array<Object> nearby = new array<Object>;
		GetGame().GetObjectsAtPosition3D(dropPos, 2.5, nearby, NULL);

		for (int i = 0; i < nearby.Count(); i++)
		{
			Object obj = nearby.Get(i);
			if (obj)
			{
				string typeName = obj.GetType();
				if (typeName == "ChickenBreastMeat" || typeName == "ChickenFeather" || typeName == "SmallGuts" || typeName == "Guts")
				{
					GetGame().ObjectDelete(obj);
				}
			}
		}

		GetGame().CreateObjectEx("KakapoBreastMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("KakapoBreastMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("KakapoLegMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("KakapoLegMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("Bone", dropPos, ECE_PLACE_ON_SURFACE);
		ItemBase feathers = ItemBase.Cast(GetGame().CreateObjectEx("KakapoFeather", dropPos, ECE_PLACE_ON_SURFACE));
		if (feathers)
		{
			feathers.SetQuantity(10);
		}
	}
}

modded class Weapon_Base
{
	override void EEFired(int muzzleType, int mode, string ammoType)
	{
		super.EEFired(muzzleType, mode, ammoType);

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			vector shotPos = GetPosition();
			array<Object> nearbyKakapos = new array<Object>();
			GetGame().GetObjectsAtPosition3D(shotPos, 90.0, nearbyKakapos, NULL);

			for (int i = 0; i < nearbyKakapos.Count(); i++)
			{
				Animal_KakapoDE kakapo = Animal_KakapoDE.Cast(nearbyKakapos.Get(i));
				if (kakapo && kakapo.IsAlive())
				{
					kakapo.DropStolenItemOnGround(false);
					kakapo.TriggerKakapoFlee(shotPos, 45.0);
				}
			}

			bool hasSuppressor = false;
			if (GetInventory())
			{
				for (int a = 0; a < GetInventory().AttachmentCount(); a++)
				{
					EntityAI att = GetInventory().GetAttachmentFromIndex(a);
					if (att && att.IsInherited(ItemSuppressor))
					{
						hasSuppressor = true;
						break;
					}
				}
			}

			if (!hasSuppressor)
			{
				PlayerBase shooter = PlayerBase.Cast(GetHierarchyRootPlayer());
				if (shooter && shooter.IsAlive())
				{
					array<Object> nearbyMoas = new array<Object>();
					GetGame().GetObjectsAtPosition3D(shotPos, 400.0, nearbyMoas, NULL);
					for (int m = 0; m < nearbyMoas.Count(); m++)
					{
						Animal_MoaDE moa = Animal_MoaDE.Cast(nearbyMoas.Get(m));
						if (moa && moa.IsAlive())
						{
							moa.TriggerMoaAggro(shooter, true);
						}
					}
				}
			}
		}
	}
}
