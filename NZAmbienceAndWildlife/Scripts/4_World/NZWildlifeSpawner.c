class NZWildlifeRule
{
	string Name;
	ref array<string> ClassNames = new array<string>();
	string Where;			// forest, deepforest, rural, open or beach
	int MaxOnServer;		// 0 turns this animal off
	int MaxNearby;			// most within NearbyDistance of a player
	float NearbyDistance;
	int GroupMin;
	int GroupMax;
	float CheckSeconds;		// time between rolls
	int DayChance;			// percent, per roll
	int NightChance;
	int NightStart;			// hour, 0 to 23
	int NightEnd;
	float MinHeight;		// metres above sea level
	float MinDistance;		// metres from every player
	float MaxDistance;		// metres from the player it spawns around
}

class NZWildlifeSettings
{
	string MapName;
	ref array<ref NZWildlifeRule> Animals = new array<ref NZWildlifeRule>();
}

// Spawns the animals near players and takes them away once everyone has left. It finds out which map
// is loaded and keeps a settings file for each, so nothing in the mission has to be set up. Server only.
class NZWildlifeSpawner
{
	static const string FOLDER = "$profile:Keybro";
	static const float TICK = 5.0;
	static const float MIN_CHECK_SECONDS = 10.0;
	static const float REMOVE_DISTANCE = 1000.0;
	static const float REMOVE_DISTANCE_OFF_HOURS = 100.0;	// far enough that nobody sees it vanish
	static const int TRIES = 20;

	protected ref NZWildlifeSettings m_Settings;
	protected ref array<ref array<EntityAI>> m_Alive = new array<ref array<EntityAI>>();
	protected ref array<float> m_Waits = new array<float>();
	protected float m_Tick = TICK;

	void NZWildlifeSpawner()
	{
		LoadSettings();
		foreach (NZWildlifeRule rule : m_Settings.Animals)
		{
			m_Alive.Insert(new array<EntityAI>());
			float wait = MIN_CHECK_SECONDS;
			if (rule)
			{
				wait = Math.Max(rule.CheckSeconds, MIN_CHECK_SECONDS);
				LeaveToMission(rule);
			}
			m_Waits.Insert(wait);
		}
	}

	protected void LoadSettings()
	{
		string mapName = NZWildlifePlaces.MapName();
		string file = FOLDER + "/KeybrosNZWildlife_" + mapName + ".json";
		string error;
		Print("[KeybrosNZWildlife] Map: " + mapName + ". Settings: " + file);

		if (FileExist(file))
		{
			m_Settings = new NZWildlifeSettings();
			if (JsonFileLoader<NZWildlifeSettings>.LoadFile(file, m_Settings, error) && m_Settings && m_Settings.Animals && m_Settings.Animals.Count() > 0)
			{
				return;
			}
			Print("[KeybrosNZWildlife] Using the default settings. " + error);
			AddDefaults(mapName);
			return;
		}

		AddDefaults(mapName);
		if (!FileExist(FOLDER))
		{
			MakeDirectory(FOLDER);
		}
		if (!JsonFileLoader<NZWildlifeSettings>.SaveFile(file, m_Settings, error))
		{
			Print("[KeybrosNZWildlife] Can't write the settings file. " + error);
		}
	}

	protected void AddDefaults(string mapName)
	{
		m_Settings = new NZWildlifeSettings();
		m_Settings.MapName = mapName;

		float kakapoHeight;
		float tahrHeight;
		switch (mapName)
		{
			case "chernarusplus":
				kakapoHeight = 280;
				tahrHeight = 220;
				break;
			case "enoch":
				kakapoHeight = 280;
				tahrHeight = 330;
				break;
			case "nasdara":
				kakapoHeight = 250;
				tahrHeight = 280;
				break;
			default:
				kakapoHeight = NZWildlifePlaces.HighGround(0.4);
				tahrHeight = NZWildlifePlaces.HighGround(0.3);
				break;
		}

		NZWildlifeRule rule = AddRule("Kiwi", "Animal_KiwiDE", "forest", 60, 4, 360);
		SetGroup(rule, 1, 2, 120, 320, 0);
		SetTimes(rule, 30, 0, 20, 21, 5);

		rule = AddRule("Possum", "Animal_PossumDE", "forest", 100, 6, 300);
		SetGroup(rule, 1, 3, 50, 250, 0);
		SetTimes(rule, 30, 0, 40, 19, 6);

		rule = AddRule("Weka", "Animal_WekaDE", "rural", 80, 3, 300);
		SetGroup(rule, 1, 3, 60, 260, 0);
		SetTimes(rule, 60, 10, 40, 18, 6);

		rule = AddRule("Kakapo", "Animal_KakapoDE", "forest", 3, 3, 300);
		SetGroup(rule, 1, 1, 50, 250, kakapoHeight);
		SetTimes(rule, 60, 20, 20, 19, 6);

		rule = AddRule("Moa", "Animal_MoaDE", "deepforest", 8, 2, 750);
		SetGroup(rule, 1, 2, 200, 600, 0);
		SetTimes(rule, 300, 5, 10, 19, 6);

		rule = AddRule("Tahr", "Animal_TahrDE", "rural", 20, 5, 800);
		SetGroup(rule, 3, 5, 150, 400, tahrHeight);
		SetTimes(rule, 120, 25, 25, 19, 6);

		rule = AddRule("Kunekune", "Animal_KunekuneDE_Spotted", "open", 20, 4, 600);
		rule.ClassNames.Insert("Animal_KunekuneDE_BlackTan");
		rule.ClassNames.Insert("Animal_KunekuneDE_Brown");
		SetGroup(rule, 2, 4, 100, 300, 0);
		SetTimes(rule, 120, 25, 15, 19, 6);

		rule = AddRule("Korora", "Animal_KororaDE", "beach", 24, 8, 500);
		SetGroup(rule, 5, 8, 50, 250, 0);
		SetTimes(rule, 60, 30, 30, 19, 6);
	}

	protected NZWildlifeRule AddRule(string name, string className, string where, int maxOnServer, int maxNearby, float nearbyDistance)
	{
		NZWildlifeRule rule = new NZWildlifeRule();
		rule.Name = name;
		rule.ClassNames.Insert(className);
		rule.Where = where;
		rule.MaxOnServer = maxOnServer;
		rule.MaxNearby = maxNearby;
		rule.NearbyDistance = nearbyDistance;
		m_Settings.Animals.Insert(rule);
		return rule;
	}

	protected void SetGroup(NZWildlifeRule rule, int groupMin, int groupMax, float minDistance, float maxDistance, float minHeight)
	{
		rule.GroupMin = groupMin;
		rule.GroupMax = groupMax;
		rule.MinDistance = minDistance;
		rule.MaxDistance = maxDistance;
		rule.MinHeight = minHeight;
	}

	protected void SetTimes(NZWildlifeRule rule, float checkSeconds, int dayChance, int nightChance, int nightStart, int nightEnd)
	{
		rule.CheckSeconds = checkSeconds;
		rule.DayChance = dayChance;
		rule.NightChance = nightChance;
		rule.NightStart = nightStart;
		rule.NightEnd = nightEnd;
	}

	// Older setups spawn these three from territory files in the mission. Spawning them here as well would double them up.
	protected void LeaveToMission(NZWildlifeRule rule)
	{
		string animal = rule.Name;
		animal.ToLower();
		if (animal != "tahr" && animal != "kunekune" && animal != "korora")
		{
			return;
		}
		string file = "$mission:custom/" + animal + "_territories.xml";
		if (FileExist(file))
		{
			rule.MaxOnServer = 0;
			Print("[KeybrosNZWildlife] " + rule.Name + " is left to " + file + ". Take that setup out to use the settings file.");
		}
	}

	void Update(float timeslice)
	{
		m_Tick -= timeslice;
		if (m_Tick > 0)
		{
			return;
		}
		m_Tick = TICK;

		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);

		for (int i = 0; i < m_Settings.Animals.Count(); i++)
		{
			m_Waits.Set(i, m_Waits.Get(i) - TICK);
			NZWildlifeRule rule = m_Settings.Animals.Get(i);
			if (!rule || m_Waits.Get(i) > 0)
			{
				continue;
			}
			m_Waits.Set(i, Math.Max(rule.CheckSeconds, MIN_CHECK_SECONDS));
			CleanUp(rule, m_Alive.Get(i), players);
			TrySpawn(rule, m_Alive.Get(i), players);
		}
	}

	protected void CleanUp(NZWildlifeRule rule, array<EntityAI> alive, array<Man> players)
	{
		float removeDistance = REMOVE_DISTANCE;
		if (ChanceNow(rule) <= 0)
		{
			removeDistance = REMOVE_DISTANCE_OFF_HOURS;
		}

		for (int i = alive.Count() - 1; i >= 0; i--)
		{
			EntityAI entity = alive.Get(i);
			if (entity && entity.IsAlive() && ClosestPlayer(entity.GetPosition(), players) > removeDistance)
			{
				Animal_KakapoDE kakapo = Animal_KakapoDE.Cast(entity);
				if (kakapo)
				{
					kakapo.DropStolenItemOnGround(false);
				}
				GetGame().ObjectDelete(entity);
				entity = null;
			}
			if (!entity || !entity.IsAlive())
			{
				alive.Remove(i);
			}
		}
	}

	protected void TrySpawn(NZWildlifeRule rule, array<EntityAI> alive, array<Man> players)
	{
		int room = rule.MaxOnServer - alive.Count();
		if (room <= 0 || players.Count() == 0 || !rule.ClassNames || rule.ClassNames.Count() == 0 || Math.RandomInt(0, 100) >= ChanceNow(rule))
		{
			return;
		}

		Man player = players.GetRandomElement();
		if (!player || !player.IsAlive())
		{
			return;
		}

		vector centre = player.GetPosition();
		room = Math.Min(room, rule.MaxNearby - CountNear(centre, alive, rule.NearbyDistance));
		if (room <= 0)
		{
			return;
		}

		int groupMin = Math.Max(rule.GroupMin, 1);
		int group = Math.Min(Math.RandomIntInclusive(groupMin, Math.Max(rule.GroupMax, groupMin)), room);
		float reach = Math.Max(rule.MaxDistance, rule.MinDistance + 1.0);

		for (int attempt = 0; attempt < TRIES; attempt++)
		{
			float angle = Math.RandomFloat(0, Math.PI2);
			float distance = Math.RandomFloat(rule.MinDistance, reach);
			float x = centre[0] + Math.Cos(angle) * distance;
			float z = centre[2] + Math.Sin(angle) * distance;
			vector pos = Vector(x, GetGame().SurfaceY(x, z), z);
			if (pos[1] < rule.MinHeight || ClosestPlayer(pos, players) < rule.MinDistance || !NZWildlifePlaces.Fits(rule.Where, x, z))
			{
				continue;
			}

			SpawnOne(rule, pos, alive);
			for (int member = 1; member < group; member++)
			{
				float mx = x + Math.RandomFloat(-8.0, 8.0);
				float mz = z + Math.RandomFloat(-8.0, 8.0);
				if (NZWildlifePlaces.IsWater(mx, mz))
				{
					mx = x;
					mz = z;
				}
				SpawnOne(rule, Vector(mx, GetGame().SurfaceY(mx, mz), mz), alive);
			}
			return;
		}
	}

	protected void SpawnOne(NZWildlifeRule rule, vector pos, array<EntityAI> alive)
	{
		string className = rule.ClassNames.GetRandomElement();
		int flags = ECE_PLACE_ON_SURFACE;
		// These three move by their own script and were made to run without the game's animal AI.
		if (className != "Animal_KiwiDE" && className != "Animal_PossumDE" && className != "Animal_WekaDE")
		{
			flags = flags | ECE_INITAI;
		}
		EntityAI animal = EntityAI.Cast(GetGame().CreateObjectEx(className, pos, flags));
		if (animal)
		{
			alive.Insert(animal);
		}
	}

	protected int ChanceNow(NZWildlifeRule rule)
	{
		int year, month, day, hour, minute;
		GetGame().GetWorld().GetDate(year, month, day, hour, minute);

		bool isNight;
		if (rule.NightStart > rule.NightEnd)
		{
			isNight = hour >= rule.NightStart || hour < rule.NightEnd;
		}
		else
		{
			isNight = hour >= rule.NightStart && hour < rule.NightEnd;
		}

		if (isNight)
		{
			return rule.NightChance;
		}
		return rule.DayChance;
	}

	protected int CountNear(vector pos, array<EntityAI> alive, float distance)
	{
		int count = 0;
		foreach (EntityAI entity : alive)
		{
			if (entity && vector.Distance(pos, entity.GetPosition()) < distance)
			{
				count++;
			}
		}
		return count;
	}

	protected float ClosestPlayer(vector pos, array<Man> players)
	{
		float closest = 100000;
		foreach (Man player : players)
		{
			if (player)
			{
				closest = Math.Min(closest, vector.Distance(pos, player.GetPosition()));
			}
		}
		return closest;
	}
}
