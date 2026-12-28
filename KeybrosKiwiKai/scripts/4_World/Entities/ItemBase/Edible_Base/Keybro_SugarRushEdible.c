// KeybrosKiwiKai -- Edible_Base consume hook for Sugar Rush
// Covers all sugary KeybrosKiwiKai items uniformly across custom .p3d bases and vanilla-inherited
// classes (SodaCan_*, Crackers, Zagorky*, BoxCerealCrunchin, Honey, PeachesCan_Opened, Bakery).

modded class Edible_Base
{
	override void OnConsume(float amount, PlayerBase consumer)
	{
		super.OnConsume(amount, consumer);

		KeybroSugarRushHelper.TryApplySugarRush(this, amount, consumer);
	}
};
