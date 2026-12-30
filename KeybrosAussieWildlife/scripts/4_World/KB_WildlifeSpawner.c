class KB_WildlifeRule
{
	string ClassName;
	int MaxOnServer;		// 0 turns this animal off
	int ChancePerMinute;	// percent, rolled once a minute
	bool NightOnly;
	float MinDistance;		// metres from every player
	float MaxDistance;		// metres from the player it spawns around
	float Spacing;			// metres from the next one of its kind
}

class KB_WildlifeSettings
{
	ref array<ref KB_WildlifeRule> Animals = new array<ref KB_WildlifeRule>();
}

// Puts the animals in forest near players and takes them away again once everyone has left, so it
// works on any map without territory files. Server only.
class KB_WildlifeSpawner
{
	static const string SETTINGS_FILE = "$profile:KeybrosAussieWildlife.json";
	static const float CHECK_TIME = 60.0;
	static const float REMOVE_DISTANCE = 600.0;
	static const int TRIES = 16;

	protected ref KB_WildlifeSettings m_Settings;
	protected ref map<string, ref array<EntityAI>> m_Alive = new map<string, ref array<EntityAI>>();
	protected float m_Wait = CHECK_TIME;

	void KB_WildlifeSpawner()
	{
		LoadSettings();
	}

	protected void LoadSettings()
	{
		string error;
		m_Settings = new KB_WildlifeSettings();

		if (FileExist(SETTINGS_FILE))
		{
			if (JsonFileLoader<KB_WildlifeSettings>.LoadFile(SETTINGS_FILE, m_Settings, error) && m_Settings && m_Settings.Animals)
			{
				return;
			}
			Print("[KeybrosAussieWildlife] Using the default settings. " + error);
			m_Settings = new KB_WildlifeSettings();
			AddDefaults();
			return;
		}

		AddDefaults();
		if (!JsonFileLoader<KB_WildlifeSettings>.SaveFile(SETTINGS_FILE, m_Settings, error))
		{
			Print("[KeybrosAussieWildlife] Can't write the settings file. " + error);
		}
	}

	protected void AddDefaults()
	{
		AddRule("Animal_KB_Koala", 12, 40, false, 60, 160, 60);
		AddRule("Animal_KB_DropBear", 4, 12, false, 60, 140, 300);
		AddRule("Animal_KB_Yowie", 2, 8, true, 120, 220, 800);
	}

	protected void AddRule(string animal, int maxOnServer, int chance, bool nightOnly, float minDistance, float maxDistance, float spacing)
	{
		KB_WildlifeRule rule = new KB_WildlifeRule();
		rule.ClassName = animal;
		rule.MaxOnServer = maxOnServer;
		rule.ChancePerMinute = chance;
		rule.NightOnly = nightOnly;
		rule.MinDistance = minDistance;
		rule.MaxDistance = maxDistance;
		rule.Spacing = spacing;
		m_Settings.Animals.Insert(rule);
	}

	void Update(float timeslice)
	{
		m_Wait -= timeslice;
		if (m_Wait > 0)
		{
			return;
		}
		m_Wait = CHECK_TIME;

		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);

		foreach (KB_WildlifeRule rule : m_Settings.Animals)
		{
			if (!rule)
			{
				continue;
			}
			array<EntityAI> alive = CleanUp(rule.ClassName, players);
			if (players.Count() == 0 || alive.Count() >= rule.MaxOnServer || Math.RandomInt(0, 100) >= rule.ChancePerMinute)
			{
				continue;
			}
			if (rule.NightOnly && !GetGame().GetWorld().IsNight())
			{
				continue;
			}
			Spawn(rule, alive, players);
		}
	}

	protected array<EntityAI> CleanUp(string animal, array<Man> players)
	{
		array<EntityAI> alive;
		if (!m_Alive.Find(animal, alive))
		{
			alive = new array<EntityAI>();
			m_Alive.Insert(animal, alive);
		}

		for (int i = alive.Count() - 1; i >= 0; i--)
		{
			EntityAI entity = alive.Get(i);
			if (entity && ClosestPlayer(entity.GetPosition(), players) > REMOVE_DISTANCE)
			{
				GetGame().ObjectDelete(entity);
				entity = null;
			}
			if (!entity || !entity.IsAlive())
			{
				alive.Remove(i);
			}
		}
		return alive;
	}

	protected void Spawn(KB_WildlifeRule rule, array<EntityAI> alive, array<Man> players)
	{
		Man player = players.GetRandomElement();
		if (!player)
		{
			return;
		}

		vector centre = player.GetPosition();
		for (int i = 0; i < TRIES; i++)
		{
			float angle = Math.RandomFloat(0, Math.PI2);
			float distance = Math.RandomFloat(rule.MinDistance, rule.MaxDistance);
			vector pos = centre + Vector(Math.Cos(angle) * distance, 0, Math.Sin(angle) * distance);
			pos[1] = GetGame().SurfaceY(pos[0], pos[2]);

			if (!IsForest(pos) || ClosestPlayer(pos, players) < rule.MinDistance || IsCrowded(pos, alive, rule.Spacing))
			{
				continue;
			}

			EntityAI animal = EntityAI.Cast(GetGame().CreateObjectEx(rule.ClassName, pos, ECE_PLACE_ON_SURFACE | ECE_INITAI));
			if (animal)
			{
				animal.SetOrientation(Vector(Math.RandomFloat(0, 360), 0, 0));
				alive.Insert(animal);
			}
			return;
		}
	}

	protected bool IsForest(vector pos)
	{
		if (GetGame().SurfaceIsSea(pos[0], pos[2]) || GetGame().SurfaceIsPond(pos[0], pos[2]))
		{
			return false;
		}
		string surface;
		GetGame().SurfaceGetType(pos[0], pos[2], surface);
		surface.ToLower();
		return surface.Contains("forest") || surface.Contains("conifer") || surface.Contains("broadleaf") || surface.Contains("leaves");
	}

	protected bool IsCrowded(vector pos, array<EntityAI> alive, float spacing)
	{
		foreach (EntityAI entity : alive)
		{
			if (entity && vector.Distance(pos, entity.GetPosition()) < spacing)
			{
				return true;
			}
		}
		return false;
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
