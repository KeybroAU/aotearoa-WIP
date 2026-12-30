// Skinning works like the fox: hold a knife and the body, and the meat, pelt and bones land on the
// ground. The yowie is skinned where it falls, from class Skinning in config.cpp.
class KB_PrepareAnimal extends PrepareAnimal
{
	protected string m_KBMeat;
	protected int m_KBMeatMin;
	protected int m_KBMeatMax;

	protected void SetBody(string body, string pelt, string meat, int meatMin, int meatMax)
	{
		m_KBMeat = meat;
		m_KBMeatMin = meatMin;
		m_KBMeatMax = meatMax;

		InsertIngredient(0, body, DayZPlayerConstants.CMD_ACTIONFB_ANIMALSKINNING, false);
		m_IngredientAddHealth[0] = 0;
		m_IngredientSetHealth[0] = -1;
		m_IngredientAddQuantity[0] = 0;
		m_IngredientDestroy[0] = true;

		AddDrop(0, "Bone");
		AddDrop(1, pelt);
	}

	protected void AddDrop(int index, string item)
	{
		AddResult(item);
		m_ResultSetFullQuantity[index] = false;
		m_ResultSetQuantity[index] = -1;
		m_ResultSetHealth[index] = -1;
		m_ResultInheritsHealth[index] = 0;
		m_ResultInheritsColor[index] = -1;
		m_ResultToInventory[index] = -2;
		m_ResultReplacesIngredient[index] = 0;
	}

	override void Do(ItemBase ingredients[], PlayerBase player, array<ItemBase> results, float specialty_weight)
	{
		ItemBase body = ingredients[0];
		int count = Math.RandomIntInclusive(m_KBMeatMin, m_KBMeatMax);

		for (int i = 0; i < count; i++)
		{
			ItemBase meat = ItemBase.Cast(player.SpawnEntityOnGroundRaycastDispersed(m_KBMeat));
			if (meat)
			{
				MiscGameplayFunctions.TransferItemProperties(body, meat);
				meat.SetQuantityNormalized(Math.RandomFloatInclusive(0.8, 1.0));
			}
		}

		ItemBase bones = results[0];
		if (bones)
		{
			MiscGameplayFunctions.TransferItemProperties(body, bones);
			bones.SetQuantity(Math.RandomIntInclusive(2, 5));
		}

		SetBloodyHands(ingredients, player);
	}
}

class KB_PrepareKoala extends KB_PrepareAnimal
{
	override void Init()
	{
		super.Init();
		SetBody("KB_DeadKoala", "KB_KoalaPelt", "KB_KoalaMeat", 2, 3);
	}
}

class KB_PrepareDropBear extends KB_PrepareAnimal
{
	override void Init()
	{
		super.Init();
		SetBody("KB_DeadDropBear", "KB_DropBearPelt", "KB_DropBearMeat", 3, 5);
	}
}

modded class PluginRecipesManagerBase
{
	override void RegisterRecipies()
	{
		super.RegisterRecipies();
		RegisterRecipe(new KB_PrepareKoala);
		RegisterRecipe(new KB_PrepareDropBear);
	}
}

// The bodies are built on the dead fox, so the fox recipe would offer itself as well.
modded class PrepareFox
{
	override bool CanDo(ItemBase ingredients[], PlayerBase player)
	{
		if (ingredients[0].IsKindOf("KB_DeadKoala") || ingredients[0].IsKindOf("KB_DeadDropBear"))
		{
			return false;
		}
		return super.CanDo(ingredients, player);
	}
}
