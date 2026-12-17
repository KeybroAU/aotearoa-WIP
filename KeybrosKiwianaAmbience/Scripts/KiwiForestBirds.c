modded class MissionGameplay
{
	protected float m_KiwiBirdTimer = 0;
	protected float m_KiwiNextCheck = 10.0;
	protected EffectSound m_NZBirdSound;

	protected float m_NZAmbienceTimer = 0;
	protected EffectSound m_NZForestAmbience;

	protected bool IsNZForestSurface(float x, float z)
	{
		string surface;
		GetGame().SurfaceGetType(x, z, surface);
		surface.ToLower();
		return (surface.Contains("forest") || surface.Contains("conifer") || surface.Contains("broadleaf") || surface.Contains("cp_leaves"));
	}

	protected bool FindNearestNZForestPos(vector playerPos, out vector bestPos)
	{
		if (IsNZForestSurface(playerPos[0], playerPos[2]))
		{
			bestPos = playerPos + "0 2.5 0";
			return true;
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
				if (IsNZForestSurface(sx, sz))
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
		if (!IsNZForestSurface(pos[0], pos[2]))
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
	protected ref array<Object> m_ActiveKiwisDE;
	protected ref array<Object> m_ActivePossumsDE;
	protected float m_NZWildlifeAccum = 0;

	override void OnInit()
	{
		super.OnInit();
		m_ActiveKiwisDE = new array<Object>();
		m_ActivePossumsDE = new array<Object>();
	}

	override void OnUpdate(float timeslice)
	{
		super.OnUpdate(timeslice);

		m_NZWildlifeAccum += timeslice;
		if (m_NZWildlifeAccum >= 30.0)
		{
			m_NZWildlifeAccum = 0;
			UpdateKiwiDENightSpawns();
			UpdatePossumDENightSpawns();
		}
	}

	protected void PruneNZWildlife()
	{
		if (!m_ActiveKiwisDE)
		{
			m_ActiveKiwisDE = new array<Object>();
		}
		if (!m_ActivePossumsDE)
		{
			m_ActivePossumsDE = new array<Object>();
		}

		for (int k = m_ActiveKiwisDE.Count() - 1; k >= 0; k--)
		{
			EntityAI kiwi = EntityAI.Cast(m_ActiveKiwisDE.Get(k));
			if (!kiwi || !kiwi.IsAlive())
			{
				m_ActiveKiwisDE.Remove(k);
			}
		}

		for (int p = m_ActivePossumsDE.Count() - 1; p >= 0; p--)
		{
			EntityAI possum = EntityAI.Cast(m_ActivePossumsDE.Get(p));
			if (!possum || !possum.IsAlive())
			{
				m_ActivePossumsDE.Remove(p);
			}
		}
	}

	protected bool IsNZForestOrBushSurface(float x, float z)
	{
		string surfType;
		GetGame().SurfaceGetType(x, z, surfType);
		surfType.ToLower();
		return (surfType.Contains("conifer") || surfType.Contains("broadleaf") || surfType.Contains("forest") || surfType.Contains("cp_leaves"));
	}

	void UpdateKiwiDENightSpawns()
	{
		PruneNZWildlife();

		int year, month, day, hour, minute;
		GetGame().GetWorld().GetDate(year, month, day, hour, minute);

		bool isNight = (hour >= 21 || hour < 5);
		if (!isNight) return;

		if (m_ActiveKiwisDE.Count() >= 60) return;

		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);
		if (players.Count() == 0) return;

		if (Math.RandomFloat01() > 0.20) return;

		Man randomPlayer = players.GetRandomElement();
		if (!randomPlayer || !randomPlayer.IsAlive()) return;

		vector pPos = randomPlayer.GetPosition();

		int nearbyCount = 0;
		for (int i = 0; i < m_ActiveKiwisDE.Count(); i++)
		{
			if (m_ActiveKiwisDE.Get(i) && vector.Distance(pPos, m_ActiveKiwisDE.Get(i).GetPosition()) < 360.0)
			{
				nearbyCount++;
			}
		}
		if (nearbyCount >= 4) return;

		int spawnGoal = Math.RandomIntInclusive(1, 2);
		int spawned = 0;

		for (int attempt = 0; attempt < 8; attempt++)
		{
			if (spawned >= spawnGoal || m_ActiveKiwisDE.Count() >= 60) break;

			float angle = Math.RandomFloat(0, Math.PI2);
			float dist = Math.RandomFloat(120.0, 320.0);
			float sx = pPos[0] + Math.Cos(angle) * dist;
			float sz = pPos[2] + Math.Sin(angle) * dist;

			if (IsNZForestOrBushSurface(sx, sz))
			{
				float sy = GetGame().SurfaceY(sx, sz);
				vector spawnPos = Vector(sx, sy, sz);
				EntityAI kiwi = EntityAI.Cast(GetGame().CreateObjectEx("Animal_KiwiDE", spawnPos, ECE_PLACE_ON_SURFACE));
				if (kiwi)
				{
					m_ActiveKiwisDE.Insert(kiwi);
					spawned++;
				}
			}
		}
	}

	void UpdatePossumDENightSpawns()
	{
		PruneNZWildlife();

		int year, month, day, hour, minute;
		GetGame().GetWorld().GetDate(year, month, day, hour, minute);

		bool isNight = (hour >= 19 || hour < 6);
		if (!isNight) return;

		if (m_ActivePossumsDE.Count() >= 100) return;

		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);
		if (players.Count() == 0) return;

		if (Math.RandomFloat01() > 0.40) return;

		Man randomPlayer = players.GetRandomElement();
		if (!randomPlayer || !randomPlayer.IsAlive()) return;

		vector pPos = randomPlayer.GetPosition();

		int nearbyCount = 0;
		for (int i = 0; i < m_ActivePossumsDE.Count(); i++)
		{
			if (m_ActivePossumsDE.Get(i) && vector.Distance(pPos, m_ActivePossumsDE.Get(i).GetPosition()) < 300.0)
			{
				nearbyCount++;
			}
		}
		if (nearbyCount >= 6) return;

		int spawnGoal = Math.RandomIntInclusive(1, 3);
		int spawned = 0;

		for (int attempt = 0; attempt < 10; attempt++)
		{
			if (spawned >= spawnGoal || m_ActivePossumsDE.Count() >= 100) break;

			float angle = Math.RandomFloat(0, Math.PI2);
			float dist = Math.RandomFloat(50.0, 250.0);
			float sx = pPos[0] + Math.Cos(angle) * dist;
			float sz = pPos[2] + Math.Sin(angle) * dist;

			if (IsNZForestOrBushSurface(sx, sz))
			{
				float sy = GetGame().SurfaceY(sx, sz);
				vector spawnPos = Vector(sx, sy, sz);
				EntityAI possum = EntityAI.Cast(GetGame().CreateObjectEx("Animal_PossumDE", spawnPos, ECE_PLACE_ON_SURFACE));
				if (possum)
				{
					m_ActivePossumsDE.Insert(possum);
					spawned++;
				}
			}
		}
	}
}
