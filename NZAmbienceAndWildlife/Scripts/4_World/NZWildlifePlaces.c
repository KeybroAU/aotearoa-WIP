// Works out what kind of place a spot is, on whichever map the server or player has loaded.
class NZWildlifePlaces
{
	static const float TREE_RADIUS = 20.0;
	static const int TREES_IN_FOREST = 4;
	static const float WATER_REACH = 25.0;
	static const float SEA_BEACH_HEIGHT = 3.2;
	static const float BANK_HEIGHT = 4.0;

	static string MapName()
	{
		string mapName;
		GetGame().GetWorldName(mapName);
		mapName.ToLower();
		return mapName;
	}

	// Chernarus and Livonia name their forest floor. Nasdara and other maps may not, so trees are counted there too.
	static bool HasForestSurfaces()
	{
		string mapName = MapName();
		return mapName == "chernarusplus" || mapName == "enoch";
	}

	static string SurfaceAt(float x, float z)
	{
		string surface;
		GetGame().SurfaceGetType(x, z, surface);
		surface.ToLower();
		return surface;
	}

	static bool IsForest(float x, float z)
	{
		string surface = SurfaceAt(x, z);
		if (surface.Contains("forest") || surface.Contains("conifer") || surface.Contains("broadleaf") || surface.Contains("cp_leaves"))
		{
			return true;
		}
		return !HasForestSurfaces() && HasTrees(x, z);
	}

	protected static bool HasTrees(float x, float z)
	{
		array<Object> nearby = new array<Object>();
		GetGame().GetObjectsAtPosition(Vector(x, GetGame().SurfaceY(x, z), z), TREE_RADIUS, nearby, NULL);

		int trees = 0;
		foreach (Object obj : nearby)
		{
			if (obj && obj.IsTree())
			{
				trees++;
			}
		}
		return trees >= TREES_IN_FOREST;
	}

	// Livonia and Nasdara have lakes but no sea, so both count.
	static bool IsWater(float x, float z)
	{
		return GetGame().SurfaceIsSea(x, z) || GetGame().SurfaceIsPond(x, z);
	}

	static bool IsPaved(float x, float z)
	{
		string surface = SurfaceAt(x, z);
		return surface.Contains("asphalt") || surface.Contains("concrete") || surface.Contains("cobble") || surface.Contains("pave") || surface.Contains("road") || surface.Contains("rail");
	}

	static bool Fits(string place, float x, float z)
	{
		if (IsWater(x, z))
		{
			return false;
		}
		switch (place)
		{
			case "forest":
				return IsForest(x, z);
			case "deepforest":
				return IsForest(x, z) && IsForest(x + 35.0, z) && IsForest(x - 35.0, z) && IsForest(x, z + 35.0) && IsForest(x, z - 35.0);
			case "rural":
				return !IsPaved(x, z) && !HasBuildings(x, z);
			case "open":
				return !IsPaved(x, z) && !IsForest(x, z) && !HasBuildings(x, z);
			case "beach":
				return !IsPaved(x, z) && IsBeach(x, z);
		}
		return false;
	}

	protected static bool HasBuildings(float x, float z)
	{
		array<Object> nearby = new array<Object>();
		GetGame().GetObjectsAtPosition3D(Vector(x, GetGame().SurfaceY(x, z), z), 45.0, nearby, NULL);
		foreach (Object obj : nearby)
		{
			if (obj && obj.IsBuilding())
			{
				return true;
			}
		}
		return false;
	}

	protected static bool IsBeach(float x, float z)
	{
		float height = GetGame().SurfaceY(x, z);
		for (int i = 0; i < 8; i++)
		{
			float angle = (Math.PI2 / 8.0) * i;
			float wx = x + Math.Cos(angle) * WATER_REACH;
			float wz = z + Math.Sin(angle) * WATER_REACH;
			if (GetGame().SurfaceIsSea(wx, wz) && height <= SEA_BEACH_HEIGHT)
			{
				return true;
			}
			if (GetGame().SurfaceIsPond(wx, wz) && height - GetGame().SurfaceY(wx, wz) <= BANK_HEIGHT)
			{
				return true;
			}
		}
		return false;
	}

	// The height that only the given share of the map's land is above.
	static float HighGround(float share)
	{
		float size = GetGame().GetWorld().GetWorldSize();
		array<float> heights = new array<float>();
		for (int i = 0; i < 30; i++)
		{
			for (int j = 0; j < 30; j++)
			{
				float x = size * (i + 0.5) / 30.0;
				float z = size * (j + 0.5) / 30.0;
				if (!GetGame().SurfaceIsSea(x, z))
				{
					heights.Insert(GetGame().SurfaceY(x, z));
				}
			}
		}
		if (heights.Count() == 0)
		{
			return 0;
		}
		heights.Sort();
		int index = Math.Floor((heights.Count() - 1) * (1.0 - share));
		return Math.Round(heights.Get(index));
	}
}
