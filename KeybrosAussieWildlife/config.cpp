class CfgPatches
{
	class KeybrosAussieWildlife
	{
		units[] =
		{
			"Animal_KB_Koala",
			"Animal_KB_DropBear",
			"Animal_KB_Yowie",
			"KB_DeadKoala",
			"KB_DeadDropBear",
			"KB_KoalaMeat",
			"KB_DropBearMeat",
			"KB_YowieMeat",
			"KB_KoalaPelt",
			"KB_DropBearPelt",
			"KB_YowiePelt"
		};
		weapons[] = {};
		requiredVersion = 0.1;
		// Add "KeybrosCore" here once Keybros Core is on the Workshop. A server won't start while a
		// required mod is missing.
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Scripts",
			"DZ_Sounds_Effects",
			"DZ_AI",
			"DZ_Animals",
			"DZ_Animals_vulpes_vulpes",
			"DZ_Animals_ursus_arctos",
			"DZ_Animals_sus_scrofa",
			"DZ_Characters_Zombies",
			"DZ_Gear_Food",
			"DZ_Gear_Consumables"
		};
	};
};

class CfgMods
{
	class KeybrosAussieWildlife
	{
		dir = "KeybrosAussieWildlife";
		picture = "";
		action = "";
		hideName = 1;
		hidePicture = 1;
		name = "Keybros Aussie Wildlife";
		credits = "KeybroAU";
		author = "KeybroAU";
		authorID = "0";
		version = "0.1";
		extra = 0;
		type = "mod";
		dependencies[] = {"World", "Mission"};
		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"KeybrosAussieWildlife/scripts/4_World"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"KeybrosAussieWildlife/scripts/5_Mission"};
			};
		};
	};
};

class CfgAmmo
{
	class MeleeDamage;
	class MeleeBear: MeleeDamage
	{
		class DamageApplied;
	};
	// KB_Yowie.c lands every hit on the torso, so the health here is what an unarmoured player loses.
	class MeleeKBYowie: MeleeBear
	{
		class DamageApplied: DamageApplied
		{
			class Health
			{
				damage = 25;
			};
		};
	};
};

class CfgSoundShaders
{
	class KB_Koala_Bellow_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\koala_bellow", 1}};
		volume = 0.8;
		range = 220;
		limitation = 0;
	};
	class KB_Koala_Squeal_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\koala_squeal", 1}};
		volume = 0.7;
		range = 120;
		limitation = 0;
	};
	class KB_DropBear_Shriek_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\dropbear_shriek", 1}};
		volume = 1;
		range = 260;
		limitation = 0;
	};
	class KB_DropBear_Growl1_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\dropbear_growl1", 1}};
		volume = 0.8;
		range = 90;
		limitation = 0;
	};
	class KB_DropBear_Growl2_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\dropbear_growl2", 1}};
		volume = 0.8;
		range = 90;
		limitation = 0;
	};
	class KB_Yowie_Whoop1_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\yowie_whoop1", 1}};
		volume = 0.9;
		range = 700;
		limitation = 0;
	};
	class KB_Yowie_Whoop2_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\yowie_whoop2", 1}};
		volume = 0.9;
		range = 700;
		limitation = 0;
	};
	class KB_Yowie_Roar1_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\yowie_roar1", 1}};
		volume = 1;
		range = 450;
		limitation = 0;
	};
	class KB_Yowie_Roar2_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\yowie_roar2", 1}};
		volume = 1;
		range = 450;
		limitation = 0;
	};
	class KB_Yowie_Grunt_SoundShader
	{
		samples[] = {{"\KeybrosAussieWildlife\sounds\yowie_grunt", 1}};
		volume = 0.8;
		range = 80;
		limitation = 0;
	};
};

class CfgSoundSets
{
	class KB_Animal_SoundSet_Base
	{
		sound3DProcessingType = "character3DProcessingType";
		volumeCurve = "characterAttenuationCurve";
		spatial = 1;
		doppler = 0;
		loop = 0;
	};
	class KB_Koala_Bellow_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_Koala_Bellow_SoundShader"};
	};
	class KB_Koala_Squeal_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_Koala_Squeal_SoundShader"};
	};
	class KB_DropBear_Shriek_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_DropBear_Shriek_SoundShader"};
	};
	class KB_DropBear_Growl1_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_DropBear_Growl1_SoundShader"};
	};
	class KB_DropBear_Growl2_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_DropBear_Growl2_SoundShader"};
	};
	class KB_Yowie_Whoop1_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_Yowie_Whoop1_SoundShader"};
	};
	class KB_Yowie_Whoop2_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_Yowie_Whoop2_SoundShader"};
	};
	class KB_Yowie_Roar1_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_Yowie_Roar1_SoundShader"};
	};
	class KB_Yowie_Roar2_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_Yowie_Roar2_SoundShader"};
	};
	class KB_Yowie_Grunt_SoundSet: KB_Animal_SoundSet_Base
	{
		soundShaders[] = {"KB_Yowie_Grunt_SoundShader"};
	};
};

class CfgAIBehaviours
{
	class AmbientLife_KB_Koala
	{
		HeadLookBoneName = "pin_lookat";
		teamName = "AmbientLife";
		class PathAgent
		{
			radius = 0.3;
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
					walkWeight = 15;
					idle1Weight = 35;
					idle2Weight = 25;
					idle3Weight = 25;
					walkingDurationMin = 5;
					walkingDurationMax = 15;
					idle1DurationMin = 10;
					idle1DurationMax = 40;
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
					lookWeight = 40;
					sniffWeight = 20;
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
						maxSpeed = 1.8;
						minSpeed = 1;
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
			rangeMax = 12;
			rangeShotMin = 100;
			rangeShotMax = 300;
			class NoiseStrengthTeamMultipliers
			{
				BigGame = 0.8;
				Zombies = 1;
				Player = 1;
			};
		};
		class TargetSystemAmbientLife
		{
			visionManSizeStand = 1.5;
			visionManSizeCrouch = 0.8;
			visionManSizeProne = 0.45;
			visionRangeMin = 2;
			visionRangeMax = 8;
			visionNightMinMult = 1;
			visionNightMaxMult = 0.5;
		};
	};
	class AmbientLife_KB_DropBear
	{
		HeadLookBoneName = "pin_lookat";
		teamName = "AmbientLife";
		class PathAgent
		{
			radius = 0.3;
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
					walkWeight = 15;
					idle1Weight = 35;
					idle2Weight = 25;
					idle3Weight = 25;
					walkingDurationMin = 5;
					walkingDurationMax = 15;
					idle1DurationMin = 10;
					idle1DurationMax = 40;
					idle2DurationMin = 5;
					idle2DurationMax = 20;
					idle3DurationMin = 2;
					idle3DurationMax = 6;
					class WalkingMovement
					{
						maxSpeed = 0.4;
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
					lookWeight = 40;
					sniffWeight = 20;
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
						maxSpeed = 4.5;
						minSpeed = 1;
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
			rangeMax = 8;
			rangeShotMin = 100;
			rangeShotMax = 300;
			class NoiseStrengthTeamMultipliers
			{
				BigGame = 0.8;
				Zombies = 1;
				Player = 1;
			};
		};
		class TargetSystemAmbientLife
		{
			visionManSizeStand = 1.5;
			visionManSizeCrouch = 0.8;
			visionManSizeProne = 0.45;
			visionRangeMin = 2;
			visionRangeMax = 6;
			visionNightMinMult = 1;
			visionNightMaxMult = 0.5;
		};
	};
};

class CfgVehicles
{
	class Animal_VulpesVulpes;
	class ZombieMaleBase;
	class DeadFox;
	class Pelt_Base;
	class RabbitLegMeat;
	class GoatSteakMeat;
	class CowSteakMeat;
	class Animal_KB_Koala: Animal_VulpesVulpes
	{
		scope = 2;
		displayName = "Koala";
		descriptionShort = "A sleepy koala. Slow on the ground and hopeless at running away.";
		model = "\KeybrosAussieWildlife\data\koala.p3d";
		aiAgentTemplate = "AmbientLife_KB_Koala";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 60;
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
				class Shock
				{
					hitpoints = 100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[] = {"Zone_Head"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.4;
					canBleed = 0;
					class Health
					{
						hitpoints = 30;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.5; };
							class Blood { damage = 0; };
							class Shock { damage = 1.5; };
						};
						class Melee
						{
							class Health { damage = 1.5; };
							class Blood { damage = 0; };
							class Shock { damage = 1.5; };
						};
					};
				};
				class Zone_Neck
				{
					componentNames[] = {"Zone_Neck"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.2;
					canBleed = 0;
					class Health
					{
						hitpoints = 36;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.2; };
							class Blood { damage = 0; };
							class Shock { damage = 1.2; };
						};
						class Melee
						{
							class Health { damage = 1.2; };
							class Blood { damage = 0; };
							class Shock { damage = 1.2; };
						};
					};
				};
				class Zone_Chest
				{
					componentNames[] = {"Zone_Chest"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.1;
					canBleed = 0;
					class Health
					{
						hitpoints = 60;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
						class Melee
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
					};
				};
				class Zone_Belly
				{
					componentNames[] = {"Zone_Belly"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.05;
					canBleed = 0;
					class Health
					{
						hitpoints = 60;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
						class Melee
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
					};
				};
				class Zone_Pelvis
				{
					componentNames[] = {"Zone_Pelvis"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.05;
					canBleed = 0;
					class Health
					{
						hitpoints = 60;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
						class Melee
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
					};
				};
				class Zone_Legs
				{
					componentNames[] = {"Zone_Legs"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0;
					canBleed = 0;
					class Health
					{
						hitpoints = 60;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 0.7; };
							class Blood { damage = 0; };
							class Shock { damage = 0.7; };
						};
						class Melee
						{
							class Health { damage = 0.7; };
							class Blood { damage = 0; };
							class Shock { damage = 0.7; };
						};
					};
				};
			};
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 1; };
				class Walk2 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 2; };
				class Walk3 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 3; };
				class Walk4 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 4; };
				class Run1 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 5; };
				class Run2 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 6; };
				class Run3 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 7; };
				class Run4 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 8; };
				class Bodyfall { soundLookupTable = "PawMediumBodyfall_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 11; };
				class Settle { soundLookupTable = "PawMediumSettle_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 12; };
				class Rest2standA { soundLookupTable = "PawMediumRest2standA_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 13; };
				class Rest2standB { soundLookupTable = "PawMediumRest2standB_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 14; };
				class Stand2restA { soundLookupTable = "PawMediumStand2restA_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 15; };
				class Stand2restB { soundLookupTable = "PawMediumStand2restB_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 16; };
				class Stand2restC { soundLookupTable = "PawMediumStand2restC_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 17; };
				class Jump { soundLookupTable = "PawMediumJump_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 18; };
				class Impact { soundLookupTable = "PawMediumImpact_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 19; };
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
			};
		};
	};
	class Animal_KB_DropBear: Animal_VulpesVulpes
	{
		scope = 2;
		displayName = "Drop Bear";
		descriptionShort = "Looks like a koala until you notice the teeth. Watch the trees.";
		model = "\KeybrosAussieWildlife\data\dropbear.p3d";
		aiAgentTemplate = "AmbientLife_KB_DropBear";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		// The fox's own setup, but dropbear.asi has a claw swipe in place of the fox's jump. build.ps1
		// makes that file from the fox's.
		class enfanimsys
		{
			meshObject = "dz\animals\vulpes_vulpes\data\vulpes_vulpes_skeleton.xob";
			graphname = "dz\animals\animations\!graph_files\AmbientLife\AmbientLife_Graph.agr";
			defaultinstance = "KeybrosAussieWildlife\anim\dropbear.asi";
			startnode = "Master_SM";
			skeletonName = "vulpes_vulpes_skeleton.xob";
		};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 180;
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
				class Shock
				{
					hitpoints = 100;
				};
			};
			class DamageZones
			{
				class Zone_Head
				{
					componentNames[] = {"Zone_Head"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.4;
					canBleed = 0;
					class Health
					{
						hitpoints = 90;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.5; };
							class Blood { damage = 0; };
							class Shock { damage = 1.5; };
						};
						class Melee
						{
							class Health { damage = 1.5; };
							class Blood { damage = 0; };
							class Shock { damage = 1.5; };
						};
					};
				};
				class Zone_Neck
				{
					componentNames[] = {"Zone_Neck"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.2;
					canBleed = 0;
					class Health
					{
						hitpoints = 108;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.2; };
							class Blood { damage = 0; };
							class Shock { damage = 1.2; };
						};
						class Melee
						{
							class Health { damage = 1.2; };
							class Blood { damage = 0; };
							class Shock { damage = 1.2; };
						};
					};
				};
				class Zone_Chest
				{
					componentNames[] = {"Zone_Chest"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.1;
					canBleed = 0;
					class Health
					{
						hitpoints = 180;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
						class Melee
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
					};
				};
				class Zone_Belly
				{
					componentNames[] = {"Zone_Belly"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.05;
					canBleed = 0;
					class Health
					{
						hitpoints = 180;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
						class Melee
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
					};
				};
				class Zone_Pelvis
				{
					componentNames[] = {"Zone_Pelvis"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.05;
					canBleed = 0;
					class Health
					{
						hitpoints = 180;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
						class Melee
						{
							class Health { damage = 1.0; };
							class Blood { damage = 0; };
							class Shock { damage = 1.0; };
						};
					};
				};
				class Zone_Legs
				{
					componentNames[] = {"Zone_Legs"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0;
					canBleed = 0;
					class Health
					{
						hitpoints = 180;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 0.7; };
							class Blood { damage = 0; };
							class Shock { damage = 0.7; };
						};
						class Melee
						{
							class Health { damage = 0.7; };
							class Blood { damage = 0; };
							class Shock { damage = 0.7; };
						};
					};
				};
			};
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 1; };
				class Walk2 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 2; };
				class Walk3 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 3; };
				class Walk4 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 4; };
				class Run1 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 5; };
				class Run2 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 6; };
				class Run3 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 7; };
				class Run4 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 8; };
				class Bodyfall { soundLookupTable = "PawMediumBodyfall_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 11; };
				class Settle { soundLookupTable = "PawMediumSettle_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 12; };
				class Rest2standA { soundLookupTable = "PawMediumRest2standA_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 13; };
				class Rest2standB { soundLookupTable = "PawMediumRest2standB_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 14; };
				class Stand2restA { soundLookupTable = "PawMediumStand2restA_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 15; };
				class Stand2restB { soundLookupTable = "PawMediumStand2restB_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 16; };
				class Stand2restC { soundLookupTable = "PawMediumStand2restC_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 17; };
				class Jump { soundLookupTable = "PawMediumJump_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 18; };
				class Impact { soundLookupTable = "PawMediumImpact_LookupTable"; noise = "WolfStepNoise"; effectSet[] = {"WolfStepEffect1", "WolfStepEffect2"}; id = 19; };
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
			};
		};
	};
	class Animal_KB_Yowie: ZombieMaleBase
	{
		scope = 2;
		vehicleClass = "Zombie";
		displayName = "Yowie";
		descriptionShort = "Australia's hairy giant of the bush. If you can smell it, you're already too close.";
		model = "\KeybrosAussieWildlife\data\yowie.p3d";
		aiAgentTemplate = "InfectedMale";
		attackSounds = "";
		spottedSounds = "";
		chaseSounds = "";
		idleSounds = "";
		meleeAmmo = "MeleeKBYowie";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		class AttackActions
		{
			class AttackLong
			{
				attackName = "attackLong";
				ammoType = "MeleeKBYowie";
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
				ammoType = "MeleeKBYowie";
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
				ammoType = "MeleeKBYowie";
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
				ammoType = "MeleeKBYowie";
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
					hitpoints = 900;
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
				class Head
				{
					componentNames[] = {"Head", "Neck"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = 0.1;
					canBleed = 0;
					class Health
					{
						hitpoints = 260;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.5; };
							class Blood { damage = 0; };
							class Shock { damage = 1.5; };
						};
						class Melee
						{
							class Health { damage = 1.5; };
							class Blood { damage = 0; };
							class Shock { damage = 1.5; };
						};
					};
				};
				class Torso
				{
					componentNames[] = {"Spine1", "Spine3", "Pelvis"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = -1;
					canBleed = 0;
					class Health
					{
						hitpoints = 900;
						transferToGlobalCoef = 1;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1.2; };
							class Blood { damage = 0; };
							class Shock { damage = 1.2; };
						};
						class Melee
						{
							class Health { damage = 1.2; };
							class Blood { damage = 0; };
							class Shock { damage = 1.2; };
						};
					};
				};
				class LeftArm
				{
					componentNames[] = {"LeftArm", "LeftForeArm", "LeftHand"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = -1;
					canBleed = 0;
					class Health
					{
						hitpoints = 400;
						transferToGlobalCoef = 0.5;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1; };
							class Blood { damage = 0; };
							class Shock { damage = 1; };
						};
						class Melee
						{
							class Health { damage = 1; };
							class Blood { damage = 0; };
							class Shock { damage = 1; };
						};
					};
				};
				class LeftLeg
				{
					componentNames[] = {"LeftUpLeg", "LeftLeg", "LeftFoot"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = -1;
					canBleed = 0;
					class Health
					{
						hitpoints = 500;
						transferToGlobalCoef = 0.5;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1; };
							class Blood { damage = 0; };
							class Shock { damage = 1; };
						};
						class Melee
						{
							class Health { damage = 1; };
							class Blood { damage = 0; };
							class Shock { damage = 1; };
						};
					};
				};
				class RightArm
				{
					componentNames[] = {"RightArm", "RightForeArm", "RightHand"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = -1;
					canBleed = 0;
					class Health
					{
						hitpoints = 400;
						transferToGlobalCoef = 0.5;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1; };
							class Blood { damage = 0; };
							class Shock { damage = 1; };
						};
						class Melee
						{
							class Health { damage = 1; };
							class Blood { damage = 0; };
							class Shock { damage = 1; };
						};
					};
				};
				class RightLeg
				{
					componentNames[] = {"RightUpLeg", "RightLeg", "RightFoot"};
					transferToZonesNames[] = {};
					transferToZonesCoefs[] = {};
					fatalInjuryCoef = -1;
					canBleed = 0;
					class Health
					{
						hitpoints = 500;
						transferToGlobalCoef = 0.5;
					};
					class ArmorType
					{
						class Projectile
						{
							class Health { damage = 1; };
							class Blood { damage = 0; };
							class Shock { damage = 1; };
						};
						class Melee
						{
							class Health { damage = 1; };
							class Blood { damage = 0; };
							class Shock { damage = 1; };
						};
					};
				};
			};
		};
		class AnimEvents
		{
			class Steps
			{
				class Walk1 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "BearStepNoise"; id = 1; };
				class Walk2 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "BearStepNoise"; id = 2; };
				class Walk3 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "BearStepNoise"; id = 3; };
				class Walk4 { soundLookupTable = "PawMediumWalk_LookupTable"; noise = "BearStepNoise"; id = 4; };
				class Run1 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "BearStepNoise"; id = 5; };
				class Run2 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "BearStepNoise"; id = 6; };
				class Run3 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "BearStepNoise"; id = 7; };
				class Run4 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "BearStepNoise"; id = 8; };
				class Sprint1 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "BearStepNoise"; id = 9; };
				class Sprint2 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "BearStepNoise"; id = 10; };
				class Sprint3 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "BearStepNoise"; id = 11; };
				class Sprint4 { soundLookupTable = "PawMediumRun_LookupTable"; noise = "BearStepNoise"; id = 12; };
				class landFeetErc { soundLookupTable = "PawMediumBodyfall_LookupTable"; noise = "BearStepNoise"; id = 21; };
				class landFootErc { soundLookupTable = "PawMediumBodyfall_LookupTable"; noise = "BearStepNoise"; id = 22; };
				class Bodyfall { soundLookupTable = "PawMediumBodyfall_LookupTable"; noise = "BearStepNoise"; id = 23; };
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
			class ObtainedSteaks
			{
				item = "KB_YowieMeat";
				count = 8;
				quantityMinMaxCoef[] = {0.7, 1.0};
			};
			class ObtainedPelt
			{
				item = "KB_YowiePelt";
				count = 1;
				itemZones[] = {"Torso"};
				quantityCoef = 1;
				transferToolDamageCoef = 0;
				transferZoneDamageCoef = 0;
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
				quantityMinMaxCoef[] = {0.7, 1.0};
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
	class KB_DeadKoala: DeadFox
	{
		scope = 2;
		displayName = "Dead Koala";
		descriptionShort = "A dead koala. Skin it with a knife.";
		model = "\KeybrosAussieWildlife\data\koala_dead.p3d";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		weight = 3000;
		itemSize[] = {4, 4};
		inventorySlot[] = {};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 100;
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
		class Skinning
		{
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance = 0.3;
				};
			};
		};
	};
	class KB_DeadDropBear: DeadFox
	{
		scope = 2;
		displayName = "Dead Drop Bear";
		descriptionShort = "A dead drop bear. Skin it with a knife before its mates turn up.";
		model = "\KeybrosAussieWildlife\data\dropbear_dead.p3d";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		weight = 24000;
		itemSize[] = {6, 6};
		inventorySlot[] = {};
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 100;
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
		class Skinning
		{
			class BloodInfectionSettings
			{
				class Salmonella
				{
					chance = 0.4;
				};
			};
		};
	};
	class KB_KoalaMeat: RabbitLegMeat
	{
		scope = 2;
		displayName = "Koala Leg";
		descriptionShort = "Raw koala meat. Tough, stringy and smells of eucalyptus.";
	};
	class KB_DropBearMeat: GoatSteakMeat
	{
		scope = 2;
		displayName = "Drop Bear Steak";
		descriptionShort = "Raw drop bear meat. Better you eating it than the other way round.";
	};
	class KB_YowieMeat: CowSteakMeat
	{
		scope = 2;
		displayName = "Yowie Steak";
		descriptionShort = "A thick slab of raw yowie meat.";
	};
	class KB_KoalaPelt: Pelt_Base
	{
		scope = 2;
		displayName = "Koala Pelt";
		descriptionShort = "A small, thick grey koala hide.";
		model = "\KeybrosAussieWildlife\data\koala_pelt.p3d";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		weight = 500;
		itemSize[] = {3, 2};
		peltGain = 1;
		leatherYield = 1;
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
	class KB_DropBearPelt: Pelt_Base
	{
		scope = 2;
		displayName = "Drop Bear Pelt";
		descriptionShort = "A dark, scarred drop bear hide.";
		model = "\KeybrosAussieWildlife\data\dropbear_pelt.p3d";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		weight = 1500;
		itemSize[] = {4, 3};
		peltGain = 2;
		leatherYield = 2;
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
	class KB_YowiePelt: Pelt_Base
	{
		scope = 2;
		displayName = "Yowie Pelt";
		descriptionShort = "A huge shaggy hide. Good luck getting anyone to believe you.";
		model = "\KeybrosAussieWildlife\data\yowie_pelt.p3d";
		hiddenSelections[] = {};
		hiddenSelectionsTextures[] = {};
		hiddenSelectionsMaterials[] = {};
		weight = 3500;
		itemSize[] = {5, 4};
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
};
