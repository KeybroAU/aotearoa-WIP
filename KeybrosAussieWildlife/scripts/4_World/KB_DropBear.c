enum KB_EDropBearState
{
	LURKING,
	DROPPING,
	CHASING,
	RESTING
}

// Plays the claw swipe. The fox has no attack of its own, so the drop bear's animation set
// (anim/dropbear.asi) has the swipe where the fox has its jump. DayZ's own jump command ends after a
// tenth of a second when a script starts it, so this one sends the jump to the animation graph instead.
class KB_DropBearSwipeCommand extends DayZAnimalCommandScript
{
	protected int m_KBJump;
	protected int m_KBSpeed;
	protected float m_KBTime;
	protected bool m_KBSent;

	void KB_DropBearSwipeCommand(DayZAnimal animal)
	{
		m_KBJump = animal.GetAnimInterface().BindCommand("CMD_JumpType");
		m_KBSpeed = animal.GetAnimInterface().BindVariableFloat("speed");
	}

	override void PreAnimUpdate(float pDt)
	{
		PreAnim_SetFloat(m_KBSpeed, 0);
		if (!m_KBSent)
		{
			m_KBSent = true;
			PreAnim_CallCommand(m_KBJump, 1, 0);
		}
	}

	override bool PostPhysUpdate(float pDt)
	{
		m_KBTime += pDt;
		return m_KBTime < Animal_KB_DropBear.SWIPE_TIME;
	}
}

// Sits still until someone walks past. If there is a tree next to them and they aren't looking, it
// comes down out of that tree. Otherwise it runs at anyone who gets too close. It rushes in, swipes with
// its claws and springs away to the side, then comes in again.
class Animal_KB_DropBear extends Animal_KB_Koala
{
	static const float NOTICE_RANGE = 30.0;
	static const float CHARGE_RANGE = 14.0;
	static const float TREE_RANGE = 8.0;
	static const float DROP_HEIGHT = 6.0;
	static const float LANDING_RANGE = 2.5;
	static const float SWIPE_START = 2.1;		// how close it gets before it swings
	static const float SWIPE_REACH = 2.4;
	static const float SWIPE_HIT = 0.5;			// when the claws land, seconds into the animation
	static const float SWIPE_TIME = 1.0;
	static const float SWIPE_ANGLE = 40.0;		// it has to be facing its prey this closely to swing
	static const float RETREAT_TIME = 1.25;
	static const float SWIPE_DELAY = 2.5;		// shortest time from one swipe to the next
	// Measured on open ground: the fox's run is about 6.7 m/s at any speed setting from 2.5 to 4.5, and
	// at 2.4 and under it only crawls. Stopping for half a second after every three brings a long chase
	// to about 5 m/s, so a sprinting survivor can get away. Keep the times multiples of THINK_STEP.
	static const float CHASE_SPEED = 4.5;
	static const float RUN_TIME = 3.0;
	static const float PAUSE_TIME = 0.5;
	static const float CHASE_TIME = 40.0;
	static const float GIVE_UP_RANGE = 55.0;
	static const float REST_TIME = 60.0;
	static const float THINK_STEP = 0.25;
	static const float FALL_STEP = 0.05;

	protected int m_KBState = KB_EDropBearState.LURKING;
	protected int m_KBStateSeen = KB_EDropBearState.LURKING;
	protected ref Timer m_KBBrain;
	protected PlayerBase m_KBPrey;
	protected float m_KBStateTime;
	protected float m_KBSwipeWait;
	protected float m_KBSwipeTime = -1;			// seconds since the swipe began, -1 when not swiping
	protected float m_KBRetreatTime;
	protected float m_KBRetreatSide = 1;
	protected bool m_KBStartSwipe;
	protected float m_KBFallSpeed;

	void Animal_KB_DropBear()
	{
		RegisterNetSyncVariableInt("m_KBState", KB_EDropBearState.LURKING, KB_EDropBearState.RESTING);
	}

	override void EEInit()
	{
		super.EEInit();

		if (GetGame().IsServer())
		{
			m_KBBrain = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_KBBrain.Run(THINK_STEP, this, "Think", NULL, true);
		}
	}

	void ~Animal_KB_DropBear()
	{
		if (m_KBBrain)
		{
			m_KBBrain.Stop();
		}
	}

	override bool IsDanger()
	{
		return true;
	}

	override string GetDeadItemName()
	{
		return "KB_DeadDropBear";
	}

	override string CaptureSound()
	{
		return "KB_DropBear_Shriek_SoundSet";
	}

	override string ReleaseSound()
	{
		return "KB_DropBear_Growl1_SoundSet";
	}

	// --- server ---

	protected void SetState(int state)
	{
		m_KBState = state;
		m_KBStateTime = 0;
		SetSynchDirty();

		if (!GetGame().IsMultiplayer())
		{
			OnStateChanged();
		}
	}

	void Think()
	{
		if (!IsAlive())
		{
			m_KBBrain.Stop();
			return;
		}

		DayZAnimalInputController input = GetInputController();
		if (!input)
		{
			return;
		}

		m_KBStateTime += THINK_STEP;
		if (m_KBSwipeWait > 0)
		{
			m_KBSwipeWait -= THINK_STEP;
		}

		switch (m_KBState)
		{
			case KB_EDropBearState.LURKING:
				Lurk(input);
				break;
			case KB_EDropBearState.CHASING:
				Chase(input);
				break;
			case KB_EDropBearState.RESTING:
				if (m_KBStateTime >= REST_TIME)
				{
					SetState(KB_EDropBearState.LURKING);
				}
				break;
		}
	}

	protected void Lurk(DayZAnimalInputController input)
	{
		// Four looks a second are only needed in a chase.
		if (Math.Floor(m_KBStateTime) == Math.Floor(m_KBStateTime - THINK_STEP))
		{
			return;
		}

		PlayerBase prey = FindPrey(NOTICE_RANGE);
		if (!prey)
		{
			ReleaseControl(input);
			return;
		}

		input.OverrideAlertLevel(true, false, 0, 0.0);
		input.OverrideMovementSpeed(true, 0.0);

		float distance = vector.Distance(GetPosition(), prey.GetPosition());
		if (!CanSee(prey) && DropOn(prey))
		{
			return;
		}
		if (distance <= CHARGE_RANGE)
		{
			StartChase(prey);
		}
	}

	protected void Chase(DayZAnimalInputController input)
	{
		if (!IsPrey(m_KBPrey) || m_KBStateTime > CHASE_TIME || vector.Distance(GetPosition(), m_KBPrey.GetPosition()) > GIVE_UP_RANGE)
		{
			m_KBPrey = null;
			m_KBSwipeTime = -1;
			m_KBRetreatTime = 0;
			ReleaseControl(input);
			SetState(KB_EDropBearState.RESTING);
			return;
		}

		vector toPrey = m_KBPrey.GetPosition() - GetPosition();
		float height = Math.AbsFloat(toPrey[1]);
		toPrey[1] = 0;
		float distance = toPrey.Length();

		input.OverrideAlertLevel(true, true, 4, 1.0);
		input.OverrideTurnSpeed(true, Math.PI2 * 2.0);
		float heading = toPrey.VectorToAngles()[0];

		if (m_KBSwipeTime >= 0)
		{
			m_KBSwipeTime += THINK_STEP;
			input.OverrideHeading(true, heading * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 0.0);
			if (m_KBSwipeTime == SWIPE_HIT && distance <= SWIPE_REACH && height < 1.5)
			{
				Claw(m_KBPrey);
			}
			if (m_KBSwipeTime >= SWIPE_TIME)
			{
				m_KBSwipeTime = -1;
				m_KBRetreatTime = RETREAT_TIME;
				m_KBRetreatSide = -m_KBRetreatSide;
			}
			return;
		}

		if (m_KBRetreatTime > 0)
		{
			m_KBRetreatTime -= THINK_STEP;
			input.OverrideHeading(true, (heading + 125.0 * m_KBRetreatSide) * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, CHASE_SPEED);
			return;
		}

		input.OverrideHeading(true, heading * Math.DEG2RAD);
		// Standing still it takes two seconds to turn around, so it keeps running until it faces its prey.
		bool facing = Math.AbsFloat(Math.DiffAngle(heading, GetOrientation()[0])) <= SWIPE_ANGLE;
		if (distance <= SWIPE_START && !facing)
		{
			input.OverrideMovementSpeed(true, CHASE_SPEED);
			return;
		}
		if (distance <= SWIPE_START)
		{
			input.OverrideMovementSpeed(true, 0.0);
			if (height < 1.5 && m_KBSwipeWait <= 0)
			{
				Swipe();
			}
			return;
		}

		float stride = RUN_TIME + PAUSE_TIME;
		bool pausing = m_KBStateTime - Math.Floor(m_KBStateTime / stride) * stride >= RUN_TIME;
		if (pausing)
		{
			input.OverrideMovementSpeed(true, 0.0);
		}
		else
		{
			input.OverrideMovementSpeed(true, CHASE_SPEED);
		}
	}

	protected void Swipe()
	{
		m_KBSwipeTime = 0;
		m_KBSwipeWait = SWIPE_DELAY;
		m_KBStartSwipe = true;
	}

	override bool ModCommandHandlerInside(float pDt, int pCurrentCommandID, bool pCurrentCommandFinished)
	{
		if (m_KBStartSwipe && pCurrentCommandID == DayZAnimalConstants.COMMANDID_MOVE)
		{
			m_KBStartSwipe = false;
			StartCommand_Script(new KB_DropBearSwipeCommand(this));
			return true;
		}
		return super.ModCommandHandlerInside(pDt, pCurrentCommandID, pCurrentCommandFinished);
	}

	protected void StartChase(PlayerBase prey)
	{
		m_KBPrey = prey;
		SetState(KB_EDropBearState.CHASING);
	}

	protected void ReleaseControl(DayZAnimalInputController input)
	{
		input.OverrideAlertLevel(false, false, 0, 0.0);
		input.OverrideTurnSpeed(false, 0.0);
		input.OverrideHeading(false, 0.0);
		input.OverrideMovementSpeed(false, 0.0);
	}

	protected bool IsPrey(PlayerBase player)
	{
		return player && player.IsAlive() && !player.IsInVehicle();
	}

	protected PlayerBase FindPrey(float range)
	{
		PlayerBase closest;
		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);

		foreach (Man man : players)
		{
			PlayerBase player = PlayerBase.Cast(man);
			if (!IsPrey(player))
			{
				continue;
			}
			float distance = vector.Distance(GetPosition(), player.GetPosition());
			if (distance <= range)
			{
				range = distance;
				closest = player;
			}
		}
		return closest;
	}

	// True when the bear is somewhere in front of the player.
	protected bool CanSee(PlayerBase player)
	{
		vector toBear = GetPosition() - player.GetPosition();
		toBear[1] = 0;
		toBear.Normalize();
		vector facing = player.GetDirection();
		facing[1] = 0;
		facing.Normalize();
		return vector.Dot(facing, toBear) > 0.35;
	}

	// Moves the bear up into the closest tree and lets go. Returns false if there is no tree to use.
	protected bool DropOn(PlayerBase prey)
	{
		array<Object> objects = new array<Object>();
		vector preyPos = prey.GetPosition();
		GetGame().GetObjectsAtPosition3D(preyPos, TREE_RANGE, objects, NULL);

		Object tree;
		float closest = TREE_RANGE;
		foreach (Object candidate : objects)
		{
			if (!candidate || !candidate.IsTree())
			{
				continue;
			}
			float distance = vector.Distance(candidate.GetPosition(), preyPos);
			if (distance < closest)
			{
				closest = distance;
				tree = candidate;
			}
		}
		if (!tree)
		{
			return false;
		}

		vector away = preyPos - tree.GetPosition();
		away[1] = 0;
		if (away.Length() < 0.1)
		{
			away = "1 0 0";
		}
		away.Normalize();

		vector start = tree.GetPosition() + away * 1.2;
		start[1] = GetGame().SurfaceY(start[0], start[2]) + DROP_HEIGHT;

		m_KBPrey = prey;
		m_KBFallSpeed = 0;
		SetPosition(start);
		SetOrientation(Vector(away.VectorToAngles()[0], 0, 0));
		SetState(KB_EDropBearState.DROPPING);
		m_KBBrain.Run(FALL_STEP, this, "Fall", NULL, true);
		return true;
	}

	void Fall()
	{
		vector pos = GetPosition();
		if (!IsAlive())
		{
			m_KBBrain.Stop();
			return;
		}

		if (m_KBPrey)
		{
			vector toPrey = m_KBPrey.GetPosition() - pos;
			toPrey[1] = 0;
			if (toPrey.Length() > 0.5)
			{
				toPrey.Normalize();
				pos = pos + toPrey * 4.0 * FALL_STEP;
			}
		}

		m_KBFallSpeed += 9.8 * FALL_STEP;
		pos[1] = pos[1] - m_KBFallSpeed * FALL_STEP;
		m_KBStateTime += FALL_STEP;

		float ground = GetGame().SurfaceY(pos[0], pos[2]);
		if (pos[1] > ground && m_KBStateTime < 3.0)
		{
			SetPosition(pos);
			return;
		}

		pos[1] = ground;
		SetPosition(pos);
		m_KBBrain.Run(THINK_STEP, this, "Think", NULL, true);

		if (IsPrey(m_KBPrey) && vector.Distance(pos, m_KBPrey.GetPosition()) <= LANDING_RANGE)
		{
			Claw(m_KBPrey);
			m_KBSwipeWait = 1.0;
			m_KBRetreatTime = RETREAT_TIME;
		}
		StartChase(m_KBPrey);
	}

	protected void Claw(PlayerBase prey)
	{
		// Blocking works the same way as it does against the infected.
		string component = "dmgZone_torso";
		string ammo = "MeleeWolf";
		if (prey.GetMeleeFightLogic() && prey.GetMeleeFightLogic().IsInBlock())
		{
			float angle = Math.RAD2DEG * Math.AbsFloat(Math3D.AngleFromPosition(prey.GetPosition(), MiscGameplayFunctions.GetHeadingVector(prey), GetPosition()));
			if (angle <= GameConstants.AI_MAX_BLOCKABLE_ANGLE)
			{
				component = prey.GetHitComponentForAI();
				ammo = "Dummy_Light";
			}
		}
		DamageSystem.CloseCombatDamageName(this, prey, component, ammo, prey.ModelToWorld(prey.GetDefaultHitPosition()));
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

		if (!GetGame().IsServer() || !IsAlive() || !source || m_KBState == KB_EDropBearState.DROPPING || m_KBState == KB_EDropBearState.CHASING)
		{
			return;
		}
		PlayerBase attacker = PlayerBase.Cast(source.GetHierarchyRootPlayer());
		if (IsPrey(attacker) && vector.Distance(GetPosition(), attacker.GetPosition()) <= GIVE_UP_RANGE)
		{
			StartChase(attacker);
		}
	}

	// The body is left where the bear is, so one shot out of the air has to reach the ground first.
	override void DeathUpdate()
	{
		vector pos = GetPosition();
		pos[1] = GetGame().SurfaceRoadY(pos[0], pos[2]);
		if (pos[1] < GetPosition()[1])
		{
			SetPosition(pos);
		}
		super.DeathUpdate();
	}

	// --- client ---

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		OnStateChanged();
	}

	protected void OnStateChanged()
	{
		if (m_KBState == m_KBStateSeen || GetGame().IsDedicatedServer())
		{
			return;
		}
		m_KBStateSeen = m_KBState;

		if (m_KBState == KB_EDropBearState.DROPPING)
		{
			PlayAnimalSound("KB_DropBear_Shriek_SoundSet");
		}
		else if (m_KBState == KB_EDropBearState.CHASING)
		{
			Growl();
			ScheduleCall();
		}
	}

	protected void Growl()
	{
		if (Math.RandomInt(0, 2) == 0)
		{
			PlayAnimalSound("KB_DropBear_Growl1_SoundSet");
		}
		else
		{
			PlayAnimalSound("KB_DropBear_Growl2_SoundSet");
		}
	}

	override protected void PlayHurtSound()
	{
		Growl();
	}

	// It stays quiet unless it is after someone. Koalas bellow, so a quiet one is worth a second look.
	override protected void ScheduleCall()
	{
		float delay = 5.0;
		if (m_KBState == KB_EDropBearState.CHASING)
		{
			delay = Math.RandomFloat(3.0, 6.0);
		}
		m_KBCallTimer.Run(delay, this, "OnCallTimer", NULL, false);
	}

	override void OnCallTimer()
	{
		if (!IsAlive())
		{
			return;
		}
		if (m_KBState == KB_EDropBearState.CHASING)
		{
			Growl();
		}
		ScheduleCall();
	}
}
