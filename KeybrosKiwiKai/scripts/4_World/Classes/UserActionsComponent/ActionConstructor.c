// KeybrosKiwiKai -- Register KeybrosKiwiKai custom actions in DayZ ActionConstructor

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(ActionKeybroUnwrapFood);
		actions.Insert(ActionKeybroBlowOnPie);
	}
};

