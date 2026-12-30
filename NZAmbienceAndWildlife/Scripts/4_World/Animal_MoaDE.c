class Animal_MoaDE extends ZombieMaleBase
{
	protected ref Timer m_BrainTimer;
	protected ref Timer m_ClientSoundTimer;
	protected EffectSound m_MoaSound;
	protected vector m_HomePos;
	protected vector m_FleeOrigin;
	protected EntityAI m_AggroTarget;
	protected float m_TargetHeading;
	protected float m_WanderTimer;
	protected float m_AttackCooldown;
	protected float m_ReaggroCooldown;
	protected float m_ClientHissCooldown;
	protected float m_ClientCallCooldown;
	protected bool m_IsAggro;
	protected bool m_IsFleeing;
	protected bool m_IsReturningHome;
	protected bool m_IsWandering;
	protected vector m_LastDeathPos;

	void Animal_MoaDE()
	{
		RegisterNetSyncVariableBool("m_IsAggro");
		RegisterNetSyncVariableBool("m_IsFleeing");
	}

	override void EEInit()
	{
		super.EEInit();

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			NZWildlifeGunshots.s_Moas.Insert(this);
			m_HomePos = GetPosition();
			m_TargetHeading = Math.RandomFloat(-180.0, 180.0);
			m_WanderTimer = Math.RandomFloat(2.0, 6.0);
			m_AttackCooldown = 0.0;
			m_ReaggroCooldown = 0.0;
			m_IsAggro = false;
			m_IsFleeing = false;
			m_IsReturningHome = false;
			m_IsWandering = false;

			m_BrainTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_BrainTimer.Run(0.50, this, "UpdateMoaServerAI", NULL, true);
		}

		if (!GetGame().IsDedicatedServer())
		{
			m_ClientHissCooldown = 0.0;
			m_ClientCallCooldown = Math.RandomFloat(8.0, 45.0);

			m_ClientSoundTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_ClientSoundTimer.Run(0.50, this, "UpdateMoaClientSounds", NULL, true);
		}
	}

	void ~Animal_MoaDE()
	{
		if (NZWildlifeGunshots.s_Moas)
		{
			NZWildlifeGunshots.s_Moas.RemoveItem(this);
		}
		if (m_BrainTimer)
		{
			m_BrainTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
		}
		if (m_MoaSound)
		{
			m_MoaSound.SoundStop();
		}
	}

	override bool CanBeSkinned()
	{
		return !IsAlive();
	}

	protected bool IsValidMoaThreat(EntityAI ent)
	{
		if (!ent || ent == this || !ent.IsAlive())
		{
			return false;
		}
		if (ent.IsKindOf("Animal_MoaDE"))
		{
			return false;
		}
		if (ent.IsKindOf("PlayerBase") || ent.IsKindOf("SurvivorBase") || ent.IsKindOf("ZombieBase"))
		{
			return true;
		}
		if (ent.IsKindOf("Animal_UrsusArctos") || ent.IsKindOf("Animal_CanisLupus") || ent.IsKindOf("Animal_CervusElaphus") || ent.IsKindOf("Animal_CervusElaphusF") || ent.IsKindOf("Animal_CapreolusCapreolus") || ent.IsKindOf("Animal_CapreolusCapreolusF") || ent.IsKindOf("Animal_SusScrofa") || ent.IsKindOf("Animal_SusDomesticus") || ent.IsKindOf("Animal_BosTaurus") || ent.IsKindOf("Animal_BosTaurusF") || ent.IsKindOf("Animal_OvisAries") || ent.IsKindOf("Animal_OvisAriesF") || ent.IsKindOf("Animal_CapraHircus") || ent.IsKindOf("Animal_TahrDE") || ent.IsKindOf("Animal_KunekuneDE_Base"))
		{
			return true;
		}
		return false;
	}

	protected EntityAI FindClosestMoaThreat(vector centerPos, float radius)
	{
		array<Object> nearbyObjs = new array<Object>();
		GetGame().GetObjectsAtPosition3D(centerPos, radius, nearbyObjs, NULL);

		EntityAI bestThreat = null;
		float bestDist = radius + 1.0;

		for (int i = 0; i < nearbyObjs.Count(); i++)
		{
			EntityAI cand = EntityAI.Cast(nearbyObjs.Get(i));
			if (IsValidMoaThreat(cand))
			{
				float d = vector.Distance(centerPos, cand.GetPosition());
				if (d < bestDist)
				{
					bestDist = d;
					bestThreat = cand;
				}
			}
		}

		return bestThreat;
	}

	void TriggerMoaAggro(EntityAI target, bool alertPartner)
	{
		if (!IsAlive() || m_IsFleeing || m_IsReturningHome || m_ReaggroCooldown > 0.0)
		{
			return;
		}
		if (!IsValidMoaThreat(target))
		{
			return;
		}

		m_AggroTarget = target;
		m_IsAggro = true;
		SetSynchDirty();

		if (alertPartner)
		{
			for (int i = 0; i < NZWildlifeGunshots.s_Moas.Count(); i++)
			{
				Animal_MoaDE mate = NZWildlifeGunshots.s_Moas.Get(i);
				if (mate && mate != this && mate.IsAlive() && vector.Distance(GetPosition(), mate.GetPosition()) <= 60.0)
				{
					mate.TriggerMoaAggro(target, false);
				}
			}
		}
	}

	void TriggerMoaLowHealthFlee(vector threatPos)
	{
		if (!IsAlive() || m_IsFleeing)
		{
			return;
		}

		m_FleeOrigin = threatPos;
		m_IsFleeing = true;
		m_IsAggro = false;
		m_IsReturningHome = false;
		m_AggroTarget = null;
		SetSynchDirty();
	}

	void UpdateMoaServerAI()
	{
		if (!IsAlive())
		{
			return;
		}

		vector myPos = GetPosition();
		float maxHp = GetMaxHealth("", "");
		float curHp = GetHealth("", "");
		if (maxHp > 0 && (curHp / maxHp) < 0.10 && !m_IsFleeing)
		{
			vector threatPos = myPos;
			if (m_AggroTarget)
			{
				threatPos = m_AggroTarget.GetPosition();
			}
			TriggerMoaLowHealthFlee(threatPos);
		}

		float closestPlayerDist = 9999.0;
		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);

		for (int i = 0; i < players.Count(); i++)
		{
			PlayerBase p = PlayerBase.Cast(players.Get(i));
			if (p && p.IsAlive())
			{
				float d = vector.Distance(myPos, p.GetPosition());
				if (d < closestPlayerDist)
				{
					closestPlayerDist = d;
				}
			}
		}

		if (closestPlayerDist > 800.0)
		{
			GetGame().ObjectDelete(this);
			return;
		}

		DayZInfectedInputController input = GetInputController();
		if (!input)
		{
			return;
		}

		if (m_AttackCooldown > 0.0)
		{
			m_AttackCooldown -= 0.50;
		}
		if (m_ReaggroCooldown > 0.0)
		{
			m_ReaggroCooldown -= 0.50;
		}

		if (m_IsFleeing)
		{
			float fledDist = vector.Distance(myPos, m_FleeOrigin);
			if (fledDist >= 500.0)
			{
				m_IsFleeing = false;
				m_HomePos = myPos;
				SetSynchDirty();
				input.OverrideMovementSpeed(true, 0.0);
				return;
			}

			vector away = myPos - m_FleeOrigin;
			away[1] = 0;
			if (away.Length() < 0.01)
			{
				away = Vector(Math.RandomFloat(-1.0, 1.0), 0, Math.RandomFloat(-1.0, 1.0));
			}
			away.Normalize();
			float fleeYaw = away.VectorToAngles()[0];

			input.OverrideTurnSpeed(true, 360.0);
			input.OverrideHeading(true, fleeYaw * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 3.0);
			return;
		}

		if (m_IsReturningHome)
		{
			float distHome = vector.Distance(myPos, m_HomePos);
			if (distHome <= 25.0)
			{
				m_IsReturningHome = false;
				input.OverrideMovementSpeed(true, 0.0);
				return;
			}

			vector toHome = m_HomePos - myPos;
			toHome[1] = 0;
			toHome.Normalize();
			float homeYaw = toHome.VectorToAngles()[0];

			input.OverrideTurnSpeed(true, 360.0);
			input.OverrideHeading(true, homeYaw * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 2.5);
			return;
		}

		if (!m_IsAggro && m_ReaggroCooldown <= 0.0 && closestPlayerDist <= 140.0)
		{
			EntityAI intruder = FindClosestMoaThreat(myPos, 35.0);
			if (intruder)
			{
				TriggerMoaAggro(intruder, true);
			}
		}

		if (m_IsAggro)
		{
			UpdateNearbyPredatorsAndZombiesFightBack(myPos);

			float distFromTerritory = vector.Distance(myPos, m_HomePos);
			if (!m_AggroTarget || !m_AggroTarget.IsAlive() || distFromTerritory > 300.0 || vector.Distance(myPos, m_AggroTarget.GetPosition()) > 350.0)
			{
				m_IsAggro = false;
				m_AggroTarget = null;
				m_ReaggroCooldown = 20.0;
				SetSynchDirty();

				if (distFromTerritory > 80.0)
				{
					m_IsReturningHome = true;
				}
				else
				{
					input.OverrideMovementSpeed(true, 0.0);
				}
				return;
			}

			EntityAI closerThreat = FindClosestMoaThreat(myPos, 35.0);
			if (closerThreat && closerThreat != m_AggroTarget)
			{
				float curDist = vector.Distance(myPos, m_AggroTarget.GetPosition());
				float newDist = vector.Distance(myPos, closerThreat.GetPosition());
				if (newDist + 3.0 < curDist)
				{
					m_AggroTarget = closerThreat;
				}
			}

			vector targetPos = m_AggroTarget.GetPosition();
			float distToTarget = vector.Distance(myPos, targetPos);
			vector toTarget = targetPos - myPos;
			toTarget[1] = 0;
			if (toTarget.Length() > 0.01)
			{
				toTarget.Normalize();
			}
			float chaseYaw = toTarget.VectorToAngles()[0];

			input.OverrideTurnSpeed(true, 360.0);
			input.OverrideHeading(true, chaseYaw * Math.DEG2RAD);

			if (distToTarget <= 2.6)
			{
				input.OverrideMovementSpeed(true, 0.0);
				if (m_AttackCooldown <= 0.0)
				{
					m_AttackCooldown = 1.6;
					StartCommand_Attack(m_AggroTarget, 0, 1.0);
					if (!m_AggroTarget.IsKindOf("PlayerBase"))
					{
						GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(this.ApplyMoaNonPlayerMeleeHit, 450, false, m_AggroTarget);
					}
				}
			}
			else
			{
				input.OverrideMovementSpeed(true, 3.0);
			}
			return;
		}
		m_WanderTimer -= 0.50;
		if (m_WanderTimer <= 0.0)
		{
			m_IsWandering = !m_IsWandering;
			if (m_IsWandering)
			{
				m_WanderTimer = Math.RandomFloat(4.0, 9.0);
				float distFromHome = vector.Distance(myPos, m_HomePos);
				if (distFromHome > 180.0)
				{
					vector backHome = m_HomePos - myPos;
					backHome[1] = 0;
					backHome.Normalize();
					m_TargetHeading = backHome.VectorToAngles()[0];
				}
				else
				{
					m_TargetHeading = Math.NormalizeAngle(GetOrientation()[0] + Math.RandomFloat(-110.0, 110.0));
				}
			}
			else
			{
				m_WanderTimer = Math.RandomFloat(4.0, 8.0);
			}
		}

		if (m_IsWandering)
		{
			input.OverrideTurnSpeed(true, 120.0);
			input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 1.0);
		}
		else
		{
			input.OverrideTurnSpeed(false, 0.0);
			input.OverrideHeading(false, 0.0);
			input.OverrideMovementSpeed(true, 0.0);
		}
	}

	void UpdateMoaClientSounds()
	{
		if (!IsAlive())
		{
			return;
		}

		if (m_ClientHissCooldown > 0.0)
		{
			m_ClientHissCooldown -= 0.50;
		}
		if (m_ClientCallCooldown > 0.0)
		{
			m_ClientCallCooldown -= 0.50;
		}

		PlayerBase localPlayer = PlayerBase.Cast(GetGame().GetPlayer());
		if (!localPlayer)
		{
			return;
		}

		vector myPos = GetPosition();
		float dist = vector.Distance(myPos, localPlayer.GetPosition());
		if (dist > 700.0)
		{
			return;
		}

		if ((m_IsAggro || m_IsFleeing) && m_ClientHissCooldown <= 0.0)
		{
			m_ClientHissCooldown = 9.0;
			m_ClientCallCooldown = Math.RandomFloat(25.0, 45.0);

			if (m_MoaSound && m_MoaSound.IsSoundPlaying())
			{
				m_MoaSound.SoundStop();
			}

			m_MoaSound = SEffectManager.PlaySound("MoaDE_Hiss_SoundSet", myPos);
			if (m_MoaSound)
			{
				m_MoaSound.SetSoundAutodestroy(true);
			}
			return;
		}

		if (!m_IsAggro && !m_IsFleeing && m_ClientCallCooldown <= 0.0)
		{
			m_ClientCallCooldown = Math.RandomFloat(32.0, 55.0);

			if (Math.RandomFloat01() > 0.55)
			{
				return;
			}

			if (m_MoaSound && m_MoaSound.IsSoundPlaying())
			{
				m_MoaSound.SoundStop();
			}

			string callSet = "MoaDE_Call1_SoundSet";
			if (Math.RandomInt(0, 2) == 1)
			{
				callSet = "MoaDE_Call2_SoundSet";
			}

			m_MoaSound = SEffectManager.PlaySound(callSet, myPos);
			if (m_MoaSound)
			{
				m_MoaSound.SetSoundAutodestroy(true);
			}
		}
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

		if (IsAlive())
		{
			if (GetGame().IsServer() || !GetGame().IsMultiplayer())
			{
				EntityAI attacker = source;
				if (source && source.GetHierarchyRootPlayer())
				{
					attacker = source.GetHierarchyRootPlayer();
				}

				float maxHp = GetMaxHealth("", "");
				float curHp = GetHealth("", "");
				if (maxHp > 0 && (curHp / maxHp) < 0.10)
				{
					vector threatPos = GetPosition();
					if (attacker)
					{
						threatPos = attacker.GetPosition();
					}
					TriggerMoaLowHealthFlee(threatPos);
				}
				else if (attacker)
				{
					m_IsReturningHome = false;
					m_ReaggroCooldown = 0.0;
					TriggerMoaAggro(attacker, true);
				}
			}

			if (!GetGame().IsDedicatedServer() && m_ClientHissCooldown <= 0.0)
			{
				m_ClientHissCooldown = 9.0;
				if (m_MoaSound && m_MoaSound.IsSoundPlaying())
				{
					m_MoaSound.SoundStop();
				}
				m_MoaSound = SEffectManager.PlaySound("MoaDE_Hiss_SoundSet", GetPosition());
				if (m_MoaSound)
				{
					m_MoaSound.SetSoundAutodestroy(true);
				}
			}
		}
	}

	void UpdateNearbyPredatorsAndZombiesFightBack(vector myPos)
	{
		array<Object> nearby = new array<Object>();
		GetGame().GetObjectsAtPosition3D(myPos, 35.0, nearby, NULL);

		for (int i = 0; i < nearby.Count(); i++)
		{
			EntityAI ent = EntityAI.Cast(nearby.Get(i));
			if (!ent || ent == this || !ent.IsAlive() || ent.IsKindOf("Animal_MoaDE"))
			{
				continue;
			}

			vector entPos = ent.GetPosition();
			float dist = vector.Distance(entPos, myPos);
			vector toMoa = myPos - entPos;
			toMoa[1] = 0;
			if (toMoa.Length() > 0.01)
			{
				toMoa.Normalize();
			}
			float yawToMoa = toMoa.VectorToAngles()[0];

			if (ent.IsKindOf("Animal_CanisLupus") || ent.IsKindOf("Animal_UrsusArctos"))
			{
				DayZAnimal animal = DayZAnimal.Cast(ent);
				if (animal && animal.GetInputController())
				{
					DayZAnimalInputController aInput = animal.GetInputController();
					aInput.OverrideAlertLevel(true, true, 3, 1.0);
					aInput.OverrideTurnSpeed(true, 360.0);
					aInput.OverrideHeading(true, yawToMoa * Math.DEG2RAD);

					if (dist <= 2.6)
					{
						aInput.OverrideMovementSpeed(true, 0.0);
						if (Math.RandomFloat01() < 0.35)
						{
							string predAmmo = "MeleeWolf";
							if (ent.IsKindOf("Animal_UrsusArctos"))
							{
								predAmmo = "MeleeBear";
							}
							this.ProcessDirectDamage(DT_CLOSE_COMBAT, ent, "", predAmmo, "0 0 0", 1.0);
						}
					}
					else
					{
						aInput.OverrideMovementSpeed(true, 3.0);
					}
				}
			}
			else if (ent.IsKindOf("ZombieBase"))
			{
				ZombieBase zmb = ZombieBase.Cast(ent);
				if (zmb && zmb.GetInputController())
				{
					DayZInfectedInputController zInput = zmb.GetInputController();
					zInput.OverrideTurnSpeed(true, 360.0);
					zInput.OverrideHeading(true, yawToMoa * Math.DEG2RAD);

					if (dist <= 2.3)
					{
						zInput.OverrideMovementSpeed(true, 0.0);
						if (Math.RandomFloat01() < 0.35)
						{
							zmb.StartCommand_Attack(this, 0, 1.0);
							this.ProcessDirectDamage(DT_CLOSE_COMBAT, ent, "", "MeleeZombie", "0 0 0", 1.0);
						}
					}
					else
					{
						zInput.OverrideMovementSpeed(true, 3.0);
					}
				}
			}
		}
	}

	void ApplyMoaNonPlayerMeleeHit(EntityAI target)
	{
		if (!IsAlive() || !target || !target.IsAlive())
		{
			return;
		}
		if (vector.Distance(GetPosition(), target.GetPosition()) <= 3.2)
		{
			target.AddHealth("", "", -45.0);
		}
	}

	override void EEKilled(Object killer)
	{
		if (m_MoaSound)
		{
			m_MoaSound.SoundStop();
		}
		if (m_BrainTimer)
		{
			m_BrainTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
		}

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			m_LastDeathPos = GetPosition();
			GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(WatchMoaCarcassSkinned, 1000, true, this);
		}

		super.EEKilled(killer);
	}

	static void WatchMoaCarcassSkinned(Animal_MoaDE moa)
	{
		if (moa)
		{
			moa.m_LastDeathPos = moa.GetPosition();
			return;
		}

		GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).Remove(WatchMoaCarcassSkinned);

		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);
		for (int i = 0; i < players.Count(); i++)
		{
			PlayerBase p = PlayerBase.Cast(players.Get(i));
			if (p && p.IsAlive())
			{
				SpawnMoaMeatStatic(p.GetPosition());
				break;
			}
		}
	}

	static void SpawnMoaMeatStatic(vector dropPos)
	{
		for (int i = 0; i < 16; i++)
		{
			vector offset = Vector(Math.RandomFloat(-0.45, 0.45), 0.05, Math.RandomFloat(-0.45, 0.45));
			ItemBase steak = ItemBase.Cast(GetGame().CreateObjectEx("MoaSteakMeat", dropPos + offset, ECE_PLACE_ON_SURFACE));
			if (steak)
			{
				steak.SetQuantityNormalized(Math.RandomFloat(0.75, 1.0));
			}
		}
	}
}
