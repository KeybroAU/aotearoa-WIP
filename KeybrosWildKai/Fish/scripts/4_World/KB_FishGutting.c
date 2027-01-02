// Gutting: hold a knife and the fish, like any other fish in the game. A kingfish gives four fillets, the rest two.
class KB_PrepareFish extends PrepareFish
{
	protected void SetFish(string fish, string fillet, int count)
	{
		InsertIngredient(0, fish, DayZPlayerConstants.CMD_ACTIONFB_ANIMALSKINNING, false);
		m_IngredientAddHealth[0] = 0;
		m_IngredientSetHealth[0] = -1;
		m_IngredientAddQuantity[0] = 0;
		m_IngredientDestroy[0] = true;

		for (int i = 0; i < count; i++)
		{
			AddResult(fillet);
			m_ResultSetFullQuantity[i] = false;
			m_ResultSetQuantity[i] = -1;
			m_ResultSetHealth[i] = -1;
			m_ResultInheritsHealth[i] = 0;
			m_ResultInheritsColor[i] = -1;
			m_ResultToInventory[i] = -2;
			m_ResultReplacesIngredient[i] = 0;
		}
	}
}

class KB_PrepareSnapper extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_Snapper", "KB_SnapperFillet", 2);
	}
}

class KB_PrepareBlueCod extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_BlueCod", "KB_BlueCodFillet", 2);
	}
}

class KB_PrepareHoki extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_Hoki", "KB_HokiFillet", 2);
	}
}

class KB_PrepareKahawai extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_Kahawai", "KB_KahawaiFillet", 2);
	}
}

class KB_PrepareKingfish extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_Kingfish", "KB_KingfishFillet", 4);
	}
}

class KB_PrepareTarakihi extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_Tarakihi", "KB_TarakihiFillet", 2);
	}
}

class KB_PrepareRedGurnard extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_RedGurnard", "KB_RedGurnardFillet", 2);
	}
}

class KB_PrepareBrownTrout extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_BrownTrout", "KB_BrownTroutFillet", 2);
	}
}

class KB_PrepareRainbowTrout extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_RainbowTrout", "KB_RainbowTroutFillet", 2);
	}
}

class KB_PrepareLongfinEel extends KB_PrepareFish
{
	override void Init()
	{
		super.Init();
		SetFish("KB_LongfinEel", "KB_LongfinEelFillet", 2);
	}
}

modded class PluginRecipesManagerBase
{
	override void RegisterRecipies()
	{
		super.RegisterRecipies();
		RegisterRecipe(new KB_PrepareSnapper);
		RegisterRecipe(new KB_PrepareBlueCod);
		RegisterRecipe(new KB_PrepareHoki);
		RegisterRecipe(new KB_PrepareKahawai);
		RegisterRecipe(new KB_PrepareKingfish);
		RegisterRecipe(new KB_PrepareTarakihi);
		RegisterRecipe(new KB_PrepareRedGurnard);
		RegisterRecipe(new KB_PrepareBrownTrout);
		RegisterRecipe(new KB_PrepareRainbowTrout);
		RegisterRecipe(new KB_PrepareLongfinEel);
	}
}

// These fish are built on the mackerel, so its recipe would offer itself too and hand out mackerel fillets.
modded class PrepareMackerel
{
	override bool CanDo(ItemBase ingredients[], PlayerBase player)
	{
		if (KB_Fish_Base.Cast(ingredients[0]))
			return false;
		return super.CanDo(ingredients, player);
	}
}
