// KeybrosKiwiQOL -- Unified ActionConstructor registration for all QOL packs

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(ActionKeybroCraftFishAndChips);
		actions.Insert(ActionKeybroCraftFishAndChipsTarget);
		actions.Insert(ActionKeybroOpenChillyBin);
		actions.Insert(ActionKeybroCloseChillyBin);
		actions.Insert(ActionKeybroToggleBBQLid);
		actions.Insert(ActionKeybroDrinkRainwaterTank);
		actions.Insert(ActionKeybroPackBushSwag);
		actions.Insert(ActionKeybroTurnOnJobsiteRadio);
		actions.Insert(ActionKeybroTurnOffJobsiteRadio);
		actions.Insert(ActionKeybroTuneJobsiteRadio);
		actions.Insert(ActionKeybroOpenTradieToolbox);
		actions.Insert(ActionKeybroCloseTradieToolbox);
		actions.Insert(ActionKeybroFoldCampTable);
		actions.Insert(ActionKeybroJumpStart);
		actions.Insert(ActionKeybroSiphonFuel);
		actions.Insert(ActionKeybroFitSpareWheel);
		actions.Insert(ActionKeybroFilterWater);
		actions.Insert(ActionKeybroSetCrayPot);
		actions.Insert(ActionKeybroLightSmoker);
		actions.Insert(ActionKeybroHangCarcass);
		actions.Insert(ActionKeybroTakeDownCarcass);
		actions.Insert(ActionKeybroCookJaffle);
	}
};
