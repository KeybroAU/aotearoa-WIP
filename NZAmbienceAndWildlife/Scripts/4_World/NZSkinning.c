// The small animals swap the chicken drops for their own when the body is deleted. Skinning marks the
// body first, so one that despawns or is removed any other way leaves nothing behind.
modded class DeadChicken_ColorBase
{
	bool m_NZSkinned;
}

modded class PrepareChicken
{
	override void Do(ItemBase ingredients[], PlayerBase player, array<ItemBase> results, float specialty_weight)
	{
		super.Do(ingredients, player, results, specialty_weight);

		DeadChicken_ColorBase body = DeadChicken_ColorBase.Cast(ingredients[0]);
		if (body)
		{
			body.m_NZSkinned = true;
		}
	}
}
