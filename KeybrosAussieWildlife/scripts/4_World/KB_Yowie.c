// Runs on the infected's body and brain, so it hears, sees, chases and vaults like they do. The bear
// attacks and the health are in config.cpp.
class Animal_KB_Yowie extends ZombieMaleBase
{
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
