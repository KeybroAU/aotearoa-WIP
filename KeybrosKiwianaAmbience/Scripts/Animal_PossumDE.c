class Animal_PossumDE extends Animal_VulpesVulpes
{
	protected ref Timer m_DeathTimer;
	protected ref Timer m_NocturnalTimer;
	protected ref Timer m_RoamTimer;
	protected ref Timer m_ClientSoundTimer;
	protected EffectSound m_PossumSound;
	protected vector m_DeathPos;
	protected vector m_DeathOri;
	protected float m_TargetHeading;
	protected float m_WanderTimer;
	protected float m_ClientFrightCooldown;
	protected float m_ClientCallCooldown;
	protected bool m_WasFleeing;
	protected bool m_IsWandering;

	override void EEInit()
	{
		super.EEInit();

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			m_NocturnalTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_NocturnalTimer.Run(1.0, this, "CheckNocturnalTime", NULL, false);

			m_TargetHeading = Math.RandomFloat(-180.0, 180.0);
			m_WanderTimer = Math.RandomFloat(2.0, 5.0);
			m_WasFleeing = false;
			m_IsWandering = false;

			m_RoamTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_RoamTimer.Run(0.5, this, "UpdateServerMovement", NULL, true);
		}

		if (!GetGame().IsDedicatedServer())
		{
			m_ClientFrightCooldown = 0;
			m_ClientCallCooldown = Math.RandomFloat(5.0, 12.0);

			m_ClientSoundTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_ClientSoundTimer.Run(0.5, this, "UpdateClientSounds", NULL, true);
		}
	}
	void ~Animal_PossumDE()
	{
		if (m_DeathTimer)
		{
			m_DeathTimer.Stop();
		}
		if (m_NocturnalTimer)
		{
			m_NocturnalTimer.Stop();
		}
		if (m_RoamTimer)
		{
			m_RoamTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
		}
		if (m_PossumSound && m_PossumSound.IsSoundPlaying())
		{
			m_PossumSound.SoundStop();
		}
	}

	void CheckNocturnalTime()
	{
		if (!IsAlive())
		{
			return;
		}

		int year, month, day, hour, minute;
		GetGame().GetWorld().GetDate(year, month, day, hour, minute);

		if (hour >= 6 && hour < 19)
		{
			GetGame().ObjectDelete(this);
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

		bool playerClose = false;
		float closestDist = 9999.0;
		vector myPos = GetPosition();
		array<Man> players = new array<Man>;
		GetGame().GetPlayers(players);

		for (int i = 0; i < players.Count(); i++)
		{
			Man player = players.Get(i);
			if (player && player.IsAlive())
			{
				vector pPos = player.GetPosition();
				float dist = vector.Distance(myPos, pPos);
				if (dist < closestDist)
				{
					closestDist = dist;
				}
				if (dist < 12.0 || (m_WasFleeing && dist < 35.0))
				{
					playerClose = true;
				}
			}
		}

		if (closestDist > 600.0)
		{
			GetGame().ObjectDelete(this);
			return;
		}

		if (playerClose)
		{
			m_WasFleeing = true;
			m_IsWandering = false;
			input.OverrideTurnSpeed(false, 0.0);
			input.OverrideHeading(false, 0.0);
			input.OverrideAlertLevel(true, true, 4, 1.0);
			input.OverrideMovementSpeed(true, 3.4);
			return;
		}

		if (m_WasFleeing)
		{
			m_WasFleeing = false;
			m_WanderTimer = 0.0;
			input.OverrideAlertLevel(false, false, 0, 0.0);
			input.OverrideTurnSpeed(false, 0.0);
			input.OverrideHeading(false, 0.0);
			input.OverrideMovementSpeed(true, 0.0);
			return;
		}

		m_WanderTimer -= 0.5;
		if (m_WanderTimer <= 0)
		{
			m_IsWandering = !m_IsWandering;
			if (m_IsWandering)
			{
				m_WanderTimer = Math.RandomFloat(3.0, 6.0);
				m_TargetHeading = Math.NormalizeAngle(GetOrientation()[0] + Math.RandomFloat(-100.0, 100.0));
				input.OverrideAlertLevel(true, false, 0, 0.0);
				input.OverrideTurnSpeed(true, 90.0);
				input.OverrideHeading(true, m_TargetHeading);
				input.OverrideMovementSpeed(true, 0.9);
			}
			else
			{
				m_WanderTimer = Math.RandomFloat(3.0, 7.0);
				input.OverrideTurnSpeed(false, 0.0);
				input.OverrideHeading(false, 0.0);
				input.OverrideMovementSpeed(true, 0.0);
			}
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
		if (dist > 280.0)
		{
			return;
		}

		vector vel = GetVelocity(this);
		float moveSpeed = vel.Length();
		if ((moveSpeed > 1.3 || dist < 11.0) && m_ClientFrightCooldown <= 0)
		{
			m_ClientFrightCooldown = 8.0;
			m_ClientCallCooldown = 12.0;

			if (m_PossumSound && m_PossumSound.IsSoundPlaying())
			{
				m_PossumSound.SoundStop();
			}

			m_PossumSound = SEffectManager.PlaySound("Possum_Frightened_SoundSet", myPos);
			if (m_PossumSound)
			{
				m_PossumSound.SetSoundAutodestroy(true);
			}
			return;
		}

		if (m_ClientCallCooldown <= 0 && m_ClientFrightCooldown <= 0)
		{
			m_ClientCallCooldown = Math.RandomFloat(12.0, 20.0);
			if (m_PossumSound && m_PossumSound.IsSoundPlaying())
			{
				m_PossumSound.SoundStop();
			}

			m_PossumSound = SEffectManager.PlaySound("Possum_Grunt_SoundSet", myPos);
			if (m_PossumSound)
			{
				m_PossumSound.SetSoundAutodestroy(true);
			}
		}
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

		if (IsAlive() && !GetGame().IsDedicatedServer() && m_ClientFrightCooldown <= 0)
		{
			m_ClientFrightCooldown = 8.0;
			if (m_PossumSound && m_PossumSound.IsSoundPlaying())
			{
				m_PossumSound.SoundStop();
			}
			m_PossumSound = SEffectManager.PlaySound("Possum_Frightened_SoundSet", GetPosition());
			if (m_PossumSound)
			{
				m_PossumSound.SetSoundAutodestroy(true);
			}
		}
	}

	override void EEKilled(Object killer)
	{
		if (m_PossumSound && m_PossumSound.IsSoundPlaying())
		{
			m_PossumSound.SoundStop();
		}
		if (m_RoamTimer)
		{
			m_RoamTimer.Stop();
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
			m_DeathTimer.Run(0.1, this, "SpawnDeadPossumCorpse", NULL, false);
		}
	}

	void SpawnDeadPossumCorpse()
	{
		Object deadPossum = GetGame().CreateObjectEx("DeadPossum_DE", m_DeathPos, ECE_PLACE_ON_SURFACE);
		if (deadPossum)
		{
			vector pos = deadPossum.GetPosition();
			pos[1] = GetGame().SurfaceY(pos[0], pos[2]) + 0.05;
			deadPossum.SetPosition(pos);
			deadPossum.SetOrientation(Vector(m_DeathOri[0], 0, 85));
		}

		GetGame().ObjectDelete(this);
	}
}

class DeadPossum_DE extends DeadChicken_Brown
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

	void ~DeadPossum_DE()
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

		GetGame().CreateObjectEx("PossumLegMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("PossumLegMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("SmallGuts", dropPos, ECE_PLACE_ON_SURFACE);
	}
}
