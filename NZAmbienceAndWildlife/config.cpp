class CfgPatches
{
	class NZAmbienceAndWildlife
	{
		units[] =
		{
			"Animal_KiwiDE",
			"DeadKiwi_DE",
			"KiwiBreastMeat",
			"KiwiLegMeat",
			"KiwiFeather",
			"Animal_TahrDE",
			"TahrSteakMeat",
			"TahrPelt",
			"Animal_PossumDE",
			"DeadPossum_DE",
			"PossumLegMeat",
			"Animal_KakapoDE",
			"DeadKakapo_DE",
			"KakapoBreastMeat",
			"KakapoLegMeat",
			"KakapoFeather",
                        "Animal_KunekuneDE_Base",
                        "Animal_KunekuneDE_Spotted",
                        "Animal_KunekuneDE_BlackTan",
                        "Animal_KunekuneDE_Brown",
                        "KunekunePelt_Spotted",
			"KunekunePelt_BlackTan",
			"KunekunePelt_Brown",
			"Animal_WekaDE",
			"DeadWeka_DE",
			"WekaMeat",
			"WekaFeather",
			"Animal_KororaDE",
			"DeadKorora_DE",
			"KororaBreastMeat",
			"KororaLegMeat",
			"Animal_MoaDE",
			"MoaSteakMeat",
			"MoaFeather"

		};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Scripts",
			"DZ_Sounds_Effects",
			"DZ_Animals",
			"DZ_Animals_gallus_gallus_domesticus",
			"DZ_Animals_gallus_gallus_domesticus_feminam",
			"DZ_Animals_capra_hircus",
			"DZ_Gear_Food",
			"DZ_Gear_Consumables",
			"DZ_AI",
			"DZ_Animals_vulpes_vulpes",
                        "DZ_Animals_sus_scrofa",
                        "DZ_Animals_sus_domesticus",
                        "DZ_Characters_Zombies",
			"DZ_Animals_ursus_arctos"
		};
	};
};

class CfgMods
{
	class NZAmbienceAndWildlife
	{
		dir = "NZAmbienceAndWildlife";
		picture = "";
		action = "";
		hideName = 1;
		hidePicture = 1;
		name = "NZ Ambience & Wildlife";
		credits = "Kiwi DE";
		author = "Kiwi DE";
		authorID = "0";
		version = "1.0";
		extra = 0;
		type = "mod";
		dependencies[] =
		{
			"Game",
			"World",
			"Mission"
		};
		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] =
				{
					"NZAmbienceAndWildlife/Scripts/4_World"
				};
			};
			class missionScriptModule
			{
				value = "";
				files[] =
				{
					"NZAmbienceAndWildlife/Scripts/5_Mission"
				};
			};
		};
	};
};

class CfgSoundShaders
{
	class KiwiDE_KiwiScream1_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kiwi_scream", 1}};
		volume = 0.85;
		range = 340;
		limitation = 0;
	};
	class KiwiDE_KiwiScream2_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kiwi_scream2", 1}};
		volume = 0.85;
		range = 340;
		limitation = 0;
	};
	class KiwiDE_KiwiRustle_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kiwi_rustling", 1}};
		volume = 0.50;
		range = 55;
		limitation = 0;
	};
	class KiwiDE_KiwiChirp_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kiwi_Chirp", 1}};
		volume = 0.45;
		range = 180;
		limitation = 0;
	};
	class KiwiDE_KiwiFrightened_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kiwi_Frightened", 1}};
		volume = 0.90;
		range = 150;
		limitation = 0;
	};
	class KiwiDE_Tui_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Tui_call", 1}};
		volume = 0.65;
		range = 140;
		limitation = 0;
	};
	class KiwiDE_Bellbird_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Bell_bird", 1}};
		volume = 0.65;
		range = 140;
		limitation = 0;
	};
	class KiwiDE_Kea_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kea", 1}};
		volume = 0.65;
		range = 160;
		limitation = 0;
	};
	class KiwiDE_ForestAmbience_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\NZ_Bird_Ambience", 1}};
		volume = 0.40;
		range = 140;
		limitation = 0;
	};
	class Possum_Grunt_SoundShader
	{
		samples[] =
		{
			{"\NZAmbienceAndWildlife\Bird_calls\Possum_grunt", 1},
			{"\NZAmbienceAndWildlife\Bird_calls\Possum_grunt2", 1}
		};
		volume = 1.0;
		range = 240;
		limitation = 0;
	};
	class Possum_Frightened_SoundShader
	{
		samples[] =
		{
			{"\NZAmbienceAndWildlife\Bird_calls\Possum_frightened", 1}
		};
		volume = 1.0;
		range = 280;
		limitation = 0;
	};
	class NZ_Silent_SoundShader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Possum_frightened", 1}};
		volume = 0.0;
		range = 1;
		limitation = 0;	
	};
	class KakapoDE_Boom_Shader
	{
 	        samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kakapo_boom", 1}};
		volume = 0.85;
		range = 150;
		limitation = 0;
	};
	class KakapoDE_Call_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kakapo_call", 1}};
		volume = 0.85;
		range = 150;
		limitation = 0;
	};
	class KakapoDE_Chirp_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kakapo_chirp", 1}};
		volume = 0.85;
		range = 150;
		limitation = 0;
	};
	class KakapoDE_Frightened_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Kakapo_frightened", 1}};
		volume = 0.95;
		range = 150;
		limitation = 0;
	};
	class WekaDE_WekaCall_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\weka_call", 1}};
		volume = 0.70;
		range = 200;
		limitation = 0;
	};
	class WekaDE_WekaFrightened_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\weka_frightened", 1}};
		volume = 0.90;
		range = 160;
		limitation = 0;
	};
	class KororaDE_Call_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Korora_call", 1}};
		volume = 0.55;
		range = 75;
		limitation = 0;
	};
	class KororaDE_Frightened_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Korora_frightened", 1}};
		volume = 0.70;
		range = 85;
		limitation = 0;
	};
	class MoaDE_Call1_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Moa_call", 1}};
		volume = 1.0;
		range = 700;
		limitation = 0;
	};
	class MoaDE_Call2_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Moa_call2", 1}};
		volume = 1.0;
		range = 700;
		limitation = 0;
	};
	class MoaDE_Hiss_Shader
	{
		samples[] = {{"\NZAmbienceAndWildlife\Bird_calls\Moa_hiss", 1}};
		volume = 1.0;
		range = 700;
		limitation = 0;
	};
};

class CfgSoundSets
{
	class KiwiDE_Base_SoundSet
	{
		sound3DProcessingType = "character3DProcessingType";
		volumeCurve = "characterAttenuationCurve";
		spatial = 1;
		doppler = 0;
		loop = 0;
	};
	class KiwiDE_KiwiScream1_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KiwiDE_KiwiScream1_Shader"};
	};
	class KiwiDE_KiwiScream2_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KiwiDE_KiwiScream2_Shader"};
	};
	class KiwiDE_KiwiRustle_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KiwiDE_KiwiRustle_Shader"};
	};
	class KiwiDE_KiwiChirp_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KiwiDE_KiwiChirp_Shader"};
	};
	class KiwiDE_KiwiFrightened_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KiwiDE_KiwiFrightened_Shader"};
	};
	class KiwiDE_Tui_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KiwiDE_Tui_Shader"};
	};
	class KiwiDE_Bellbird_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KiwiDE_Bellbird_Shader"};
	};
	class KiwiDE_Kea_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KiwiDE_Kea_Shader"};
	};
	class KiwiDE_ForestAmbience_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KiwiDE_ForestAmbience_Shader"};
		loop = 1;
	};
	class Possum_Grunt_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"Possum_Grunt_SoundShader"};
	};
	class Possum_Frightened_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"Possum_Frightened_SoundShader"};
	};	
        class KakapoDE_Boom_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KakapoDE_Boom_Shader"};
	};
	class KakapoDE_Call_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KakapoDE_Call_Shader"};
	};
	class KakapoDE_Chirp_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KakapoDE_Chirp_Shader"};
	};
	class KakapoDE_Frightened_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KakapoDE_Frightened_Shader"};
	};
	class WekaDE_WekaCall_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"WekaDE_WekaCall_Shader"};
	};
	class WekaDE_WekaFrightened_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"WekaDE_WekaFrightened_Shader"};
	};
	class KororaDE_Call_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KororaDE_Call_Shader"};
	};
	class KororaDE_Frightened_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"KororaDE_Frightened_Shader"};
	};
	class MoaDE_Call1_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"MoaDE_Call1_Shader"};
	};
	class MoaDE_Call2_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"MoaDE_Call2_Shader"};
	};
	class MoaDE_Hiss_SoundSet: KiwiDE_Base_SoundSet
	{
		soundShaders[] = {"MoaDE_Hiss_Shader"};
	};
};
class CfgAIBehaviours
{
	class AmbientLife_SilentBirdDE
	{
		HeadLookBoneName = "pin_lookat";
		teamName = "AmbientLife";
		class PathAgent
		{
			radius = 0.30000001;
			height = 0.5;
		};
		class BehaviourHLAmbientLife
		{
			agentPathLength = 20;
			agentPathUpdateDelta = 2;
			agentPathMinLength = 2.5;
			class SlotCowering
			{
				class BehaviourCowering
				{
					poseAction = "Idle1";
				};
			};
			class SlotCalm
			{
				class BehaviourAmbientLifeCalm
				{
					walkWeight = 25;
					idle1Weight = 25;
					idle2Weight = 0;
					idle3Weight = 25;
					walkingDurationMin = 5;
					walkingDurationMax = 20;
					idle1DurationMin = 5;
					idle1DurationMax = 20;
					idle2DurationMin = 5;
					idle2DurationMax = 20;
					idle3DurationMin = 2;
					idle3DurationMax = 6;
					class WalkingMovement
					{
						maxSpeed = 0.25;
						minSpeed = 0.1;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 0;
						stopRadius = 0.5;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourNonSpecificThreat
				{
					lookWeight = 30;
					sniffWeight = 0;
					sniffDuration = 0.5;
					lookDuration = 6;
				};
			};
			class SlotAlerted
			{
				class BehaviourGoToTarget
				{
					class Movement
					{
						maxSpeed = 3;
						minSpeed = 1;
						acceleration = 5;
						maxAngleSpeed = 180;
						slowRadius = 1;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "ChickenOnRun";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier = 10;
				noiseToAlertMultiplier = 1.5;
				damageToAlertMultiplier = 1000000;
				class Calm
				{
					dropSpeed = 6;
					dropDelay = 3;
					maxAlertValue = 20;
				};
				class NonSpecificThreat
				{
					dropSpeed = 6;
					dropDelay = 3;
					maxAlertValue = 40;
				};
				class Alerted
				{
					dropSpeed = 10;
					dropDelay = 4;
					maxAlertValue = 100;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin = 2;
			rangeMax = 15;
			rangeShotMin = 100;
			rangeShotMax = 300;
			class NoiseStrengthTeamMultipliers
			{
				BigGame = 0.80000001;
				Zombies = 1;
				Player = 1;
			};
		};
		class TargetSystemAmbientLife
		{
			visionManSizeStand = 1.5;
			visionManSizeCrouch = 0.80000001;
			visionManSizeProne = 0.44999999;
			visionRangeMin = 2;
			visionRangeMax = 10;
			visionNightMinMult = 1;
			visionNightMaxMult = 0.5;
	      };
	};
	class Herbivores_TahrDE
	{
		HeadLookBoneName = "pin_lookat";
		teamName = "BigGame";
		defaultGroupTemplateName = "DZSheepGroupBeh";
		class PathAgent
		{
			radius = 0.2;
			height = 1;
		};
		class BehaviourHLDomestic
		{
			instantAlertRangeMin = 15;
			instantAlertRangeMax = 25;
			instantAlertStrength = 9;
			agentPathLength = 40;
			agentPathUpdateDelta = 1;
			agentPathMinLength = 2;
			class SlotCowering
			{
				class BehaviourCowering
				{
					poseAction = "Resting";
				};
			};
			class SlotCalmResting
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight = 15;
					grazeWalkingWeight = 15;
					restWeight = 15;
					travelWeight = 20;
					grazeOnSpotDurationMin = 15;
					grazeOnSpotDurationMax = 35;
					grazeWalkingDurationMin = 15;
					grazeWalkingDurationMax = 35;
					restingDurationMin = 20;
					restingDurationMax = 45;
					travelingDurationMin = 15;
					travelingDurationMax = 30;
					safetyDurationMin = 10;
					safetyDurationMax = 20;
					safetyLookAngleMin = 0.1;
					safetyLookAngleMax = 1.5;
					safetyLookAngleChangeInterval = 7;
					class GrazeMovement
					{
						maxSpeed = 0.11;
						minSpeed = 0.11;
						acceleration = 5;
						maxAngleSpeed = 5;
						slowRadius = 0;
						stopRadius = 2;
						pathFilter = "GoatOnRun";
					};
					class TravelingMovement
					{
						maxSpeed = 0.84;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
					class CatchUpMovement
					{
						maxSpeed = 2.1;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotCalmGrazing
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight = 15;
					grazeWalkingWeight = 20;
					restWeight = 10;
					travelWeight = 25;
					grazeOnSpotDurationMin = 15;
					grazeOnSpotDurationMax = 35;
					grazeWalkingDurationMin = 15;
					grazeWalkingDurationMax = 35;
					restingDurationMin = 20;
					restingDurationMax = 45;
					travelingDurationMin = 15;
					travelingDurationMax = 35;
					safetyDurationMin = 10;
					safetyDurationMax = 20;
					safetyLookAngleMin = 0.1;
					safetyLookAngleMax = 1.5;
					safetyLookAngleChangeInterval = 7;
					class GrazeMovement
					{
						maxSpeed = 0.11;
						minSpeed = 0.11;
						acceleration = 5;
						maxAngleSpeed = 5;
						slowRadius = 0;
						stopRadius = 2;
						pathFilter = "GoatOnRun";
					};
					class TravelingMovement
					{
						maxSpeed = 0.84;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
					class CatchUpMovement
					{
						maxSpeed = 2.1;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotDrinking
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight = 10;
					grazeWalkingWeight = 10;
					restWeight = 10;
					travelWeight = 15;
					drinkingWeight = 20;
					grazeOnSpotDurationMin = 15;
					grazeOnSpotDurationMax = 30;
					grazeWalkingDurationMin = 15;
					grazeWalkingDurationMax = 30;
					restingDurationMin = 20;
					restingDurationMax = 30;
					travelingDurationMin = 15;
					travelingDurationMax = 30;
					drinkingDurationMin = 30;
					drinkingDurationMax = 50;
					safetyDurationMin = 15;
					safetyDurationMax = 30;
					safetyLookAngleMin = 0.1;
					safetyLookAngleMax = 1.5;
					safetyLookAngleChangeInterval = 7;
					class DrinkingMovement
					{
						maxSpeed = 0.84;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
					class GrazeMovement
					{
						maxSpeed = 0.11;
						minSpeed = 0.11;
						acceleration = 5;
						maxAngleSpeed = 5;
						slowRadius = 0;
						stopRadius = 2;
						pathFilter = "GoatOnRun";
					};
					class TravelingMovement
					{
						maxSpeed = 0.84;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
					class CatchUpMovement
					{
						maxSpeed = 2.1;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotCalmTravelling
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight = 15;
					grazeWalkingWeight = 20;
					restWeight = 0;
					travelWeight = 60;
					grazeOnSpotDurationMin = 15;
					grazeOnSpotDurationMax = 30;
					grazeWalkingDurationMin = 15;
					grazeWalkingDurationMax = 30;
					restingDurationMin = 15;
					restingDurationMax = 25;
					travelingDurationMin = 25;
					travelingDurationMax = 55;
					safetyDurationMin = 10;
					safetyDurationMax = 25;
					safetyLookAngleMin = 0.1;
					safetyLookAngleMax = 1.5;
					safetyLookAngleChangeInterval = 7;
					class GrazeMovement
					{
						maxSpeed = 0.11;
						minSpeed = 0.11;
						acceleration = 5;
						maxAngleSpeed = 5;
						slowRadius = 0;
						stopRadius = 2;
						pathFilter = "GoatOnRun";
					};
					class TravelingMovement
					{
						maxSpeed = 0.84;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
					class CatchUpMovement
					{
						maxSpeed = 2.1;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourSpecificThreat
				{
					walkAwayWeight = 4;
					walkToWeight = 0;
					stayLookAtWeight = 8;
					stayWeight = 0;
					walkAwaySpreadAngle = 1.5;
					walkAwayInitialAngle = 2;
					walkToSpreadAngle = 1.5;
					walkToInitialAngle = 1;
					walkAwayDurationMin = 5;
					walkAwayDurationMax = 15;
					walkToDurationMin = 5;
					walkToDurationMax = 15;
					stayLookAtDurationMin = 8;
					stayLookAtDurationMax = 15;
					stayDurationMin = 15;
					stayDurationMax = 25;
					pathLength = 15;
					class WalkingMovement
					{
						maxSpeed = 0.84;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotSpecificThreat
			{
				class SlotEvents
				{
					class EventsEntering
					{
						class OneTimeEventSendAlert_TahrSlotSpec
						{
							class AlertImpulseActionSendAlert_TahrSlotSpec
							{
								value = 60;
								range = 35;
							};
						};
					};
					class EventsDuring
					{
						class PeriodicEventRepeatAlert_TahrSlotSpec
						{
							repeatTimeMin = 1;
							repeatTimeMax = 3;
							class AlertImpulseActionRepeatAlert_TahrSlotSpec
							{
								value = 40;
								range = 35;
							};
						};
					};
				};
				class BehaviourSpecificThreat
				{
					walkAwayWeight = 10;
					walkToWeight = 0;
					stayLookAtWeight = 0;
					stayWeight = 0;
					walkAwaySpreadAngle = 0.5;
					walkAwayInitialAngle = 1;
					walkToSpreadAngle = 1.5;
					walkToInitialAngle = 1;
					walkAwayDurationMin = 5;
					walkAwayDurationMax = 15;
					walkToDurationMin = 5;
					walkToDurationMax = 15;
					stayLookAtDurationMin = 8;
					stayLookAtDurationMax = 15;
					stayDurationMin = 15;
					stayDurationMax = 25;
					pathLength = 20;
					class WalkingMovement
					{
						maxSpeed = 6;
						optimalSpeed = 2.8;
						minSpeed = 2.12;
						maxSpeedRange = 65;
						optimalSpeedRange = 55;
						acceleration = 4;
						maxAngleSpeed = 90;
						slowRadius = 4;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "GoatOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 2.13;
					};
				};
			};
						class SlotAlerted
			{
			class SlotEvents
				{
					class EventsEntering
					{
						class OneTimeEventSendAlert_TahrSlotAlert
						{
							class AlertImpulseActionSendAlert_TahrSlotAlert
							{
								value = 70;
								range = 35;
							};
						};
					};
					class EventsDuring
					{
					};
				};
				class BehaviourFleeFromTargets
				{
					minDistanceToTargetRatio = 0.15;
					class SoundsEntering
					{
						class Sound1
						{
							sounds[] = {"GoatBleat_D_SoundSet", "GoatBleat_E_SoundSet", "GoatBleat_F_SoundSet"};
						};
						probability = 0.85;
					};
					class RunMovement
					{
						maxSpeed = 10.44;
						optimalSpeed = 6;
						minSpeed = 0.41;
						maxSpeedRange = 65;
						optimalSpeedRange = 55;
						acceleration = 2.5;
						maxAngleSpeed = 60;
						slowRadius = 6;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						useStartAnimation = "true";
						pathFilter = "GoatOnRun";
						startAnimationMaxSpeed = 0.42;
					};
					class RunMovementInjured1
					{
						maxSpeed = 1.2;
						optimalSpeed = 0.41;
						minSpeed = 0.41;
						maxSpeedRange = 65;
						optimalSpeedRange = 55;
						acceleration = 1;
						maxAngleSpeed = 30;
						slowRadius = 10;
						stopRadius = 4;
						slowToTurn = "true";
						smoothAcceleration = "true";
						useStartAnimation = "true";
						pathFilter = "GoatOnRun";
						startAnimationMaxSpeed = 0.42;
					};
					class RunMovementInjured2
					{
						maxSpeed = 0;
						optimalSpeed = 0;
						minSpeed = 0;
						maxSpeedRange = 65;
						optimalSpeedRange = 55;
						acceleration = 1;
						maxAngleSpeed = 30;
						slowRadius = 10;
						stopRadius = 4;
						slowToTurn = "true";
						smoothAcceleration = "true";
						useStartAnimation = "true";
						pathFilter = "GoatOnRun";
						startAnimationMaxSpeed = 1.4;
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier = 55;
				noiseToAlertMultiplier = 8;
				noiseShotToAlertMultiplier = 2;
				damageToAlertMultiplier = 1000000;
				class Calm
				{
					dropSpeed = 8;
					dropDelay = 1;
					maxAlertValue = 5;
				};
				class NonSpecificThreat
				{
					dropSpeed = 12;
					dropDelay = 1;
					maxAlertValue = 45;
				};
				class SpecificThreat
				{
					dropSpeed = 15;
					dropDelay = 1;
					maxAlertValue = 65;
				};
				class Alerted
				{
					dropSpeed = 60;
					dropDelay = 0;
					maxAlertValue = 90;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin = 0;
			rangeMax = 35;
			rangeShotMin = 5;
			rangeShotMax = 120;
			class NoiseStrengthTeamMultipliers
			{
				BigGame = 1;
				Zombies = 1;
				Player = 1;
			};
		};
		class TargetSystemDZBase
		{
			class VisionTeamMultipliers
			{
				BigGame = 0.8;
				Zombies = 1;
				Player = 1;
			};
			visionManSizeStand = 1;
			visionManSizeCrouch = 0.8;
			visionManSizeProne = 0.5;
			visionAngularSpeedMin = 0.1;
			visionAngularSpeedMax = 0.5;
			visionAngularSpeedMaxMult = 5;
			visionRangeMin = 15;
			visionRangeMax = 35;
			visionFov = 1.8;
			visionPeripheralRangeMin = 10;
			visionPeripheralRangeMax = 25;
			visionPeripheralFov = 4.7;
			visionNightMinMult = 1;
			visionNightMaxMult = 1;
			visionRainMinMult = 1;
			visionRainMaxMult = 1;
			visionFogMinMult = 1;
			visionFogMaxMult = 1;
		  };
	  };
		class AmbientLife_KakapoDE
	{
		HeadLookBoneName = "pin_lookat";
		teamName = "AmbientLife";
		class PathAgent
		{
			radius = 0.30000001;
			height = 0.5;
		};
		class BehaviourHLAmbientLife
		{
			agentPathLength = 20;
			agentPathUpdateDelta = 2;
			agentPathMinLength = 2.5;
			class SlotCowering
			{
				class BehaviourCowering
				{
					poseAction = "Idle1";
				};
			};
			class SlotCalm
			{
				class BehaviourAmbientLifeCalm
				{
					walkWeight = 25;
					idle1Weight = 25;
					idle2Weight = 0;
					idle3Weight = 25;
					walkingDurationMin = 5;
					walkingDurationMax = 20;
					idle1DurationMin = 5;
					idle1DurationMax = 20;
					idle2DurationMin = 5;
					idle2DurationMax = 20;
					idle3DurationMin = 2;
					idle3DurationMax = 6;
					class WalkingMovement
					{
						maxSpeed = 0.14;
						minSpeed = 0.1;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 0;
						stopRadius = 0.5;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourNonSpecificThreat
				{
					lookWeight = 30;
					sniffWeight = 0;
					sniffDuration = 0.5;
					lookDuration = 6;
				};
			};
			class SlotAlerted
			{
				class BehaviourGoToTarget
				{
					class Movement
					{
						maxSpeed = 3;
						minSpeed = 1;
						acceleration = 5;
						maxAngleSpeed = 180;
						slowRadius = 1;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "ChickenOnRun";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier = 10;
				noiseToAlertMultiplier = 1.5;
				damageToAlertMultiplier = 1000000;
				class Calm
				{
					dropSpeed = 6;
					dropDelay = 3;
					maxAlertValue = 20;
				};
				class NonSpecificThreat
				{
					dropSpeed = 6;
					dropDelay = 3;
					maxAlertValue = 40;
				};
				class Alerted
				{
					dropSpeed = 10;
					dropDelay = 4;
					maxAlertValue = 100;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin = 2;
			rangeMax = 15;
			rangeShotMin = 100;
			rangeShotMax = 300;
			class NoiseStrengthTeamMultipliers
			{
				BigGame = 0.80000001;
				Zombies = 1;
				Player = 1;
			};
		};
		class TargetSystemAmbientLife
		{
			visionManSizeStand = 1.5;
			visionManSizeCrouch = 0.80000001;
			visionManSizeProne = 0.44999999;
			visionRangeMin = 2;
			visionRangeMax = 10;
			visionNightMinMult = 1;
			visionNightMaxMult = 0.5;
		};
	};

	class AmbientLife_PossumDE
	{
		HeadLookBoneName = "pin_lookat";
		teamName = "AmbientLife";
		class PathAgent
		{
			radius = 0.30000001;
			height = 0.5;
		};
		class BehaviourHLAmbientLife
		{
			agentPathLength = 20;
			agentPathUpdateDelta = 2;
			agentPathMinLength = 2.5;
			class SlotCowering
			{
				class BehaviourCowering
				{
					poseAction = "Idle1";
				};
			};
			class SlotCalm
			{
				class BehaviourAmbientLifeCalm
				{
					walkWeight = 25;
					idle1Weight = 25;
					idle2Weight = 25;
					idle3Weight = 25;
					walkingDurationMin = 5;
					walkingDurationMax = 20;
					idle1DurationMin = 5;
					idle1DurationMax = 20;
					idle2DurationMin = 5;
					idle2DurationMax = 20;
					idle3DurationMin = 2;
					idle3DurationMax = 6;
					class WalkingMovement
					{
						maxSpeed = 0.25;
						minSpeed = 0.15;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 0;
						stopRadius = 0.5;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourNonSpecificThreat
				{
					lookWeight = 30;
					sniffWeight = 30;
					sniffDuration = 2;
					lookDuration = 6;
				};
			};
			class SlotAlerted
			{
				class BehaviourGoToTarget
				{
					class Movement
					{
						maxSpeed = 3.5;
						minSpeed = 1.5;
						acceleration = 5;
						maxAngleSpeed = 180;
						slowRadius = 1;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "FoxOnRun";
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier = 10;
				noiseToAlertMultiplier = 1.5;
				damageToAlertMultiplier = 1000000;
				class Calm
				{
					dropSpeed = 6;
					dropDelay = 3;
					maxAlertValue = 20;
				};
				class NonSpecificThreat
				{
					dropSpeed = 6;
					dropDelay = 3;
					maxAlertValue = 40;
				};
				class Alerted
				{
					dropSpeed = 10;
					dropDelay = 4;
					maxAlertValue = 100;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin = 2;
			rangeMax = 15;
			rangeShotMin = 100;
			rangeShotMax = 300;
			class NoiseStrengthTeamMultipliers
			{
				BigGame = 0.80000001;
				Zombies = 1;
				Player = 1;
			};
		};
		class TargetSystemAmbientLife
		{
			visionManSizeStand = 1.5;
			visionManSizeCrouch = 0.80000001;
			visionManSizeProne = 0.44999999;
			visionRangeMin = 2;
			visionRangeMax = 12;
			visionNightMinMult = 1;
			visionNightMaxMult = 0.5;
		};
	};
	class Herbivores_KunekuneDE
	{
		HeadLookBoneName = "pin_lookat";
		teamName = "BigGame";
		defaultGroupTemplateName = "DZSheepGroupBeh";
		class PathAgent
		{
			radius = 0.25;
			height = 1;
		};
		class BehaviourHLDomestic
		{
			instantAlertRangeMin = 15;
			instantAlertRangeMax = 25;
			instantAlertStrength = 1;
			agentPathLength = 35;
			agentPathUpdateDelta = 1;
			agentPathMinLength = 2;
			class SlotCowering
			{
				class BehaviourCowering
				{
					poseAction = "Resting";
				};
			};
			class SlotCalmResting
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight = 20;
					grazeWalkingWeight = 25;
					restWeight = 15;
					travelWeight = 25;
					grazeOnSpotDurationMin = 12;
					grazeOnSpotDurationMax = 25;
					grazeWalkingDurationMin = 12;
					grazeWalkingDurationMax = 25;
					restingDurationMin = 15;
					restingDurationMax = 30;
					travelingDurationMin = 15;
					travelingDurationMax = 30;
					safetyDurationMin = 8;
					safetyDurationMax = 15;
					safetyLookAngleMin = 0.1;
					safetyLookAngleMax = 1.5;
					safetyLookAngleChangeInterval = 7;
					class GrazeMovement
					{
						maxSpeed = 0.11;
						minSpeed = 0.11;
						acceleration = 5;
						maxAngleSpeed = 5;
						slowRadius = 0;
						stopRadius = 2;
						pathFilter = "PigOnRun";
					};
					class TravelingMovement
					{
						maxSpeed = 0.55;
						minSpeed = 0.30;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.35;
					};
					class CatchUpMovement
					{
						maxSpeed = 1.8;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotCalmGrazing
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight = 25;
					grazeWalkingWeight = 30;
					restWeight = 10;
					travelWeight = 30;
					grazeOnSpotDurationMin = 12;
					grazeOnSpotDurationMax = 25;
					grazeWalkingDurationMin = 12;
					grazeWalkingDurationMax = 25;
					restingDurationMin = 15;
					restingDurationMax = 30;
					travelingDurationMin = 15;
					travelingDurationMax = 30;
					safetyDurationMin = 8;
					safetyDurationMax = 15;
					safetyLookAngleMin = 0.1;
					safetyLookAngleMax = 1.5;
					safetyLookAngleChangeInterval = 7;
					class GrazeMovement
					{
						maxSpeed = 0.11;
						minSpeed = 0.11;
						acceleration = 5;
						maxAngleSpeed = 5;
						slowRadius = 0;
						stopRadius = 2;
						pathFilter = "PigOnRun";
					};
					class TravelingMovement
					{
						maxSpeed = 0.55;
						minSpeed = 0.30;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.35;
					};
					class CatchUpMovement
					{
						maxSpeed = 1.8;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotDrinking
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight = 15;
					grazeWalkingWeight = 15;
					restWeight = 10;
					travelWeight = 20;
					drinkingWeight = 20;
					grazeOnSpotDurationMin = 12;
					grazeOnSpotDurationMax = 25;
					grazeWalkingDurationMin = 12;
					grazeWalkingDurationMax = 25;
					restingDurationMin = 15;
					restingDurationMax = 25;
					travelingDurationMin = 15;
					travelingDurationMax = 25;
					drinkingDurationMin = 25;
					drinkingDurationMax = 40;
					safetyDurationMin = 10;
					safetyDurationMax = 20;
					safetyLookAngleMin = 0.1;
					safetyLookAngleMax = 1.5;
					safetyLookAngleChangeInterval = 7;
					class DrinkingMovement
					{
						maxSpeed = 0.55;
						minSpeed = 0.30;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.35;
					};
					class GrazeMovement
					{
						maxSpeed = 0.11;
						minSpeed = 0.11;
						acceleration = 5;
						maxAngleSpeed = 5;
						slowRadius = 0;
						stopRadius = 2;
						pathFilter = "PigOnRun";
					};
					class TravelingMovement
					{
						maxSpeed = 0.55;
						minSpeed = 0.30;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.35;
					};
					class CatchUpMovement
					{
						maxSpeed = 1.8;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotCalmTravelling
			{
				class BehaviourCalm
				{
					grazeOnSpotWeight = 20;
					grazeWalkingWeight = 25;
					restWeight = 5;
					travelWeight = 50;
					grazeOnSpotDurationMin = 12;
					grazeOnSpotDurationMax = 25;
					grazeWalkingDurationMin = 12;
					grazeWalkingDurationMax = 25;
					restingDurationMin = 15;
					restingDurationMax = 25;
					travelingDurationMin = 20;
					travelingDurationMax = 45;
					safetyDurationMin = 8;
					safetyDurationMax = 15;
					safetyLookAngleMin = 0.1;
					safetyLookAngleMax = 1.5;
					safetyLookAngleChangeInterval = 7;
					class GrazeMovement
					{
						maxSpeed = 0.11;
						minSpeed = 0.11;
						acceleration = 5;
						maxAngleSpeed = 5;
						slowRadius = 0;
						stopRadius = 2;
						pathFilter = "PigOnRun";
					};
					class TravelingMovement
					{
						maxSpeed = 0.55;
						minSpeed = 0.30;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.35;
					};
					class CatchUpMovement
					{
						maxSpeed = 1.8;
						minSpeed = 0.41;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotNonSpecificThreat
			{
				class BehaviourSpecificThreat
				{
					walkAwayWeight = 0;
					walkToWeight = 0;
					stayLookAtWeight = 10;
					stayWeight = 5;
					walkAwaySpreadAngle = 1.5;
					walkAwayInitialAngle = 2;
					walkToSpreadAngle = 1.5;
					walkToInitialAngle = 1;
					walkAwayDurationMin = 5;
					walkAwayDurationMax = 12;
					walkToDurationMin = 5;
					walkToDurationMax = 12;
					stayLookAtDurationMin = 6;
					stayLookAtDurationMax = 12;
					stayDurationMin = 10;
					stayDurationMax = 20;
					pathLength = 15;
					class WalkingMovement
					{
						maxSpeed = 0.65;
						minSpeed = 0.35;
						acceleration = 5;
						maxAngleSpeed = 90;
						slowRadius = 1.9;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 0.42;
					};
				};
			};
			class SlotSpecificThreat
			{
				class SlotEvents
				{
					class EventsEntering
					{
						class OneTimeEventSendAlert_KunekuneSlotSpec
						{
							class AlertImpulseActionSendAlert_KunekuneSlotSpec
							{
								value = 60;
								range = 35;
							};
						};
					};
					class EventsDuring
					{
						class PeriodicEventRepeatAlert_KunekuneSlotSpec
						{
							repeatTimeMin = 1;
							repeatTimeMax = 3;
							class AlertImpulseActionRepeatAlert_KunekuneSlotSpec
							{
								value = 40;
								range = 35;
							};
						};
					};
				};
				class BehaviourSpecificThreat
				{
					walkAwayWeight = 10;
					walkToWeight = 0;
					stayLookAtWeight = 0;
					stayWeight = 0;
					walkAwaySpreadAngle = 0.5;
					walkAwayInitialAngle = 1;
					walkToSpreadAngle = 1.5;
					walkToInitialAngle = 1;
					walkAwayDurationMin = 5;
					walkAwayDurationMax = 12;
					walkToDurationMin = 5;
					walkToDurationMax = 12;
					stayLookAtDurationMin = 6;
					stayLookAtDurationMax = 12;
					stayDurationMin = 10;
					stayDurationMax = 20;
					pathLength = 20;
					class WalkingMovement
					{
						maxSpeed = 3.8;
						optimalSpeed = 2.2;
						minSpeed = 1.5;
						maxSpeedRange = 45;
						optimalSpeedRange = 35;
						acceleration = 4;
						maxAngleSpeed = 90;
						slowRadius = 4;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						pathFilter = "PigOnRun";
						useStartAnimation = "true";
						startAnimationMaxSpeed = 1.6;
					};
				};
			};
			class SlotAlerted
			{
				class SlotEvents
				{
					class EventsEntering
					{
						class OneTimeEventSendAlert_KunekuneSlotAlert
						{
							class AlertImpulseActionSendAlert_KunekuneSlotAlert
							{
								value = 70;
								range = 35;
							};
						};
					};
					class EventsDuring
					{
					};
				};
				class BehaviourFleeFromTargets
				{
					minDistanceToTargetRatio = 0.15;
					class SoundsEntering
					{
						class Sound1
						{
							sounds[] = {"HogSqueal_SoundSet", "HogGrunt_A_Squeal_SoundSet"};
						};
						probability = 0.85;
					};
					class RunMovement
					{
						maxSpeed = 6.8;
						optimalSpeed = 4.5;
						minSpeed = 0.41;
						maxSpeedRange = 45;
						optimalSpeedRange = 35;
						acceleration = 2.5;
						maxAngleSpeed = 60;
						slowRadius = 6;
						stopRadius = 2;
						slowToTurn = "true";
						smoothAcceleration = "true";
						useStartAnimation = "true";
						pathFilter = "PigOnRun";
						startAnimationMaxSpeed = 0.42;
					};
					class RunMovementInjured1
					{
						maxSpeed = 1.2;
						optimalSpeed = 0.41;
						minSpeed = 0.41;
						maxSpeedRange = 45;
						optimalSpeedRange = 35;
						acceleration = 1;
						maxAngleSpeed = 30;
						slowRadius = 10;
						stopRadius = 4;
						slowToTurn = "true";
						smoothAcceleration = "true";
						useStartAnimation = "true";
						pathFilter = "PigOnRun";
						startAnimationMaxSpeed = 0.42;
					};
					class RunMovementInjured2
					{
						maxSpeed = 0;
						optimalSpeed = 0;
						minSpeed = 0;
						maxSpeedRange = 45;
						optimalSpeedRange = 35;
						acceleration = 1;
						maxAngleSpeed = 30;
						slowRadius = 10;
						stopRadius = 4;
						slowToTurn = "true";
						smoothAcceleration = "true";
						useStartAnimation = "true";
						pathFilter = "PigOnRun";
						startAnimationMaxSpeed = 1.4;
					};
				};
			};
			class AlertSystem
			{
				visionToAlertMultiplier = 0;
				noiseToAlertMultiplier = 0;
				noiseShotToAlertMultiplier = 0;
				damageToAlertMultiplier = 1000000;
				class Calm
				{
					dropSpeed = 8;
					dropDelay = 1;
					maxAlertValue = 5;
				};
				class NonSpecificThreat
				{
					dropSpeed = 12;
					dropDelay = 1;
					maxAlertValue = 45;
				};
				class SpecificThreat
				{
					dropSpeed = 15;
					dropDelay = 1;
					maxAlertValue = 65;
				};
				class Alerted
				{
					dropSpeed = 60;
					dropDelay = 0;
					maxAlertValue = 90;
				};
			};
		};
		class NoiseSystemParams
		{
			rangeMin = 0;
			rangeMax = 35;
			rangeShotMin = 5;
			rangeShotMax = 120;
			class NoiseStrengthTeamMultipliers
			{
				BigGame = 1;
				Zombies = 1;
				Player = 0;
			};
		};
		class TargetSystemDZBase
		{
			class VisionTeamMultipliers
			{
				BigGame = 0.8;
				Zombies = 1;
				Player = 0;
			};
			visionManSizeStand = 1;
			visionManSizeCrouch = 0.8;
			visionManSizeProne = 0.5;
			visionAngularSpeedMin = 0.1;
			visionAngularSpeedMax = 0.5;
			visionAngularSpeedMaxMult = 5;
			visionRangeMin = 15;
			visionRangeMax = 35;
			visionFov = 1.8;
			visionPeripheralRangeMin = 10;
			visionPeripheralRangeMax = 25;
			visionPeripheralFov = 4.7;
			visionNightMinMult = 1;
			visionNightMaxMult = 1;
			visionRainMinMult = 1;
			visionRainMaxMult = 1;
			visionFogMinMult = 1;
			visionFogMaxMult = 1;
		};
	};
};
class CfgVehicles
{
	class Animal_CapraHircus_Brown;
	class Animal_VulpesVulpes;
	class Animal_GallusGallusDomesticusF_Brown;
	class DeadChicken_Brown;
	class ChickenBreastMeat;
	class RabbitLegMeat;
	class ChickenFeather;
	class GoatSteakMeat;
	class Pelt_Base;
	class Animal_SusScrofa;
        class Animal_GallusGallusDomesticus;
	class ZombieMaleBase;
	class CowSteakMeat;

	class KiwiBreastMeat: ChickenBreastMeat
	{
		scope = 2;
		displayName = "Kiwi Breast Fillet";
		descriptionShort = "Raw breast meat harvested from a New Zealand Kiwi bird.";
	};

	class KiwiLegMeat: RabbitLegMeat
	{
		scope = 2;
		displayName = "Kiwi Drumstick";
		descriptionShort = "Raw leg meat harvested from a New Zealand Kiwi bird.";
	};

	class KiwiFeather: ChickenFeather
	{
		scope = 2;
		displayName = "Kiwi Feather";
		descriptionShort = "A coarse, hair-like brown feather from a New Zealand Kiwi bird.";
	};

	class TahrSteakMeat: GoatSteakMeat
	{
		scope = 2;
		displayName = "Tahr Meat";
		descriptionShort = "Rich, gamey meat harvested from a New Zealand Tahr.";
	};

	class TahrPelt: Pelt_Base
	{
		scope = 2;
		displayName = "Tahr Pelt";
		descriptionShort = "A thick, shaggy hide harvested from a New Zealand Tahr.";
		model = "\NZAmbienceAndWildlife\Animals\Tahr\Data\pelt_tahr.p3d";
		weight = 3000;
		itemSize[] = {5, 3};
		peltGain = 4;
		leatherYield = 4;
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 200;
					healthLevels[] =
					{
						{1.0, {}},
						{0.7, {}},
						{0.5, {}},
						{0.3, {}},
						{0.0, {}}
					};
				};
			};
		};
           };
	class KunekunePelt_Spotted: Pelt_Base
	{
		scope = 2;
		displayName = "Kunekune Pelt (Tan & Black)";
		descriptionShort = "A coarse, spotted tan-and-black hide harvested from a New Zealand Kunekune pig.";
		model = "\NZAmbienceAndWildlife\Animals\Kunekune\Data\pelt_kunekune.p3d";
		hiddenSelections[] = {"camo", "zbytek"};
		hiddenSelectionsTextures[] =
		{
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_pelt_spotted_co.paa",
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_pelt_spotted_co.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\gear\consumables\data\pelt_wildboar.rvmat",
			"dz\gear\consumables\data\pelt_wildboar.rvmat"
		};
		weight = 2600;
		itemSize[] = {5, 3};
		peltGain = 4;
		leatherYield = 4;
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 200;
					healthLevels[] =
					{
						{1.0, {}},
						{0.7, {}},
						{0.5, {}},
						{0.3, {}},
						{0.0, {}}
					};
				};
			};
		};
	};

	class KunekunePelt_BlackTan: KunekunePelt_Spotted
	{
		displayName = "Kunekune Pelt (Black & Tan)";
		descriptionShort = "A coarse, black-and-tan hide harvested from a New Zealand Kunekune pig.";
		hiddenSelectionsTextures[] =
		{
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_pelt_black_tan_co.paa",
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_pelt_black_tan_co.paa"
		};
	};

	class KunekunePelt_Brown: KunekunePelt_Spotted
	{
		displayName = "Kunekune Pelt (Dark Brown)";
		descriptionShort = "A coarse, dark brown hide harvested from a New Zealand Kunekune pig.";
		hiddenSelectionsTextures[] =
		{
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_pelt_brown_co.paa",
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_pelt_brown_co.paa"
		};
	};
	class PossumLegMeat: RabbitLegMeat
	{
		scope = 2;
		displayName = "Possum Leg";
		descriptionShort = "Stinky, foul-tasting meat harvested from a Brushtail Possum—rough going, but better than starving.";
	};

	class Animal_KiwiDE: Animal_GallusGallusDomesticusF_Brown
	{
		scope = 2;
		displayName = "Kiwi";
		descriptionShort = "A flightless, nocturnal New Zealand Kiwi bird foraging in the undergrowth.";
		model = "\NZAmbienceAndWildlife\Animals\Kiwi\Data\kiwi.p3d";
		hiddenSelections[] = {"camo"};
		hiddenSelectionsTextures[] = {"NZAmbienceAndWildlife\Animals\Kiwi\Data\kiwi_co.paa"};
		hiddenSelectionsMaterials[] = {"dz\animals\gallus_gallus_domesticus\data\gallus_gallus_domesticus.rvmat"};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 1;
				};
				class Walk2
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 2;
				};
				class Walk3
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 3;
				};
				class Walk4
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 4;
				};
				class Grazing1
				{
					soundLookupTable = "BirdGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 9;
				};
				class Grazing2
				{
					soundLookupTable = "BirdGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 10;
				};
				class Bodyfall
				{
					soundLookupTable = "BirdBodyfall_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 11;
				};
			};
			class Sounds
			{
				class HenChick { soundSet = ""; noise = "DeerRoarNoise"; id = 1; };
				class HenCluck_A { soundSet = ""; noise = "DeerRoarNoise"; id = 2; };
				class HenCluck_A_High { soundSet = ""; noise = "DeerRoarNoise"; id = 3; };
				class HenCluck_B { soundSet = ""; noise = "DeerRoarNoise"; id = 4; };
				class HenCluck_B_High { soundSet = ""; noise = "DeerRoarNoise"; id = 5; };
				class HenCluck_C { soundSet = ""; noise = "DeerRoarNoise"; id = 6; };
				class HenCluck_C_High { soundSet = ""; noise = "DeerRoarNoise"; id = 7; };
				class HenCluck_D { soundSet = ""; noise = "DeerRoarNoise"; id = 8; };
				class HenCluck_D_High { soundSet = ""; noise = "DeerRoarNoise"; id = 9; };
				class HenCluck_E { soundSet = ""; noise = "DeerRoarNoise"; id = 10; };
				class HenCluck_E_High { soundSet = ""; noise = "DeerRoarNoise"; id = 11; };
				class HenCluck_Silky { soundSet = ""; noise = "DeerRoarNoise"; id = 12; };
				class HenCluck_Silky_High { soundSet = ""; noise = "DeerRoarNoise"; id = 13; };
				class HenCrow_A { soundSet = ""; noise = "DeerRoarNoise"; id = 14; };
				class HenCrow_B { soundSet = ""; noise = "DeerRoarNoise"; id = 15; };
				class HenCrow_C { soundSet = ""; noise = "DeerRoarNoise"; id = 16; };
				class HenCrow_D { soundSet = ""; noise = "DeerRoarNoise"; id = 17; };
				class HenCrow_E { soundSet = ""; noise = "DeerRoarNoise"; id = 18; };
				class HenCrow_F { soundSet = ""; noise = "DeerRoarNoise"; id = 19; };
				class HenCrow_G { soundSet = ""; noise = "DeerRoarNoise"; id = 20; };
				class HenScream { soundSet = ""; noise = "DeerRoarNoise"; id = 21; };
				class BirdFlapping { soundSet = ""; noise = "DeerRoarNoise"; id = 22; };
				class BirdFlapping_short { soundSet = ""; noise = "DeerRoarNoise"; id = 23; };
				class BirdFlapping_mid { soundSet = ""; noise = "DeerRoarNoise"; id = 24; };
				class BirdFlapping_long { soundSet = ""; noise = "DeerRoarNoise"; id = 25; };
				class HenCrowX1 { soundSet = ""; noise = "DeerRoarNoise"; id = 26; };
			};
			class Damages
			{
				class Bite
				{
					damage = "DeerBiteDamage";
					id = 1;
				};
			};
		};
	};

	class DeadKiwi_DE: DeadChicken_Brown
	{
		scope = 2;
		displayName = "Dead Kiwi";
		descriptionShort = "A dead New Zealand Kiwi bird. Can be skinned with a knife.";
		model = "\NZAmbienceAndWildlife\Animals\Kiwi\Data\kiwi.p3d";
		hiddenSelections[] = {"camo"};
		hiddenSelectionsTextures[] = {"NZAmbienceAndWildlife\Animals\Kiwi\Data\kiwi_co.paa"};
		hiddenSelectionsMaterials[] = {"dz\animals\gallus_gallus_domesticus\data\gallus_gallus_domesticus.rvmat"};
	};
	class Animal_TahrDE: Animal_CapraHircus_Brown
	{
		scope = 2;
		displayName = "New Zealand Tahr";
		descriptionShort = "A rugged mountain-dwelling New Zealand Tahr with a thick shaggy coat and swept-back horns.";
		model = "\NZAmbienceAndWildlife\Animals\Tahr\Data\tahr.p3d";
		aiAgentTemplate = "Herbivores_TahrDE";
		hiddenSelections[] = {"camo"};
		hiddenSelectionsTextures[] = {"NZAmbienceAndWildlife\Animals\Tahr\Data\tahr_co.paa"};
		hiddenSelectionsMaterials[] = {"dz\animals\capra_hircus\data\brown_goat.rvmat"};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 250;
					healthLevels[] =
					{
						{1.0, {}},
						{0.7, {}},
						{0.5, {}},
						{0.3, {}},
						{0.0, {}}
					};
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[] = {"Zone_Head"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.15;
					canBleed = 0;
					class Health
					{
						hitpoints = 80;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 2; };
							class Blood { damage = 0; };
							class Shock { damage = 2; };
						};
						class Melee
						{
							class Health { damage = 1.5; };
							class Blood { damage = 0; };
							class Shock { damage = 1.5; };
						};
						class Infected
						{
							class Health { damage = 1.5; };
							class Blood { damage = 0; };
							class Shock { damage = 1.5; };
						};
					};
				};
				class Zone_Neck: Zone_Head
				{
					componentNames[] = {"Zone_Neck"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.05;
					class Health
					{
						hitpoints = 100;
						transferToGlobalCoef = 1;
					};
				};
				class Zone_Chest: Zone_Head
				{
					componentNames[] = {"Zone_Chest"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.05;
					class Health
					{
						hitpoints = 150;
						transferToGlobalCoef = 1;
					};
				};
				class Zone_Belly: Zone_Head
				{
					componentNames[] = {"Zone_Belly"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.05;
					class Health
					{
						hitpoints = 150;
						transferToGlobalCoef = 1;
					};
				};
				class Zone_Spine: Zone_Head
				{
					componentNames[] = {"Zone_Spine"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.05;
					class Health
					{
						hitpoints = 150;
						transferToGlobalCoef = 1;
					};
				};
				class Zone_Pelvis: Zone_Head
				{
					componentNames[] = {"Zone_Pelvis"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.05;
					class Health
					{
						hitpoints = 150;
						transferToGlobalCoef = 1;
					};
				};
				class Zone_Legs: Zone_Head
				{
					componentNames[] = {"Zone_Legs"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0;
					class Health
					{
						hitpoints = 100;
						transferToGlobalCoef = 1;
					};
				};
			};
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable = "HoofSmallWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 1;
				};
				class Walk2
				{
					soundLookupTable = "HoofSmallWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 2;
				};
				class Walk3
				{
					soundLookupTable = "HoofSmallWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 3;
				};
				class Walk4
				{
					soundLookupTable = "HoofSmallWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 4;
				};
				class Run1
				{
					soundLookupTable = "HoofSmallRun_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 5;
				};
				class Run2
				{
					soundLookupTable = "HoofSmallRun_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 6;
				};
				class Run3
				{
					soundLookupTable = "HoofSmallRun_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 7;
				};
				class Run4
				{
					soundLookupTable = "HoofSmallRun_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 8;
				};
				class Grazing1
				{
					soundLookupTable = "HoofSmallGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 9;
				};
				class Grazing2
				{
					soundLookupTable = "HoofSmallGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 10;
				};
				class Bodyfall
				{
					soundLookupTable = "HoofSmallBodyfall_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 11;
				};
				class Settle
				{
					soundLookupTable = "HoofSmallSettle_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 12;
				};
			};
			class Sounds
			{
				class GoatBleat_A { soundSet = "GoatBleat_A_SoundSet"; noise = "DeerRoarNoise"; id = 1; };
				class GoatBleat_B { soundSet = "GoatBleat_B_SoundSet"; noise = "DeerRoarNoise"; id = 2; };
				class GoatBleat_C { soundSet = "GoatBleat_C_SoundSet"; noise = "DeerRoarNoise"; id = 3; };
				class GoatBleat_D { soundSet = "GoatBleat_D_SoundSet"; noise = "DeerRoarNoise"; id = 4; };
				class GoatBleat_E { soundSet = "GoatBleat_E_SoundSet"; noise = "DeerRoarNoise"; id = 5; };
				class GoatBleat_F { soundSet = "GoatBleat_F_SoundSet"; noise = "DeerRoarNoise"; id = 6; };
				class GoatBleat_A_2 { soundSet = "GoatBleat_A_SoundSet"; noise = "DeerRoarNoise"; id = 7; };
				class GoatBleat_B_2 { soundSet = "GoatBleat_B_SoundSet"; noise = "DeerRoarNoise"; id = 8; };
				class GoatBleat_C_2 { soundSet = "GoatBleat_C_SoundSet"; noise = "DeerRoarNoise"; id = 9; };
				class GoatBleat_D_2 { soundSet = "GoatBleat_D_SoundSet"; noise = "DeerRoarNoise"; id = 10; };
				class GoatBleat_E_2 { soundSet = "GoatBleat_E_SoundSet"; noise = "DeerRoarNoise"; id = 11; };
				class GoatBleat_F_2 { soundSet = "GoatBleat_F_SoundSet"; noise = "DeerRoarNoise"; id = 12; };
				class GoatBleatX1 { soundSet = "GoatBleat_A_SoundSet"; noise = "DeerRoarNoise"; id = 13; };
				class GoatBleatX2 { soundSet = "GoatBleat_B_SoundSet"; noise = "DeerRoarNoise"; id = 14; };
				class GoatBleatX3 { soundSet = "GoatBleat_C_SoundSet"; noise = "DeerRoarNoise"; id = 15; };
				class GoatBleatX4 { soundSet = "GoatBleat_D_SoundSet"; noise = "DeerRoarNoise"; id = 16; };
				class GoatBleatX5 { soundSet = "GoatBleat_E_SoundSet"; noise = "DeerRoarNoise"; id = 17; };
			};

			class Damages
			{
				class Bite
				{
					damage = "DeerBiteDamage";
					id = 1;
				};
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item = "TahrSteakMeat";
				count = 4;
				quantityMinMaxCoef[] = {0.6, 1.0};
			};
			class ObtainedPelt
			{
				item = "TahrPelt";
				count = 1;
				itemZones[] = {"Zone_Chest", "Zone_Belly"};
				quantityCoef = 1;
				quantityMinMaxCoef[] = {0.8, 1.0};
				transferToolDamageCoef = 0;
				transferZoneDamageCoef = 0;
			};
			class ObtainedGuts
			{
				item = "Guts";
				count = 1;
				quantityMinMaxCoef[] = {0.5, 0.8};
			};
			class ObtainedBones
			{
				item = "Bone";
				count = 1;
				quantityMinMaxCoef[] = {0.8, 1.0};
				transferToolDamageCoef = 1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance = 0.4;
				};
			};
		};
	};
	class Animal_PossumDE: Animal_VulpesVulpes
	{
		scope = 2;
		displayName = "Brushtail Possum";
		descriptionShort = "A nocturnal New Zealand Brushtail Possum with thick red-brown fur and a bushy tail.";
		model = "\NZAmbienceAndWildlife\Animals\Possum\Data\possum.p3d";
		aiAgentTemplate = "AmbientLife_PossumDE";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable = "PawMediumWalk_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 1;
				};
				class Walk2
				{
					soundLookupTable = "PawMediumWalk_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 2;
				};
				class Walk3
				{
					soundLookupTable = "PawMediumWalk_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 3;
				};
				class Walk4
				{
					soundLookupTable = "PawMediumWalk_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 4;
				};
				class Run1
				{
					soundLookupTable = "PawMediumRun_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 5;
				};
				class Run2
				{
					soundLookupTable = "PawMediumRun_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 6;
				};
				class Run3
				{
					soundLookupTable = "PawMediumRun_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 7;
				};
				class Run4
				{
					soundLookupTable = "PawMediumRun_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 8;
				};
				class Bodyfall
				{
					soundLookupTable = "PawMediumBodyfall_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 11;
				};
				class Settle
				{
					soundLookupTable = "PawMediumSettle_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 12;
				};
				class Rest2standA
				{
					soundLookupTable = "PawMediumRest2standA_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 13;
				};
				class Rest2standB
				{
					soundLookupTable = "PawMediumRest2standB_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 14;
				};
				class Stand2restA
				{
					soundLookupTable = "PawMediumStand2restA_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 15;
				};
				class Stand2restB
				{
					soundLookupTable = "PawMediumStand2restB_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 16;
				};
				class Stand2restC
				{
					soundLookupTable = "PawMediumStand2restC_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 17;
				};
				class Jump
				{
					soundLookupTable = "PawMediumJump_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 18;
				};
				class Impact
				{
					soundLookupTable = "PawMediumImpact_LookupTable";
					noise = "WolfStepNoise";
					effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"};
					id = 19;
				};
			};
			class Sounds
			{
				class Red_Fox_Bark { soundSet = ""; noise = "WolfRoarNoise"; id = 1; };
				class Red_Fox_Death { soundSet = ""; noise = "WolfRoarNoise"; id = 2; };
				class Red_Fox_Eating { soundSet = ""; noise = "WolfRoarNoise"; id = 3; };
				class Red_Fox_Funny { soundSet = ""; noise = "WolfRoarNoise"; id = 4; };
				class Red_Fox_Nervous { soundSet = ""; noise = "WolfRoarNoise"; id = 5; };
				class Red_Fox_Scared { soundSet = ""; noise = "WolfRoarNoise"; id = 6; };
				class Red_Fox_Shake { soundSet = ""; noise = "WolfRoarNoise"; id = 7; };
			};
			class Damages
			{
				class Bite
				{
					damage = "WolfBiteDamage";
					id = 1;
				};
			};
		};
	}; 

	class DeadPossum_DE: DeadChicken_Brown
	{
		scope = 2;
		displayName = "Dead Brushtail Possum";
		descriptionShort = "A dead New Zealand Brushtail Possum. Can be skinned with a knife.";
		model = "\NZAmbienceAndWildlife\Animals\Possum\Data\possum.p3d";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
	};
	class KakapoBreastMeat: ChickenBreastMeat
	{
		scope = 2;
		displayName = "Kakapo Breast Fillet";
		descriptionShort = "Rich raw breast meat harvested from a New Zealand Kakapo.";
	};

	class KakapoLegMeat: RabbitLegMeat
	{
		scope = 2;
		displayName = "Kakapo Drumstick";
		descriptionShort = "Raw leg meat harvested from a New Zealand Kakapo.";
	};

	class KakapoFeather: ChickenFeather
	{
		scope = 2;
		displayName = "Kakapo Feather";
		descriptionShort = "A soft moss-green feather from a New Zealand Kakapo.";
		model = "\NZAmbienceAndWildlife\Animals\Kakapo\Data\kakapo_feathers.p3d";
		hiddenSelections[] = {"camo", "zbytek"};
		hiddenSelectionsTextures[] =
		{
			"NZAmbienceAndWildlife\Animals\Kakapo\Data\kakapo_feathers_co.paa",
			"NZAmbienceAndWildlife\Animals\Kakapo\Data\kakapo_feathers_co.paa"
		};
	};

	class Animal_KakapoDE: Animal_GallusGallusDomesticusF_Brown
	{
		scope = 2;
		displayName = "Kakapo";
		descriptionShort = "A large, flightless moss-green New Zealand night parrot with a curious temperament.";
		model = "\NZAmbienceAndWildlife\Animals\Kakapo\Data\kakapo.p3d";
		aiAgentTemplate = "AmbientLife_KakapoDE";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};

				class DamageSystem
		{
		class GlobalHealth
			{
			     class Health
				{
					hitpoints = 80;
					healthLevels[] =
					{
						{1.0, {}},
						{0.7, {}},
						{0.5, {}},
						{0.3, {}},
						{0.0, {}}
					};
				};
				  class Blood
				{
					hitpoints = 5000;
				};
			   };
		      };

		class AnimEvents
		{
			class Steps
			{
				class Walk1 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 1; };
				class Walk2 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 2; };
				class Walk3 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 3; };
				class Walk4 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 4; };
				class Run1 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 5; };
				class Run2 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 6; };
				class Run3 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 7; };
				class Run4 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 8; };
                                class Grazing1 { soundLookupTable = "BirdGrazing_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 9; };
				class Grazing2 { soundLookupTable = "BirdGrazing_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 10; };
				class Bodyfall { soundLookupTable = "BirdBodyfall_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 11; };
			};
			class Sounds
			{
				class HenChick { soundSet = ""; noise = "DeerRoarNoise"; id = 1; };
				class HenCluck_A { soundSet = ""; noise = "DeerRoarNoise"; id = 2; };
				class HenCluck_A_High { soundSet = ""; noise = "DeerRoarNoise"; id = 3; };
				class HenCluck_B { soundSet = ""; noise = "DeerRoarNoise"; id = 4; };
				class HenCluck_B_High { soundSet = ""; noise = "DeerRoarNoise"; id = 5; };
				class HenCluck_C { soundSet = ""; noise = "DeerRoarNoise"; id = 6; };
				class HenCluck_C_High { soundSet = ""; noise = "DeerRoarNoise"; id = 7; };
				class HenCluck_D { soundSet = ""; noise = "DeerRoarNoise"; id = 8; };
				class HenCluck_D_High { soundSet = ""; noise = "DeerRoarNoise"; id = 9; };
				class HenCluck_E { soundSet = ""; noise = "DeerRoarNoise"; id = 10; };
				class HenCluck_E_High { soundSet = ""; noise = "DeerRoarNoise"; id = 11; };
				class HenCluck_Silky { soundSet = ""; noise = "DeerRoarNoise"; id = 12; };
				class HenCluck_Silky_High { soundSet = ""; noise = "DeerRoarNoise"; id = 13; };
				class HenCrow_A { soundSet = ""; noise = "DeerRoarNoise"; id = 14; };
				class HenCrow_B { soundSet = ""; noise = "DeerRoarNoise"; id = 15; };
				class HenCrow_C { soundSet = ""; noise = "DeerRoarNoise"; id = 16; };
				class HenCrow_D { soundSet = ""; noise = "DeerRoarNoise"; id = 17; };
				class HenCrow_E { soundSet = ""; noise = "DeerRoarNoise"; id = 18; };
				class HenCrow_F { soundSet = ""; noise = "DeerRoarNoise"; id = 19; };
				class HenCrow_G { soundSet = ""; noise = "DeerRoarNoise"; id = 20; };
				class HenScream { soundSet = ""; noise = "DeerRoarNoise"; id = 21; };	
				class BirdFlapping { soundSet = ""; noise = "DeerRoarNoise"; id = 22; };
				class BirdFlapping_short { soundSet = ""; noise = "DeerRoarNoise"; id = 23; };
				class BirdFlapping_mid { soundSet = ""; noise = "DeerRoarNoise"; id = 24; };
				class BirdFlapping_long { soundSet = ""; noise = "DeerRoarNoise"; id = 25; };
				class HenCrowX1 { soundSet = ""; noise = "DeerRoarNoise"; id = 26; };
			};
			class Damages
			{
				class Bite
				{
					damage = "DeerBiteDamage";
					id = 1;
				};
			};
		};
	};

	class DeadKakapo_DE: DeadChicken_Brown
	{
		scope = 2;
		displayName = "Dead Kakapo";
		descriptionShort = "A dead New Zealand Kakapo. Can be skinned with a knife.";
		model = "\NZAmbienceAndWildlife\Animals\Kakapo\Data\kakapo.p3d";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};

	};
	class Animal_KunekuneDE_Base: Animal_SusScrofa
	{
		scope = 0;
		displayName = "Kunekune Pig";
		descriptionShort = "A small, plump New Zealand Kunekune pig with a short upturned snout and friendly temperament.";
		model = "\NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune.p3d";
		aiAgentTemplate = "Herbivores_KunekuneDE";
		hiddenSelections[] = {"camo", "fur"};
		hiddenSelectionsTextures[] =
		{
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_spotted_co.paa",
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_spotted_fur_ca.paa"
		};
		hiddenSelectionsMaterials[] =
		{
			"dz\animals\sus_scrofa\data\wild_boar.rvmat",
			"dz\animals\sus_scrofa\data\wild_boar_fur_sh.rvmat"
		};
		class enfanimsys
		{
			meshObject = "dz\animals\sus_scrofa\data\sus_scrofa_skeleton.xob";
			graphname = "dz\animals\animations\!graph_files\Herbivores\Herbivores_Graph.agr";
			defaultinstance = "dz\animals\animations\!graph_files\Herbivores\WildBoar_AnimInstance.asi";
			startnode = "Master_BoarAndPig_SM";
			skeletonName = "sus_scrofa_skeleton.xob";
		};
		class CommandMoveSettings
		{
			useSpeedMapping = 1;
			movementSpeedMapping[] = {0, 0.23, 0.55, 1.8, 4, 6.8};
		};
		class AnimEvents
		{
			class Sounds
			{
				class HogGrowl1 { soundSet = ""; noise = "DeerRoarNoise"; id = 17; };
				class HogGrowl2 { soundSet = ""; noise = "DeerRoarNoise"; id = 18; };
				class HogGrowl3 { soundSet = ""; noise = "DeerRoarNoise"; id = 19; };
				class HogGrowl4 { soundSet = ""; noise = "DeerRoarNoise"; id = 20; };
				class HogGrowl5 { soundSet = ""; noise = "DeerRoarNoise"; id = 21; };
			};
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item = "PigSteakMeat";
				count = 8;
				itemZones[] = {"Zone_Chest", "Zone_Belly", "Zone_Pelvis"};
				countByZone[] = {3, 2, 3};
				quantityMinMaxCoef[] = {0.5, 1};
			};
			class ObtainedPelt
			{
				item = "PigPelt";
				count = 1;
				itemZones[] = {"Zone_Chest", "Zone_Belly"};
				quantityCoef = 1;
				transferToolDamageCoef = 1;
			};
			class ObtainedGuts
			{
				item = "Guts";
				count = 2;
				quantityMinMaxCoef[] = {0.5, 0.8};
			};
			class ObtainedLard
			{
				item = "Lard";
				count = 1;
				quantityMinMaxCoef[] = {0.5, 0.8};
			};
			class ObtainedBones
			{
				item = "Bone";
				count = 2;
				quantityMinMaxCoef[] = {0.8, 1};
				transferToolDamageCoef = 1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance = 0.4;
				};
			};
		};
	};

	class Animal_KunekuneDE_Spotted: Animal_KunekuneDE_Base
	{
		scope = 2;
		displayName = "Kunekune Pig (Tan & Black)";
		hiddenSelectionsTextures[] =
		{
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_spotted_co.paa",
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_spotted_fur_ca.paa"
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item = "PigSteakMeat";
				count = 8;
				itemZones[] = {"Zone_Chest", "Zone_Belly", "Zone_Pelvis"};
				countByZone[] = {3, 2, 3};
				quantityMinMaxCoef[] = {0.5, 1};
			};
			class ObtainedPelt
			{
				item = "KunekunePelt_Spotted";
				count = 1;
				itemZones[] = {"Zone_Chest", "Zone_Belly"};
				quantityCoef = 1;
				transferToolDamageCoef = 1;
			};
			class ObtainedGuts
			{
				item = "Guts";
				count = 2;
				quantityMinMaxCoef[] = {0.5, 0.8};
			};
			class ObtainedLard
			{
				item = "Lard";
				count = 1;
				quantityMinMaxCoef[] = {0.5, 0.8};
			};
			class ObtainedBones
			{
				item = "Bone";
				count = 2;
				quantityMinMaxCoef[] = {0.8, 1};
				transferToolDamageCoef = 1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance = 0.4;
				};
			};
		};
	};

	class Animal_KunekuneDE_BlackTan: Animal_KunekuneDE_Base
	{
		scope = 2;
		displayName = "Kunekune Pig (Black & Tan)";
		hiddenSelectionsTextures[] =
		{
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_black_tan_co.paa",
			"NZAmbienceAndWildlife\Animals\Kunekune\Data\kunekune_black_tan_fur_ca.paa"
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item = "PigSteakMeat";
				count = 8;
				itemZones[] = {"Zone_Chest", "Zone_Belly", "Zone_Pelvis"};
				countByZone[] = {3, 2, 3};
				quantityMinMaxCoef[] = {0.5, 1};
			};
			class ObtainedPelt
			{
				item = "KunekunePelt_BlackTan";
				count = 1;
				itemZones[] = {"Zone_Chest", "Zone_Belly"};
				quantityCoef = 1;
				transferToolDamageCoef = 1;
			};
			class ObtainedGuts
			{
				item = "Guts";
				count = 2;
				quantityMinMaxCoef[] = {0.5, 0.8};
			};
			class ObtainedLard
			{
				item = "Lard";
				count = 1;
				quantityMinMaxCoef[] = {0.5, 0.8};
			};
			class ObtainedBones
			{
				item = "Bone";
				count = 2;
				quantityMinMaxCoef[] = {0.8, 1};
				transferToolDamageCoef = 1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance = 0.4;
				};
			};
		};
	};

	class Animal_KunekuneDE_Brown: Animal_KunekuneDE_Base
	{
		scope = 2;
		displayName = "Kunekune Pig (Dark Brown)";
		hiddenSelectionsTextures[] =
		{
			"dz\animals\sus_scrofa\data\wild_boar_brown_co.paa",
			"dz\animals\sus_scrofa\data\wild_boar_fur_ca.paa"
		};
		class Skinning
		{
			class ObtainedSteaks
			{
				item = "PigSteakMeat";
				count = 8;
				itemZones[] = {"Zone_Chest", "Zone_Belly", "Zone_Pelvis"};
				countByZone[] = {3, 2, 3};
				quantityMinMaxCoef[] = {0.5, 1};
			};
			class ObtainedPelt
			{
				item = "KunekunePelt_Brown";
				count = 1;
				itemZones[] = {"Zone_Chest", "Zone_Belly"};
				quantityCoef = 1;
				transferToolDamageCoef = 1;
			};
			class ObtainedGuts
			{
				item = "Guts";
				count = 2;
				quantityMinMaxCoef[] = {0.5, 0.8};
			};
			class ObtainedLard
			{
				item = "Lard";
				count = 1;
				quantityMinMaxCoef[] = {0.5, 0.8};
			};
			class ObtainedBones
			{
				item = "Bone";
				count = 2;
				quantityMinMaxCoef[] = {0.8, 1};
				transferToolDamageCoef = 1;
			};
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance = 0.4;
				};
			};
		};
	};
	class WekaMeat: ChickenBreastMeat
	{
		scope = 2;
		displayName = "Weka Meat";
		descriptionShort = "Raw meat harvested from a New Zealand Weka.";
	};

	class WekaFeather: ChickenFeather
	{
		scope = 2;
		displayName = "Weka Feather";
		descriptionShort = "A mottled chestnut-brown feather from a New Zealand Weka.";
	};

	class Animal_WekaDE: Animal_GallusGallusDomesticusF_Brown
	{
		scope = 2;
		displayName = "Weka";
		descriptionShort = "A curious, flightless brown New Zealand woodhen foraging in the scrub and pastures.";
		model = "\NZAmbienceAndWildlife\Animals\Weka\Data\weka.p3d";
		aiAgentTemplate = "AmbientLife_SilentBirdDE";
		hiddenSelections[] = {"camo"};
		hiddenSelectionsTextures[] = {"NZAmbienceAndWildlife\Animals\Weka\Data\weka_co.paa"};
		hiddenSelectionsMaterials[] = {"dz\animals\gallus_gallus_domesticus\data\gallus_gallus_domesticus.rvmat"};
		class AnimEvents
		{
			class Steps
			{
				class Walk1
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 1;
				};
				class Walk2
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 2;
				};
				class Walk3
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 3;
				};
				class Walk4
				{
					soundLookupTable = "BirdWalk_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 4;
				};
				class Grazing1
				{
					soundLookupTable = "BirdGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 9;
				};
				class Grazing2
				{
					soundLookupTable = "BirdGrazing_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 10;
				};
				class Bodyfall
				{
					soundLookupTable = "BirdBodyfall_LookupTable";
					noise = "DeerStepNoise";
					effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"};
					id = 11;
				};
			};
			class Sounds
			{
				class HenChick { soundSet = ""; noise = "DeerRoarNoise"; id = 1; };
				class HenCluck_A { soundSet = ""; noise = "DeerRoarNoise"; id = 2; };
				class HenCluck_A_High { soundSet = ""; noise = "DeerRoarNoise"; id = 3; };
				class HenCluck_B { soundSet = ""; noise = "DeerRoarNoise"; id = 4; };
				class HenCluck_B_High { soundSet = ""; noise = "DeerRoarNoise"; id = 5; };
				class HenCluck_C { soundSet = ""; noise = "DeerRoarNoise"; id = 6; };
				class HenCluck_C_High { soundSet = ""; noise = "DeerRoarNoise"; id = 7; };
				class HenCluck_D { soundSet = ""; noise = "DeerRoarNoise"; id = 8; };
				class HenCluck_D_High { soundSet = ""; noise = "DeerRoarNoise"; id = 9; };
				class HenCluck_E { soundSet = ""; noise = "DeerRoarNoise"; id = 10; };
				class HenCluck_E_High { soundSet = ""; noise = "DeerRoarNoise"; id = 11; };
				class HenCluck_Silky { soundSet = ""; noise = "DeerRoarNoise"; id = 12; };
				class HenCluck_Silky_High { soundSet = ""; noise = "DeerRoarNoise"; id = 13; };
				class HenCrow_A { soundSet = ""; noise = "DeerRoarNoise"; id = 14; };
				class HenCrow_B { soundSet = ""; noise = "DeerRoarNoise"; id = 15; };
				class HenCrow_C { soundSet = ""; noise = "DeerRoarNoise"; id = 16; };
				class HenCrow_D { soundSet = ""; noise = "DeerRoarNoise"; id = 17; };
				class HenCrow_E { soundSet = ""; noise = "DeerRoarNoise"; id = 18; };
				class HenCrow_F { soundSet = ""; noise = "DeerRoarNoise"; id = 19; };
				class HenCrow_G { soundSet = ""; noise = "DeerRoarNoise"; id = 20; };
				class HenScream { soundSet = ""; noise = "DeerRoarNoise"; id = 21; };
				class BirdFlapping { soundSet = ""; noise = "DeerRoarNoise"; id = 22; };
				class BirdFlapping_short { soundSet = ""; noise = "DeerRoarNoise"; id = 23; };
				class BirdFlapping_mid { soundSet = ""; noise = "DeerRoarNoise"; id = 24; };
				class BirdFlapping_long { soundSet = ""; noise = "DeerRoarNoise"; id = 25; };
				class HenCrowX1 { soundSet = ""; noise = "DeerRoarNoise"; id = 26; };
			};
			class Damages
			{
				class Bite
				{
					damage = "DeerBiteDamage";
					id = 1;
				};
			};
		};
	};

	class DeadWeka_DE: DeadChicken_Brown
	{
		scope = 2;
		displayName = "Dead Weka";
		descriptionShort = "A dead New Zealand Weka. Can be skinned with a knife.";
		model = "\NZAmbienceAndWildlife\Animals\Weka\Data\weka.p3d";
		hiddenSelections[] = {"camo"};
		hiddenSelectionsTextures[] = {"NZAmbienceAndWildlife\Animals\Weka\Data\weka_co.paa"};
		hiddenSelectionsMaterials[] = {"dz\animals\gallus_gallus_domesticus\data\gallus_gallus_domesticus.rvmat"};
	};

	class KororaBreastMeat: ChickenBreastMeat
	{
		scope = 2;
		displayName = "Korora Breast Meat";
		descriptionShort = "Raw breast meat harvested from a New Zealand Little Blue Penguin (Korora).";
	};

	class KororaLegMeat: RabbitLegMeat
	{
		scope = 2;
		displayName = "Korora Leg Meat";
		descriptionShort = "Raw leg meat harvested from a New Zealand Little Blue Penguin (Korora).";
	};

	class Animal_KororaDE: Animal_GallusGallusDomesticus
	{
		scope = 2;
		displayName = "Korora";
		descriptionShort = "A small native New Zealand little blue penguin (Korora) foraging along the coast.";
		model = "\NZAmbienceAndWildlife\Animals\Korora\Data\korora.p3d";
		aiAgentTemplate = "AmbientLife_SilentBirdDE";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		class AnimEvents
		{
			class Steps
			{
				class Walk1 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 1; };
				class Walk2 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 2; };
				class Walk3 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 3; };
				class Walk4 { soundLookupTable = "BirdWalk_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 4; };
				class Grazing1 { soundLookupTable = "BirdGrazing_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 9; };
				class Grazing2 { soundLookupTable = "BirdGrazing_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 10; };
				class Bodyfall { soundLookupTable = "BirdBodyfall_LookupTable"; noise = "DeerStepNoise"; effectSet[] = {"DeerStepEffect1", "DeerStepEffect2"}; id = 11; };
			};
			class Sounds
			{
				class HenChick { soundSet = ""; noise = "DeerRoarNoise"; id = 1; };
				class HenCluck_A { soundSet = ""; noise = "DeerRoarNoise"; id = 2; };
				class HenCluck_A_High { soundSet = ""; noise = "DeerRoarNoise"; id = 3; };
				class HenCluck_B { soundSet = ""; noise = "DeerRoarNoise"; id = 4; };
				class HenCluck_B_High { soundSet = ""; noise = "DeerRoarNoise"; id = 5; };
				class HenCluck_C { soundSet = ""; noise = "DeerRoarNoise"; id = 6; };
				class HenCluck_C_High { soundSet = ""; noise = "DeerRoarNoise"; id = 7; };
				class HenCluck_D { soundSet = ""; noise = "DeerRoarNoise"; id = 8; };
				class HenCluck_D_High { soundSet = ""; noise = "DeerRoarNoise"; id = 9; };
				class HenCluck_E { soundSet = ""; noise = "DeerRoarNoise"; id = 10; };
				class HenCluck_E_High { soundSet = ""; noise = "DeerRoarNoise"; id = 11; };
				class HenCluck_Silky { soundSet = ""; noise = "DeerRoarNoise"; id = 12; };
				class HenCluck_Silky_High { soundSet = ""; noise = "DeerRoarNoise"; id = 13; };
				class HenCrow_A { soundSet = ""; noise = "DeerRoarNoise"; id = 14; };
				class HenCrow_B { soundSet = ""; noise = "DeerRoarNoise"; id = 15; };
				class HenCrow_C { soundSet = ""; noise = "DeerRoarNoise"; id = 16; };
				class HenCrow_D { soundSet = ""; noise = "DeerRoarNoise"; id = 17; };
				class HenCrow_E { soundSet = ""; noise = "DeerRoarNoise"; id = 18; };
				class HenCrow_F { soundSet = ""; noise = "DeerRoarNoise"; id = 19; };
				class HenCrow_G { soundSet = ""; noise = "DeerRoarNoise"; id = 20; };
				class HenScream { soundSet = ""; noise = "DeerRoarNoise"; id = 21; };
				class BirdFlapping { soundSet = ""; noise = "DeerRoarNoise"; id = 22; };
				class BirdFlapping_short { soundSet = ""; noise = "DeerRoarNoise"; id = 23; };
				class BirdFlapping_mid { soundSet = ""; noise = "DeerRoarNoise"; id = 24; };
				class BirdFlapping_long { soundSet = ""; noise = "DeerRoarNoise"; id = 25; };
				class HenCrowX1 { soundSet = ""; noise = "DeerRoarNoise"; id = 26; };
			};
			class Damages
			{
				class Bite
				{
					damage = "DeerBiteDamage";
					id = 1;
				};
			};
		};
	};

	class DeadKorora_DE: DeadChicken_Brown
	{
		scope = 2;
		displayName = "Dead Korora";
		descriptionShort = "A dead New Zealand Korora. Can be skinned with a knife.";
		model = "\NZAmbienceAndWildlife\Animals\Korora\Data\korora.p3d";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
	};
	class MoaSteakMeat: CowSteakMeat
        {
	        scope = 2;
	        displayName = "Moa Steak";
	        descriptionShort = "A massive, thick slab of raw meat carved from a prehistoric Giant Moa.";
        };

	class MoaFeather: ChickenFeather
	{
		scope = 2;
		displayName = "Moa Feathers";
		descriptionShort = "Long, coarse, hair-like plumage harvested from a Giant Moa.";
	};

	class Animal_MoaDE: ZombieMaleBase
	{
		scope = 2;
		vehicleClass = "Zombie";
		storageCategory = 3;
		displayName = "Giant Moa";
		descriptionShort = "A towering, flightless prehistoric New Zealand Giant Moa. Fiercely territorial if approached or provoked.";
		model = "\NZAmbienceAndWildlife\Animals\Moa\Data\moa.p3d";
		aiAgentTemplate = "InfectedMale";
		attackSounds = "";
		spottedSounds = "";
		chaseSounds = "";
		idleSounds = "";
		meleeAmmo = "MeleeBear";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		class AttackActions
		{
			class AttackLong
			{
				attackName = "attackLong";
				ammoType = "MeleeBear";
				stanceName = "erect";
				moveAnimNames[] = {"run", "sprint"};
				minDistance = 0.75;
				distance = 2.6;
				time = 2.5;
				yawAngle = 0;
				pitchAngle = 0;
				attackWidth = 2.4;
				repeatable = 0;
				cooldown = 2.75;
			};
			class AttackRun
			{
				attackName = "attackRun";
				ammoType = "MeleeBear";
				stanceName = "erect";
				moveAnimNames[] = {"run", "sprint"};
				minDistance = 0.5;
				distance = 2.4;
				time = 1;
				yawAngle = 0;
				pitchAngle = 0;
				attackWidth = 2.2;
				repeatable = 1;
				cooldown = 1.25;
			};
			class AttackShort
			{
				attackName = "attackShort";
				ammoType = "MeleeBear";
				stanceName = "erect";
				moveAnimNames[] = {"idle", "walk"};
				minDistance = 0.5;
				distance = 2.4;
				time = 1;
				yawAngle = 0;
				pitchAngle = 0;
				attackWidth = 2.2;
				repeatable = 1;
				cooldown = 1.25;
			};
			class AttackShortLow
			{
				attackName = "attackShortLow";
				ammoType = "MeleeBear";
				stanceName = "erect";
				moveAnimNames[] = {"idle", "walk", "run"};
				minDistance = 0;
				distance = 2.5;
				time = 1;
				yawAngle = 0;
				pitchAngle = -45;
				attackWidth = 2.2;
				repeatable = 1;
				cooldown = 1.25;
			};
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 850;
					healthLevels[] =
					{
						{1, {}},
						{0.7, {}},
						{0.5, {}},
						{0.3, {}},
						{0, {}}
					};
				};
			};
			class DamageZones
			{
				class Head
				{
					class Health
					{
						hitpoints = 260;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile { class Health { damage = 1.5; }; };
						class Melee { class Health { damage = 0.7; }; };
						class FragGrenade { class Health { damage = 3; }; };
					};
					componentNames[] = {"Head", "Neck"};
					fatalInjuryCoef = 0.1;
				};
				class Torso
				{
					class Health
					{
						hitpoints = 850;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Melee { class Health { damage = 1.2; }; };
						class FragGrenade { class Health { damage = 2; }; };
						class Projectile { class Health { damage = 1.42; }; };
					};
					componentNames[] = {"Spine1", "Spine3"};
					fatalInjuryCoef = -1;
				};
				class LeftLeg
				{
					class Health
					{
						hitpoints = 500;
						transferToGlobalCoef = 0.5;
					};
					class ArmorType
					{
						class FragGrenade { class Health { damage = 2; }; };
					};
					componentNames[] = {"LeftLeg", "LeftUpLeg"};
					fatalInjuryCoef = -1;
				};
				class RightLeg: LeftLeg
				{
					componentNames[] = {"RightLeg", "RightUpLeg"};
					fatalInjuryCoef = -1;
				};
			};
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1 { soundLookupTable = "HoofMediumWalk_LookupTable"; noise = "BearStepNoise"; id = 1; };
				class Walk2 { soundLookupTable = "HoofMediumWalk_LookupTable"; noise = "BearStepNoise"; id = 2; };
				class Walk3 { soundLookupTable = "HoofMediumWalk_LookupTable"; noise = "BearStepNoise"; id = 3; };
				class Walk4 { soundLookupTable = "HoofMediumWalk_LookupTable"; noise = "BearStepNoise"; id = 4; };
				class Run1 { soundLookupTable = "HoofMediumRun_LookupTable"; noise = "BearStepNoise"; id = 5; };
				class Run2 { soundLookupTable = "HoofMediumRun_LookupTable"; noise = "BearStepNoise"; id = 6; };
				class Run3 { soundLookupTable = "HoofMediumRun_LookupTable"; noise = "BearStepNoise"; id = 7; };
				class Run4 { soundLookupTable = "HoofMediumRun_LookupTable"; noise = "BearStepNoise"; id = 8; };
				class Sprint1 { soundLookupTable = "HoofMediumRun_LookupTable"; noise = "BearStepNoise"; id = 9; };
				class Sprint2 { soundLookupTable = "HoofMediumRun_LookupTable"; noise = "BearStepNoise"; id = 10; };
				class Sprint3 { soundLookupTable = "HoofMediumRun_LookupTable"; noise = "BearStepNoise"; id = 11; };
				class Sprint4 { soundLookupTable = "HoofMediumRun_LookupTable"; noise = "BearStepNoise"; id = 12; };
				class landFeetErc { soundLookupTable = "HoofMediumBodyfall_LookupTable"; noise = "BearStepNoise"; id = 21; };
				class landFootErc { soundLookupTable = "HoofMediumBodyfall_LookupTable"; noise = "BearStepNoise"; id = 22; };
				class Bodyfall { soundLookupTable = "HoofMediumBodyfall_LookupTable"; noise = "BearStepNoise"; id = 23; };
			};
			class Sounds
			{
				class Attack_Light1 { soundSet = ""; id = 1; };
				class Attack_Light2 { soundSet = ""; id = 2; };
				class Attack_Heavy1 { soundSet = ""; id = 3; };
				class Attack_Heavy2 { soundSet = ""; id = 4; };
				class TwoHands { soundSet = ""; id = 5; };
			};
			class SoundVoice
			{
				class LightHit { soundSet = ""; id = 1; };
				class HeavyHit { soundSet = ""; id = 2; };
				class Attack { soundSet = ""; id = 5; };
				class Jump { soundSet = ""; id = 10; };
				class Land { soundSet = ""; id = 11; };
				class CallToArmsShort { soundSet = ""; id = 20; };
			};
		};
				class Skinning
		{
			class ObtainedFeathers
			{
				item = "MoaFeather";
				count = 1;
				quantityMinMaxCoef[] = {1.0, 1.0};
			};
			class ObtainedGuts
			{
				item = "Guts";
				count = 2;
				quantityMinMaxCoef[] = {0.7, 1.0};
			};
			class ObtainedBones
			{
				item = "Bone";
				count = 2;
				quantityMinMaxCoef[] = {1.0, 1.0};
			};
			class ObtainedHooks
			{
				item = "BoneHook";
				count = 2;
				quantityMinMaxCoef[] = {1.0, 1.0};
			};
		};
	  };
   };