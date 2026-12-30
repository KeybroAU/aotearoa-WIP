class Animal_WekaDE extends Animal_GallusGallusDomesticusF_Brown
{
	protected ref Timer m_DeathTimer;
	protected ref Timer m_RoamTimer;
	protected ref Timer m_ClientSoundTimer;
	protected EffectSound m_WekaSound;
	protected EffectSound m_RustleSound;
	protected vector m_DeathPos;
	protected vector m_DeathOri;
	protected float m_TargetHeading;
	protected float m_ClientFrightCooldown;
	protected float m_ClientCallCooldown;
	protected bool m_WasFleeing;

	override void EEInit()
	{
		super.EEInit();

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			m_TargetHeading = Math.RandomFloat(-180.0, 180.0);
			m_WasFleeing = false;

			m_RoamTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_RoamTimer.Run(0.35, this, "UpdateServerMovement", NULL, true);
		}

		if (!GetGame().IsDedicatedServer())
		{
			m_ClientFrightCooldown = 0;
			m_ClientCallCooldown = Math.RandomFloat(5.0, 12.0);

			m_ClientSoundTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_ClientSoundTimer.Run(0.5, this, "UpdateClientSounds", NULL, true);
		}
	}

	void ~Animal_WekaDE()
	{
		if (m_DeathTimer)
		{
			m_DeathTimer.Stop();
		}
		if (m_RoamTimer)
		{
			m_RoamTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
		}
		if (m_WekaSound)
		{
			m_WekaSound.SoundStop();
		}
		if (m_RustleSound)
		{
			m_RustleSound.SoundStop();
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
				if (dist < 10.0 || (m_WasFleeing && dist < 35.0))
				{
					playerClose = true;
					vector awayDir = myPos - pPos;
					awayDir[1] = 0;
					awayDir.Normalize();
					m_TargetHeading = Math.Atan2(awayDir[0], awayDir[2]);
					break;
				}
			}
		}

		if (closestDist > 450.0)
		{
			GetGame().ObjectDelete(this);
			return;
		}

		if (playerClose)
		{
			m_WasFleeing = true;
			input.OverrideAlertLevel(true, false, 0, 0.0);
			input.OverrideTurnSpeed(true, 360.0);
			input.OverrideHeading(true, m_TargetHeading);
			input.OverrideMovementSpeed(true, 3.0);
		}
		else if (m_WasFleeing)
		{
			m_WasFleeing = false;
			input.OverrideAlertLevel(true, false, 0, 0.0);
			input.OverrideTurnSpeed(false, 0.0);
			input.OverrideHeading(false, 0.0);
			input.OverrideMovementSpeed(true, 0.0);
			GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(ReleaseWekaOverrides, 1000, false);
		}
	}

	void ReleaseWekaOverrides()
	{
		if (!IsAlive())
		{
			return;
		}

		DayZAnimalInputController input = GetInputController();
		if (input && !m_WasFleeing)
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
		if (dist > 340.0)
		{
			return;
		}

		vector vel = GetVelocity(this);
		float moveSpeed = vel.Length();
		if ((moveSpeed > 1.1 || dist < 10.0) && m_ClientFrightCooldown <= 0)
		{
			m_ClientFrightCooldown = 8.0;
			m_ClientCallCooldown = 12.0;

			if (m_WekaSound && m_WekaSound.IsSoundPlaying())
			{
				m_WekaSound.SoundStop();
			}
			if (m_RustleSound && m_RustleSound.IsSoundPlaying())
			{
				m_RustleSound.SoundStop();
			}

			m_WekaSound = SEffectManager.PlaySound("WekaDE_WekaFrightened_SoundSet", myPos);
			if (m_WekaSound)
			{
				m_WekaSound.SetSoundAutodestroy(true);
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
			m_ClientCallCooldown = Math.RandomFloat(12.0, 22.0);
			if (m_WekaSound && m_WekaSound.IsSoundPlaying())
			{
				m_WekaSound.SoundStop();
			}

			m_WekaSound = SEffectManager.PlaySound("WekaDE_WekaCall_SoundSet", myPos);
			if (m_WekaSound)
			{
				m_WekaSound.SetSoundAutodestroy(true);
			}
		}
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

		if (IsAlive() && !GetGame().IsDedicatedServer() && m_ClientFrightCooldown <= 0)
		{
			m_ClientFrightCooldown = 8.0;
			if (m_WekaSound && m_WekaSound.IsSoundPlaying())
			{
				m_WekaSound.SoundStop();
			}
			m_WekaSound = SEffectManager.PlaySound("WekaDE_WekaFrightened_SoundSet", GetPosition());
			if (m_WekaSound)
			{
				m_WekaSound.SetSoundAutodestroy(true);
			}
		}
	}

	override void EEKilled(Object killer)
	{
		if (m_WekaSound)
		{
			m_WekaSound.SoundStop();
		}
		if (m_RustleSound)
		{
			m_RustleSound.SoundStop();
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
			m_DeathTimer.Run(0.1, this, "SpawnDeadWekaCorpse", NULL, false);
		}
	}

	void SpawnDeadWekaCorpse()
	{
		Object deadWeka = GetGame().CreateObjectEx("DeadWeka_DE", m_DeathPos, ECE_PLACE_ON_SURFACE);
		if (deadWeka)
		{
			vector pos = deadWeka.GetPosition();
			pos[1] = GetGame().SurfaceY(pos[0], pos[2]) + 0.05;
			deadWeka.SetPosition(pos);
			deadWeka.SetOrientation(Vector(m_DeathOri[0], 0, 85));
		}

		GetGame().ObjectDelete(this);
	}
}

class DeadWeka_DE extends DeadChicken_Brown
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

	void ~DeadWeka_DE()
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

		GetGame().CreateObjectEx("WekaMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("WekaMeat", dropPos, ECE_PLACE_ON_SURFACE);
		GetGame().CreateObjectEx("Bone", dropPos, ECE_PLACE_ON_SURFACE);
		ItemBase feathers = ItemBase.Cast(GetGame().CreateObjectEx("WekaFeather", dropPos, ECE_PLACE_ON_SURFACE));
		if (feathers)
		{
			feathers.SetQuantity(Math.RandomIntInclusive(3, 10));
		}
	}
}

