// Runs on the infected's body and brain, so it hears, sees, chases and vaults like they do. The bear
// attacks and the health are in config.cpp.
class Animal_KB_Yowie extends ZombieMaleBase
{
	static const float STAND_OFF = 1.5;		// metres it keeps from whoever it is hitting

	static const float BRAKE_TIME = 0.18;		// seconds it needs to pull up from a run
	static const float STEP_BACK_SPEED = 2.0;

	protected bool m_KBStandingOff;
	protected float m_KBSpeed;					// its own speed
	protected float m_KBClosing;				// how fast it is gaining on its target
	protected float m_KBLastDistance = -1;
	protected vector m_KBLastPos;
	protected ref Timer m_KBVoiceTimer;
	protected EffectSound m_KBVoice;
	protected float m_KBRoarWait;
	protected float m_KBWhoopWait;

	void Animal_KB_Yowie()
	{
		CacheSkinningBloodInfectionChance(eAgents.SALMONELLA);
	}

	override void EEInit()
	{
		super.EEInit();

		if (!GetGame().IsDedicatedServer())
		{
			m_KBWhoopWait = Math.RandomFloat(20.0, 90.0);
			m_KBVoiceTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_KBVoiceTimer.Run(0.5, this, "UpdateVoice", NULL, true);
		}
	}

	void ~Animal_KB_Yowie()
	{
		if (m_KBVoiceTimer)
		{
			m_KBVoiceTimer.Stop();
		}
	}

	override bool CanBeSkinned()
	{
		return !IsAlive() && !GetIsFrozen();
	}

	// The infected run right into their target, which puts the player's view inside the fur. It starts to
	// brake sooner the faster it runs, and steps back out if it still ends up too close.
	override bool ModCommandHandlerInside(float pDt, int pCurrentCommandID, bool pCurrentCommandFinished)
	{
		DayZInfectedInputController input = GetInputController();
		if (input && GetGame().IsServer() && pDt > 0)
		{
			vector pos = GetPosition();
			if (m_KBLastPos != vector.Zero)
			{
				m_KBSpeed = Math.Lerp(m_KBSpeed, vector.Distance(pos, m_KBLastPos) / pDt, 0.5);
			}
			m_KBLastPos = pos;

			bool close = false;
			EntityAI target = input.GetTargetEntity();
			if (target && target.IsAlive())
			{
				vector away = pos - target.GetPosition();
				away[1] = 0;
				float distance = away.Length();
				if (m_KBLastDistance >= 0)
				{
					m_KBClosing = Math.Lerp(m_KBClosing, (m_KBLastDistance - distance) / pDt, 0.5);
				}
				m_KBLastDistance = distance;

				float limit = STAND_OFF + Math.Max(m_KBClosing, 0) * BRAKE_TIME;
				if (m_KBStandingOff)
				{
					limit = Math.Max(limit, STAND_OFF + 0.5);
				}
				close = distance < limit;

				if (distance < STAND_OFF - 0.2 && distance > 0.05 && PlayerBase.Cast(target))
				{
					StepBack(away * (1.0 / distance), Math.Min(STAND_OFF - 0.2 - distance, STEP_BACK_SPEED * pDt));
				}
			}
			else
			{
				m_KBLastDistance = -1;
				m_KBClosing = 0;
			}

			if (close)
			{
				input.OverrideMovementSpeed(true, 0.0);
			}
			else if (m_KBStandingOff)
			{
				input.OverrideMovementSpeed(false, 0.0);
			}
			m_KBStandingOff = close;
		}
		return super.ModCommandHandlerInside(pDt, pCurrentCommandID, pCurrentCommandFinished);
	}

	protected void StepBack(vector direction, float metres)
	{
		// Not through a wall or a tree.
		vector chest = GetPosition() + "0 1 0";
		vector hitPos;
		vector hitNormal;
		int component;
		if (DayZPhysics.RaycastRV(chest, chest + direction * 0.8, hitPos, hitNormal, component, null, null, this))
		{
			return;
		}
		vector pos = GetPosition() + direction * metres;
		float ground = GetGame().SurfaceRoadY(pos[0], pos[2]);
		if (ground > pos[1] && ground < pos[1] + 0.3)		// uphill, but not up onto the roof overhead
		{
			pos[1] = ground;
		}
		SetPosition(pos);
		m_KBLastPos = pos;
	}

	// The running attacks leap forward a couple of metres, which suits someone running away. Anyone standing
	// their ground gets the standing attacks, once it has pulled up.
	override bool ChaseAttackLogic(int pCurrentCommandID, DayZInfectedInputController pInputController, float pDt)
	{
		if (m_KBClosing > 1.5)
		{
			return false;
		}
		if (m_KBSpeed > 1.5)
		{
			return super.ChaseAttackLogic(pCurrentCommandID, pInputController, pDt);
		}
		return FightAttackLogic(pCurrentCommandID, pInputController, pDt);
	}

	// The infected hit a random body part, and an arm or a leg only passes on a small part of the damage.
	override bool FightLogic(int pCurrentCommandID, DayZInfectedInputController pInputController, float pDt)
	{
		PlayerBase player = PlayerBase.Cast(m_ActualTarget);
		if (!player || pCurrentCommandID != DayZInfectedConstants.COMMANDID_ATTACK)
		{
			return super.FightLogic(pCurrentCommandID, pInputController, pDt);
		}

		DayZInfectedCommandAttack attack = GetCommand_Attack();
		if (attack && attack.WasHit() && vector.Distance(player.GetPosition(), GetPosition()) <= m_ActualAttackType.m_Distance)
		{
			HitPlayer(player, m_ActualAttackType.m_IsHeavy == 1);
		}
		return true;
	}

	// Blocking works the same way as it does against the infected.
	void HitPlayer(PlayerBase player, bool heavy)
	{
		string component = "dmgZone_torso";
		string ammo = "MeleeKBYowie";
		if (player.GetMeleeFightLogic() && player.GetMeleeFightLogic().IsInBlock())
		{
			float angle = Math.RAD2DEG * Math.AbsFloat(Math3D.AngleFromPosition(player.GetPosition(), MiscGameplayFunctions.GetHeadingVector(player), GetPosition()));
			if (angle <= GameConstants.AI_MAX_BLOCKABLE_ANGLE)
			{
				component = player.GetHitComponentForAI();
				ammo = "Dummy_Light";
				if (heavy)
				{
					ammo = "MeleeZombie";
				}
			}
		}
		DamageSystem.CloseCombatDamageName(this, player, component, ammo, player.ModelToWorld(player.GetDefaultHitPosition()));
	}

	// Nobody sneaks up and stabs a yowie, and it doesn't crawl with a bad leg.
	override bool CanBeBackstabbed()
	{
		return false;
	}

	override bool EvaluateCrawlTransitionAnimation(EntityAI pSource, string pComponent, string pAmmoType, out int pAnimType)
	{
		pAnimType = -1;
		return false;
	}

	// The infected's own groans are swapped for the sounds below.
	override protected void HandleSoundEvents()
	{
	}

	override void OnSoundVoiceEvent(int event_id, string event_user_string)
	{
		if (IsAlive() && (!m_KBVoice || !m_KBVoice.IsSoundPlaying()))
		{
			PlayVoice("KB_Yowie_Grunt_SoundSet");
		}
	}

	void UpdateVoice()
	{
		if (!IsAlive())
		{
			m_KBVoiceTimer.Stop();
			if (m_KBVoice)
			{
				m_KBVoice.SoundStop();
			}
			return;
		}

		m_KBRoarWait -= 0.5;
		m_KBWhoopWait -= 0.5;
		int pick = Math.RandomIntInclusive(1, 2);

		if (m_MindState == DayZInfectedConstants.MINDSTATE_CHASE || m_MindState == DayZInfectedConstants.MINDSTATE_FIGHT)
		{
			if (m_KBRoarWait <= 0)
			{
				m_KBRoarWait = Math.RandomFloat(7.0, 13.0);
				PlayVoice("KB_Yowie_Roar" + pick + "_SoundSet");
			}
		}
		else if (m_KBWhoopWait <= 0)
		{
			m_KBWhoopWait = Math.RandomFloat(60.0, 180.0);
			PlayVoice("KB_Yowie_Whoop" + pick + "_SoundSet");
		}
	}

	protected void PlayVoice(string soundSet)
	{
		if (GetGame().IsDedicatedServer())
		{
			return;
		}
		if (m_KBVoice && m_KBVoice.IsSoundPlaying())
		{
			m_KBVoice.SoundStop();
		}
		m_KBVoice = SEffectManager.PlaySoundOnObject(soundSet, this);
		if (m_KBVoice)
		{
			m_KBVoice.SetSoundAutodestroy(true);
		}
	}
}
