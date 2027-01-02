// Which fish bite, where and when. The first number for each fish is how common it is next to the others in
// the same water.

class KB_YieldFish : YieldItemGenericFish
{
	static bool IsNight()
	{
		float hour = g_Game.GetDayTime();
		return hour >= 20 || hour < 6;
	}
}

// A third as common at night.
class KB_YieldFishDay : KB_YieldFish
{
	override int GetYieldWeight(CatchingContextBase ctx)
	{
		if (IsNight())
			return Math.Max(1, m_BaseWeight / 3);
		return m_BaseWeight;
	}
}

// Four times as common at night.
class KB_YieldFishNight : KB_YieldFish
{
	override int GetYieldWeight(CatchingContextBase ctx)
	{
		if (IsNight())
			return m_BaseWeight * 4;
		return m_BaseWeight;
	}
}

class KB_FishCatching
{
	// Runs the same on the server and on every player's game: both work out the catch for themselves, so the
	// list and its order have to match.
	static void AddTo(CatchYieldBank bank, string world)
	{
		if (!bank)
			return;

		// Already in this list. The name needs a variable: Hash() on plain text in quotes doesn't compile.
		string kahawai = "KB_Kahawai";
		if (bank.GetYieldsMap() && bank.GetYieldsMap().Contains(kahawai.Hash()))
			return;

		int sea = AnimalCatchingConstants.MASK_ENVIRO_SEA;
		int lake = AnimalCatchingConstants.MASK_ENVIRO_POND;
		int rod = AnimalCatchingConstants.MASK_METHOD_ROD;
		int rodOrNet = rod | AnimalCatchingConstants.MASK_METHOD_FISHTRAP_LARGE;

		// New Zealand gets its own fish only. Other maps keep theirs and get these as well.
		if (world == "aotearoa")
		{
			bank.UnregisterYieldItem("Mackerel");
			bank.UnregisterYieldItem("Carp");
		}

		bank.RegisterYieldItem(new KB_YieldFish(40, "KB_Kahawai", sea, rodOrNet));
		bank.RegisterYieldItem(new KB_YieldFish(34, "KB_Snapper", sea, rodOrNet));
		bank.RegisterYieldItem(new KB_YieldFishDay(30, "KB_BlueCod", sea, rodOrNet));
		bank.RegisterYieldItem(new KB_YieldFishDay(26, "KB_Tarakihi", sea, rodOrNet));
		bank.RegisterYieldItem(new KB_YieldFish(26, "KB_RedGurnard", sea, rodOrNet));
		bank.RegisterYieldItem(new KB_YieldFishDay(10, "KB_Kingfish", sea, rod));
		bank.RegisterYieldItem(new KB_YieldFishNight(8, "KB_Hoki", sea, rodOrNet));

		bank.RegisterYieldItem(new KB_YieldFish(40, "KB_RainbowTrout", lake, rodOrNet));
		bank.RegisterYieldItem(new KB_YieldFish(34, "KB_BrownTrout", lake, rodOrNet));
		bank.RegisterYieldItem(new KB_YieldFishNight(14, "KB_LongfinEel", lake, rodOrNet));
	}
}
