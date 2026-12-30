modded class MissionGameplay
{
	protected float m_KiwiBirdTimer = 0;
	protected float m_KiwiNextCheck = 10.0;
	protected EffectSound m_NZBirdSound;

	protected float m_NZAmbienceTimer = 0;
	protected EffectSound m_NZForestAmbience;

	protected bool FindNearestNZForestPos(vector playerPos, out vector bestPos)
	{
		if (NZWildlifePlaces.IsForest(playerPos[0], playerPos[2]))
		{
			bestPos = playerPos + "0 2.5 0";
			return true;
		}
		if (!NZWildlifePlaces.HasForestSurfaces())
		{
			// Counting trees at all the spots below would be too slow to do every two seconds.
			return false;
		}

		float radii[4] = {25.0, 55.0, 85.0, 115.0};
		for (int r = 0; r < 4; r++)
		{
			float dist = radii[r];
			for (int a = 0; a < 12; a++)
			{
				float angle = (Math.PI2 / 12.0) * a;
				float sx = playerPos[0] + Math.Cos(angle) * dist;
				float sz = playerPos[2] + Math.Sin(angle) * dist;
				if (NZWildlifePlaces.IsForest(sx, sz))
				{
					float sy = GetGame().SurfaceY(sx, sz) + 2.5;
					bestPos = Vector(sx, sy, sz);
					return true;
				}
			}
		}

		return false;
	}

	protected void UpdateNZForestAmbience(PlayerBase player, bool isNight)
	{
		vector forestPos;
		bool nearForest = (!isNight && FindNearestNZForestPos(player.GetPosition(), forestPos));

		if (nearForest)
		{
			if (!m_NZForestAmbience || !m_NZForestAmbience.IsSoundPlaying())
			{
				m_NZForestAmbience = SEffectManager.PlaySound("KiwiDE_ForestAmbience_SoundSet", forestPos, 1.5, 1.5, true);
				if (m_NZForestAmbience)
				{
					m_NZForestAmbience.SetSoundAutodestroy(false);
				}
			}
			else
			{
				m_NZForestAmbience.SetPosition(forestPos);
			}
		}
		else if (m_NZForestAmbience)
		{
			if (m_NZForestAmbience.IsSoundPlaying())
			{
				m_NZForestAmbience.SoundStop();
			}
			m_NZForestAmbience = null;
		}
	}

	override void OnUpdate(float timeslice)
	{
		super.OnUpdate(timeslice);

		PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());
		if (!player || !player.IsAlive())
		{
			if (m_NZForestAmbience)
			{
				m_NZForestAmbience.SoundStop();
				m_NZForestAmbience = null;
			}
			return;
		}

		int year, month, day, hour, minute;
		GetGame().GetWorld().GetDate(year, month, day, hour, minute);
		bool isNight = (hour >= 20 || hour < 5);

		m_NZAmbienceTimer += timeslice;
		if (m_NZAmbienceTimer >= 2.0)
		{
			m_NZAmbienceTimer = 0;
			UpdateNZForestAmbience(player, isNight);
		}

		m_KiwiBirdTimer += timeslice;
		if (m_KiwiBirdTimer < m_KiwiNextCheck)
		{
			return;
		}

		m_KiwiBirdTimer = 0;
		m_KiwiNextCheck = Math.RandomFloat(22.0, 40.0);

		vector pos = player.GetPosition();
		if (!NZWildlifePlaces.IsForest(pos[0], pos[2]))
		{
			return;
		}

		if (Math.RandomFloat01() > 0.75)
		{
			return;
		}

		float birdAngle = Math.RandomFloat(0, Math.PI2);
		float birdDistance = Math.RandomFloat(18.0, 38.0);
		float heightOffset = 4.5;
		string chosenSound;

		if (isNight)
		{
			heightOffset = 1.0;
			int nightPick = Math.RandomInt(0, 3);
			if (nightPick == 0)
			{
				chosenSound = "KiwiDE_KiwiScream1_SoundSet";
			}
			else if (nightPick == 1)
			{
				chosenSound = "KiwiDE_KiwiScream2_SoundSet";
			}
			else
			{
				chosenSound = "KiwiDE_KiwiChirp_SoundSet";
			}
		}
		else
		{
			int dayPick = Math.RandomInt(0, 3);
			if (dayPick == 0)
			{
				chosenSound = "KiwiDE_Tui_SoundSet";
			}
			else if (dayPick == 1)
			{
				chosenSound = "KiwiDE_Bellbird_SoundSet";
			}
			else
			{
				chosenSound = "KiwiDE_Kea_SoundSet";
			}
		}

		vector soundPos = pos + Vector(Math.Cos(birdAngle) * birdDistance, heightOffset, Math.Sin(birdAngle) * birdDistance);

		if (m_NZBirdSound && m_NZBirdSound.IsSoundPlaying())
		{
			m_NZBirdSound.SoundStop();
		}

		m_NZBirdSound = SEffectManager.PlaySound(chosenSound, soundPos);
		if (m_NZBirdSound)
		{
			m_NZBirdSound.SetSoundAutodestroy(true);
		}
	}
}
modded class MissionServer
{
	protected ref NZWildlifeSpawner m_NZWildlife;

	override void OnInit()
	{
		super.OnInit();
		m_NZWildlife = new NZWildlifeSpawner();
	}

	override void OnUpdate(float timeslice)
	{
		super.OnUpdate(timeslice);

		if (m_NZWildlife)
		{
			m_NZWildlife.Update(timeslice);
		}
	}
}
