// The fox's animations and brain with a koala on top. The slow walk and the clumsy run come from
// AmbientLife_KB_Koala in config.cpp.
class Animal_KB_Koala extends Animal_VulpesVulpes
{
	protected ref Timer m_KBCallTimer;
	protected EffectSound m_KBSound;

	override void EEInit()
	{
		super.EEInit();

		if (!GetGame().IsDedicatedServer())
		{
			m_KBCallTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			ScheduleCall();
		}
	}

	void ~Animal_KB_Koala()
	{
		if (m_KBCallTimer)
		{
			m_KBCallTimer.Stop();
		}
	}

	override void RegisterHitComponentsForAI()
	{
		m_DefaultHitComponent = "Zone_Chest";
		m_DefaultHitPositionComponent = "Pelvis";

		DayZAIHitComponentHelpers.RegisterHitComponent(m_HitComponentsForAI, "Zone_Head", 10);
		DayZAIHitComponentHelpers.RegisterHitComponent(m_HitComponentsForAI, "Zone_Chest", 60);
		DayZAIHitComponentHelpers.RegisterHitComponent(m_HitComponentsForAI, "Zone_Legs", 30);
	}

	override string GetDeadItemName()
	{
		return "KB_DeadKoala";
	}

	override string CaptureSound()
	{
		return "KB_Koala_Squeal_SoundSet";
	}

	override string ReleaseSound()
	{
		return "KB_Koala_Bellow_SoundSet";
	}

	override void EEHitByRemote(int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos)
	{
		super.EEHitByRemote(damageType, source, component, dmgZone, ammo, modelPos);
		PlayHurtSound();
	}

	// Client only from here down.
	protected void PlayHurtSound()
	{
		PlayAnimalSound("KB_Koala_Squeal_SoundSet");
	}

	protected void ScheduleCall()
	{
		m_KBCallTimer.Run(Math.RandomFloat(45.0, 150.0), this, "OnCallTimer", NULL, false);
	}

	void OnCallTimer()
	{
		if (IsAlive())
		{
			PlayAnimalSound("KB_Koala_Bellow_SoundSet");
			ScheduleCall();
		}
	}

	// One sound at a time, and it follows the animal.
	protected void PlayAnimalSound(string soundSet)
	{
		if (GetGame().IsDedicatedServer())
		{
			return;
		}
		if (m_KBSound && m_KBSound.IsSoundPlaying())
		{
			m_KBSound.SoundStop();
		}
		m_KBSound = SEffectManager.PlaySoundOnObject(soundSet, this);
		if (m_KBSound)
		{
			m_KBSound.SetSoundAutodestroy(true);
		}
	}
}
