class Animal_KororaDE extends Animal_GallusGallusDomesticus
{
	protected ref Timer m_DeathTimer;
	protected ref Timer m_RoamTimer;
	protected ref Timer m_WaterGlideTimer;
	protected ref Timer m_ClientSoundTimer;
	protected EffectSound m_KororaSound;
	protected EffectSound m_RustleSound;
	protected vector m_DeathPos;
	protected vector m_DeathOri;
	protected vector m_SeaTargetPos;
	protected float m_TargetHeading;
	protected float m_WanderTimer;
	protected float m_MaxHeight;	// how far up from the water it wanders
	protected float m_ClientFrightCooldown;
	protected float m_ClientCallCooldown;
	protected bool m_IsFleeingToSea;
	protected bool m_IsInWaterGlide;
	protected bool m_IsWandering;
	protected bool m_IsApproachingFish;
	protected bool m_PlayRewardCall;
	protected ItemBase m_TargetFish;

	void Animal_KororaDE()
	{
		RegisterNetSyncVariableBool("m_IsFleeingToSea");
		RegisterNetSyncVariableBool("m_PlayRewardCall");
	}

	override void EEInit()
	{
		super.EEInit();

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			m_TargetHeading = Math.RandomFloat(-180.0, 180.0);
			m_IsFleeingToSea = false;
			m_IsInWaterGlide = false;
			m_IsWandering = false;
			m_IsApproachingFish = false;
			m_PlayRewardCall = false;
			m_WanderTimer = Math.RandomFloat(2.0, 5.0);

			m_RoamTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_RoamTimer.Run(0.50, this, "UpdateServerMovement", NULL, true);
		}

		if (!GetGame().IsDedicatedServer())
		{
			m_ClientFrightCooldown = 0;
			m_ClientCallCooldown = Math.RandomFloat(6.0, 45.0);

			m_ClientSoundTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_ClientSoundTimer.Run(0.5, this, "UpdateClientSounds", NULL, true);
		}
	}

	void ~Animal_KororaDE()
	{
		if (m_DeathTimer)
		{
			m_DeathTimer.Stop();
		}
		if (m_RoamTimer)
		{
			m_RoamTimer.Stop();
		}
		if (m_WaterGlideTimer)
		{
			m_WaterGlideTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
		}
		if (m_KororaSound)
		{
			m_KororaSound.SoundStop();
		}
		if (m_RustleSound)
		{
			m_RustleSound.SoundStop();
		}
	}

	protected vector FindNearestOceanWaypoint(vector startPos)
	{
		float bestDist = 99999.0;
		vector bestTarget = startPos + Vector(Math.RandomFloat(-25.0, 25.0), 0, Math.RandomFloat(-25.0, 25.0));

		for (int a = 0; a < 24; a++)
		{
			float angle = (Math.PI2 / 24.0) * a;
			float dirX = Math.Cos(angle);
			float dirZ = Math.Sin(angle);

			for (float d = 4.0; d <= 160.0; d += 4.0)
			{
				float sx = startPos[0] + dirX * d;
				float sz = startPos[2] + dirZ * d;
				if (NZWildlifePlaces.IsWater(sx, sz))
				{
					if (d < bestDist)
					{
						bestDist = d;
						float deepX = sx + dirX * 9.0;
						float deepZ = sz + dirZ * 9.0;
						float deepY = GetGame().SurfaceY(deepX, deepZ);
						bestTarget = Vector(deepX, deepY, deepZ);
					}
					break;
				}
			}
		}

		return bestTarget;
	}

	void TriggerKororaSeaFlee(bool alertGroup)
	{
		if (!IsAlive() || m_IsFleeingToSea)
		{
			return;
		}

		vector myPos = GetPosition();
		m_SeaTargetPos = FindNearestOceanWaypoint(myPos);
		m_IsFleeingToSea = true;
		m_IsInWaterGlide = false;
		m_IsApproachingFish = false;
		m_TargetFish = null;
		SetSynchDirty();

		if (alertGroup)
		{
			array<Object> nearbyBirds = new array<Object>();
			GetGame().GetObjectsAtPosition3D(myPos, 15.0, nearbyBirds, NULL);
			for (int i = 0; i < nearbyBirds.Count(); i++)
			{
				Animal_KororaDE mate = Animal_KororaDE.Cast(nearbyBirds.Get(i));
				if (mate && mate != this && mate.IsAlive())
				{
					mate.TriggerKororaSeaFlee(false);
				}
			}
		}
	}

         void UpdateWaterGlideStep()
	{
		if (!IsAlive() || !m_IsInWaterGlide)
		{
			if (m_WaterGlideTimer)
			{
				m_WaterGlideTimer.Stop();
			}
			return;
		}

		DayZAnimalInputController input = GetInputController();
		if (input)
		{
			input.OverrideAlertLevel(true, false, 0, 0.0);
			input.OverrideTurnSpeed(false, 0.0);
			input.OverrideHeading(false, 0.0);
			input.OverrideMovementSpeed(true, 0.0);
		}

		vector myPos = GetPosition();
		vector toSea = m_SeaTargetPos - myPos;
		toSea[1] = 0;
		float distToTarget = toSea.Length();

		if (distToTarget <= 0.8)
		{
			if (m_WaterGlideTimer)
			{
				m_WaterGlideTimer.Stop();
			}
			GetGame().ObjectDelete(this);
			return;
		}

		toSea.Normalize();
		float seaYaw = toSea.VectorToAngles()[0];

		vector nextPos = myPos + (toSea * 0.18);
		nextPos[1] = GetGame().SurfaceY(nextPos[0], nextPos[2]);
		SetPosition(nextPos);
		SetOrientation(Vector(seaYaw, 0, 0));
	}

	protected bool IsValidFishOffering(ItemBase item)
	{
		if (!item || !item.IsAlive())
		{
			return false;
		}
		if (item.GetHierarchyRootPlayer() != null)
		{
			return false;
		}

		string typeName = item.GetType();
		typeName.ToLower();

		if (typeName.Contains("mackerel") || typeName.Contains("carp") || typeName.Contains("sardines") || typeName.Contains("bitterlings") || typeName.Contains("fish"))
		{
			if (typeName.Contains("can") && !typeName.Contains("opened"))
			{
				return false;
			}
			return true;
		}

		return false;
	}

	protected ItemBase FindNearbyFishOffering(vector myPos)
	{
		array<Object> nearbyObjs = new array<Object>();
		GetGame().GetObjectsAtPosition3D(myPos, 20.0, nearbyObjs, NULL);

		ItemBase bestFish = null;
		float bestDist = 999.0;

		for (int i = 0; i < nearbyObjs.Count(); i++)
		{
			ItemBase item = ItemBase.Cast(nearbyObjs.Get(i));
			if (IsValidFishOffering(item))
			{
				float dist = vector.Distance(myPos, item.GetPosition());
				if (dist < bestDist)
				{
					bestDist = dist;
					bestFish = item;
				}
			}
		}

		return bestFish;
	}

	protected void ConsumeFishAndSpawnGift(ItemBase fish)
	{
		if (!fish)
		{
			return;
		}

		vector dropPos = fish.GetPosition();
		dropPos[1] = GetGame().SurfaceY(dropPos[0], dropPos[2]) + 0.03;

		GetGame().ObjectDelete(fish);

		string giftType = "SmallStone";
		int pick = Math.RandomInt(0, 3);
		if (pick == 1)
		{
			giftType = "BoneHook";
		}
		else if (pick == 2)
		{
			giftType = "Hook";
		}

		ItemBase gift = ItemBase.Cast(GetGame().CreateObjectEx(giftType, dropPos, ECE_PLACE_ON_SURFACE));
		if (gift)
		{
			gift.PlaceOnSurface();
			gift.Update();
		}

		m_PlayRewardCall = true;
		SetSynchDirty();
		GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(ResetRewardCallFlag, 1500, false);
	}

	void ResetRewardCallFlag()
	{
		m_PlayRewardCall = false;
		SetSynchDirty();
	}

	void UpdateServerMovement()
	{
		if (!IsAlive() || m_IsInWaterGlide)
		{
			return;
		}

		DayZAnimalInputController input = GetInputController();
		if (!input)
		{
			return;
		}

		vector myPos = GetPosition();
		if (m_MaxHeight == 0)
		{
			// By a lake the shore can be hundreds of metres up, so go by where it started.
			m_MaxHeight = NZWildlifePlaces.SEA_BEACH_HEIGHT;
			if (myPos[1] > m_MaxHeight)
			{
				m_MaxHeight = myPos[1] + 1.5;
			}
		}
		float closestPlayerDist = 9999.0;
		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);

		for (int i = 0; i < players.Count(); i++)
		{
			Man player = players.Get(i);
			if (player && player.IsAlive())
			{
				float dist = vector.Distance(myPos, player.GetPosition());
				if (dist < closestPlayerDist)
				{
					closestPlayerDist = dist;
				}
			}
		}

		if (closestPlayerDist < 10.0 && !m_IsFleeingToSea)
		{
			TriggerKororaSeaFlee(true);
		}

		if (m_IsFleeingToSea)
		{
			vector toSea = m_SeaTargetPos - myPos;
			toSea[1] = 0;
			float distToTarget = toSea.Length();

			if (distToTarget <= 1.2)
			{
				GetGame().ObjectDelete(this);
				return;
			}

			toSea.Normalize();
			float seaYaw = toSea.VectorToAngles()[0];

			vector aheadPos = myPos + (toSea * 2.5);
			if (NZWildlifePlaces.IsWater(myPos[0], myPos[2]) || NZWildlifePlaces.IsWater(aheadPos[0], aheadPos[2]))
			{
				m_IsInWaterGlide = true;
				if (!m_WaterGlideTimer)
				{
					m_WaterGlideTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
				}
				m_WaterGlideTimer.Run(0.04, this, "UpdateWaterGlideStep", NULL, true);
				return;
			}

			input.OverrideAlertLevel(true, false, 0, 0.0);
			input.OverrideTurnSpeed(true, 360.0);
			input.OverrideHeading(true, seaYaw * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 3.0);
			return;
		}

		if (closestPlayerDist <= 35.0)
		{
			if (!m_IsApproachingFish || !m_TargetFish || !IsValidFishOffering(m_TargetFish))
			{
				m_IsApproachingFish = false;
				m_TargetFish = FindNearbyFishOffering(myPos);
				if (m_TargetFish)
				{
					m_IsApproachingFish = true;
				}
			}
		}
		else
		{
			m_IsApproachingFish = false;
			m_TargetFish = null;
		}
		if (m_IsApproachingFish && m_TargetFish)
		{
			vector fishPos = m_TargetFish.GetPosition();
			float distToFish = vector.Distance(myPos, fishPos);

			if (distToFish <= 1.0)
			{
				ConsumeFishAndSpawnGift(m_TargetFish);
				m_TargetFish = null;
				m_IsApproachingFish = false;
				input.OverrideMovementSpeed(true, 0.0);
				return;
			}

			vector towardFish = fishPos - myPos;
			towardFish[1] = 0;
			if (towardFish.Length() > 0.01)
			{
				towardFish.Normalize();
				m_TargetHeading = towardFish.VectorToAngles()[0];
			}

			input.OverrideAlertLevel(true, false, 0, 0.0);
			input.OverrideTurnSpeed(true, 240.0);
			input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 2.0);
			return;
		}

		m_WanderTimer -= 0.50;
		if (m_WanderTimer <= 0.0)
		{
			m_IsWandering = !m_IsWandering;
			if (m_IsWandering)
			{
				m_WanderTimer = Math.RandomFloat(3.0, 6.0);
				float candHeading = Math.NormalizeAngle(GetOrientation()[0] + Math.RandomFloat(-95.0, 95.0));
				float rad = candHeading * Math.DEG2RAD;
				float testX = myPos[0] + Math.Sin(rad) * 4.0;
				float testZ = myPos[2] + Math.Cos(rad) * 4.0;
				float testY = GetGame().SurfaceY(testX, testZ);
				string surfType;
				GetGame().SurfaceGetType(testX, testZ, surfType);
				surfType.ToLower();

				if (NZWildlifePlaces.IsWater(testX, testZ) || testY > m_MaxHeight || surfType.Contains("asphalt") || surfType.Contains("road") || surfType.Contains("rail") || surfType.Contains("forest"))
				{
					candHeading = Math.NormalizeAngle(candHeading + 180.0);
				}
				m_TargetHeading = candHeading;
			}
			else
			{
				m_WanderTimer = Math.RandomFloat(3.0, 7.0);
			}
		}

		if (m_IsWandering)
		{
			input.OverrideAlertLevel(true, false, 0, 0.0);
			input.OverrideTurnSpeed(true, 140.0);
			input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 1.5);
		}
		else
		{
			input.OverrideAlertLevel(true, false, 0, 0.0);
			input.OverrideTurnSpeed(false, 0.0);
			input.OverrideHeading(false, 0.0);
			input.OverrideMovementSpeed(true, 0.0);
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
		if (dist > 75.0)
		{
			return;
		}

		if (m_PlayRewardCall && m_ClientCallCooldown > 1.0)
		{
			m_ClientCallCooldown = 0;
		}

		if ((m_IsFleeingToSea || dist < 10.0) && m_ClientFrightCooldown <= 0)
		{
			m_ClientFrightCooldown = 14.0;
			m_ClientCallCooldown = Math.RandomFloat(25.0, 45.0);

			if (m_KororaSound && m_KororaSound.IsSoundPlaying())
			{
				m_KororaSound.SoundStop();
			}
			if (m_RustleSound && m_RustleSound.IsSoundPlaying())
			{
				m_RustleSound.SoundStop();
			}

			m_KororaSound = SEffectManager.PlaySound("KororaDE_Frightened_SoundSet", myPos);
			if (m_KororaSound)
			{
				m_KororaSound.SetSoundAutodestroy(true);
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
			m_ClientCallCooldown = Math.RandomFloat(32.0, 55.0);

			if (!m_PlayRewardCall && Math.RandomFloat01() > 0.50)
			{
				return;
			}

			if (m_KororaSound && m_KororaSound.IsSoundPlaying())
			{
				m_KororaSound.SoundStop();
			}

			m_KororaSound = SEffectManager.PlaySound("KororaDE_Call_SoundSet", myPos);
			if (m_KororaSound)
			{
				m_KororaSound.SetSoundAutodestroy(true);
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
				TriggerKororaSeaFlee(true);
			}
			if (!GetGame().IsDedicatedServer() && m_ClientFrightCooldown <= 0)
			{
				m_ClientFrightCooldown = 14.0;
				if (m_KororaSound && m_KororaSound.IsSoundPlaying())
				{
					m_KororaSound.SoundStop();
				}
				m_KororaSound = SEffectManager.PlaySound("KororaDE_Frightened_SoundSet", GetPosition());
				if (m_KororaSound)
				{
					m_KororaSound.SetSoundAutodestroy(true);
				}
			}
		}
	}

	override void EEKilled(Object killer)
	{
		if (m_KororaSound)
		{
			m_KororaSound.SoundStop();
		}
		if (m_RustleSound)
		{
			m_RustleSound.SoundStop();
		}
		if (m_RoamTimer)
		{
			m_RoamTimer.Stop();
		}
		if (m_WaterGlideTimer)
		{
			m_WaterGlideTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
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
			m_DeathTimer.Run(0.1, this, "SpawnDeadKororaCorpse", NULL, false);
		}
	}

	void SpawnDeadKororaCorpse()
	{
		Object deadKorora = GetGame().CreateObjectEx("DeadKorora_DE", m_DeathPos, ECE_PLACE_ON_SURFACE);
		if (deadKorora)
		{
			vector pos = deadKorora.GetPosition();
			pos[1] = GetGame().SurfaceY(pos[0], pos[2]) + 0.05;
			deadKorora.SetPosition(pos);
			deadKorora.SetOrientation(Vector(m_DeathOri[0], 0, 85));
		}

		GetGame().ObjectDelete(this);
	}
}

class DeadKorora_DE extends DeadChicken_Brown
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

	void ~DeadKorora_DE()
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
		if (m_NZSkinned && (GetGame().IsServer() || !GetGame().IsMultiplayer()))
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
				if (typeName == "ChickenBreastMeat" || typeName == "ChickenFeather" || typeName == "SmallGuts" || typeName == "Guts" || typeName == "Bone")
				{
					GetGame().ObjectDelete(obj);
				}
			}
		}

		GetGame().CreateObjectEx("KororaBreastMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("KororaBreastMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("KororaLegMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("KororaLegMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("SmallGuts", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("Bone", dropPos, ECE_PLACE_ON_SURFACE);
	}
}
