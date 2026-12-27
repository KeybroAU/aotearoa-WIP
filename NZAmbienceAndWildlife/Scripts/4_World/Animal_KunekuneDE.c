class Animal_KunekuneDE_Base extends Animal_SusScrofa
{
	protected ref Timer m_RoamTimer;
	protected ref Timer m_ClientSoundTimer;
	protected EffectSound m_PigSound;
	protected vector m_ThreatOrigin;
	protected float m_TargetHeading;
	protected float m_FleeDistanceGoal;
	protected float m_PlayerCooldown;
	protected float m_WanderTimer;
	protected float m_EatAnimTimer;
	protected float m_PetHappyTimer;
	protected float m_FeedCooldown;
	protected float m_ClientFrightCooldown;
	protected float m_ClientGruntCooldown;
	protected bool m_IsFleeing;
	protected bool m_IsApproaching;
	protected bool m_IsWandering;
	protected bool m_IsGrazing;
	protected bool m_IsEatingDroppedFood;
	protected int m_FedCount;
	protected ref array<float> m_DigestTimers;
	protected ItemBase m_DroppedFoodItem;

	void Animal_KunekuneDE_Base()
	{
		RegisterNetSyncVariableBool("m_IsFleeing");
		RegisterNetSyncVariableBool("m_IsEatingDroppedFood");
		RegisterNetSyncVariableInt("m_FedCount", 0, 5);
	}

	override void EEInit()
	{
		super.EEInit();

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			m_TargetHeading = Math.RandomFloat(-180.0, 180.0);
			m_IsFleeing = false;
			m_IsApproaching = false;
			m_IsWandering = false;
			m_IsGrazing = false;
			m_IsEatingDroppedFood = false;
			m_FleeDistanceGoal = 30.0;
			m_PlayerCooldown = 0.0;
			m_WanderTimer = Math.RandomFloat(2.0, 6.0);
			m_EatAnimTimer = 0.0;
			m_PetHappyTimer = 0.0;
			m_FedCount = 0;
			m_DigestTimers = new array<float>();

			m_RoamTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_RoamTimer.Run(0.25, this, "UpdateServerMovement", NULL, true);
		}

		if (!GetGame().IsDedicatedServer())
		{
			m_ClientFrightCooldown = 0.0;
			m_ClientGruntCooldown = Math.RandomFloat(5.0, 12.0);

			m_ClientSoundTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
			m_ClientSoundTimer.Run(0.5, this, "UpdateClientSounds", NULL, true);
		}
	}
	void ~Animal_KunekuneDE_Base()
	{
		if (m_RoamTimer)
		{
			m_RoamTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
		}
		if (m_PigSound)
		{
			m_PigSound.SoundStop();
		}
	}
	bool CanInteractWithPlayer()
	{
		return (IsAlive() && !m_IsFleeing && m_PlayerCooldown <= 0.0);
	}
	static bool IsKunekuneFood(ItemBase item)
	{
		if (!item || item.IsRuined())
		{
			return false;
		}
		if (item.IsKindOf("Fruit_Base") || item.IsKindOf("Vegetable_Base"))
		{
			return true;
		}
		if (item.IsKindOf("Apple") || item.IsKindOf("Pear") || item.IsKindOf("Plum") || item.IsKindOf("Tomato") || item.IsKindOf("GreenBellPepper") || item.IsKindOf("Zucchini") || item.IsKindOf("Potato") || item.IsKindOf("Pumpkin") || item.IsKindOf("SlicedPumpkin"))
		{
			return true;
		}
		return false;
	}
		bool CanBeFed()
	{
		if (!CanInteractWithPlayer())
		{
			return false;
		}
		if (m_IsEatingDroppedFood || m_FeedCooldown > 0.0)
		{
			return false;
		}

		int pending = 0;
		if (m_DigestTimers)
		{
			pending = m_DigestTimers.Count();
		}

		return ((m_FedCount + pending) < 5);
	}
	void FeedKunekune(PlayerBase player, ItemBase foodItem)
	{
		if (!CanBeFed() || !player || !foodItem)
		{
			return;
		}

		vector snoutPos = GetPosition() + (GetDirection() * 0.65);
		snoutPos[1] = GetGame().SurfaceY(snoutPos[0], snoutPos[2]);

		if (foodItem.HasQuantity() && foodItem.GetQuantityMax() <= 10 && foodItem.GetQuantity() > 1)
		{
			ItemBase singlePiece = ItemBase.Cast(GetGame().CreateObjectEx(foodItem.GetType(), snoutPos, ECE_PLACE_ON_SURFACE));
			if (singlePiece)
			{
				singlePiece.SetQuantity(1);
				singlePiece.SetHealth("", "", foodItem.GetHealth("", ""));
				m_DroppedFoodItem = singlePiece;
			}
			foodItem.AddQuantity(-1);
		}
		else
		{
			player.ServerDropEntity(foodItem);
			foodItem.SetPosition(snoutPos);
			foodItem.PlaceOnSurface();
			m_DroppedFoodItem = foodItem;
		}

		m_IsEatingDroppedFood = true;
		m_IsApproaching = false;
		m_EatAnimTimer = 3.0;
		m_FeedCooldown = 60.0; // 1-minute digestion & post-feed cooldown

		if (m_DigestTimers)
		{
			m_DigestTimers.Insert(60.0); // Finishes digesting in 1 minute (+2 bonus steaks)
		}

		SetSynchDirty();
	}

	void PetKunekune(PlayerBase player)
	{
		if (!IsAlive() || !player || !CanInteractWithPlayer())
		{
			return;
		}

		vector toward = player.GetPosition() - GetPosition();
		toward[1] = 0;
		if (toward.Length() > 0.01)
		{
			toward.Normalize();
			m_TargetHeading = toward.VectorToAngles()[0];
		}

		m_PetHappyTimer = 45.0;
		m_IsWandering = false;
	}

	void TriggerKunekuneFlee(vector threatPos, float fleeDistance, bool fromPlayer, bool alertPack = true)
	{
		if (!IsAlive())
		{
			return;
		}

		m_ThreatOrigin = threatPos;
		m_FleeDistanceGoal = fleeDistance;
		m_IsFleeing = true;
		m_IsApproaching = false;
		m_IsEatingDroppedFood = false;

		if (m_DroppedFoodItem)
		{
			m_DroppedFoodItem.SetTakeable(true);
			m_DroppedFoodItem = null;
		}

		if (fromPlayer)
		{
			// 10-minute (600s) cooldown before becoming friendly/feedable again
			m_PlayerCooldown = 600.0;
		}

		SetSynchDirty();

		vector awayDir = GetPosition() - threatPos;
		awayDir[1] = 0;
		if (awayDir.Length() < 0.01)
		{
			awayDir = Vector(Math.RandomFloat(-1.0, 1.0), 0, Math.RandomFloat(-1.0, 1.0));
		}
		awayDir.Normalize();
		m_TargetHeading = awayDir.VectorToAngles()[0];

		if (alertPack)
		{
			array<Object> nearby = new array<Object>();
			GetGame().GetObjectsAtPosition3D(GetPosition(), 35.0, nearby, NULL);
			for (int i = 0; i < nearby.Count(); i++)
			{
				Animal_KunekuneDE_Base buddy = Animal_KunekuneDE_Base.Cast(nearby.Get(i));
				if (buddy && buddy != this && buddy.IsAlive())
				{
					buddy.TriggerKunekuneFlee(threatPos, fleeDistance, fromPlayer, false);
				}
			}
		}
	}
	void UpdateServerMovement()
	{
		if (!IsAlive())
		{
			return;
		}

		DayZAnimalInputController input = GetInputController();
		if (!input)
		{
			return;
		}

		if (m_PlayerCooldown > 0.0)
		{
			m_PlayerCooldown -= 0.25;
		}

		if (m_PetHappyTimer > 0.0)
		{
			m_PetHappyTimer -= 0.25;
		}
		if (m_FeedCooldown > 0.0)
		{
			m_FeedCooldown -= 0.25;
		}


		// Update 1-minute digestion timers
		if (m_DigestTimers && m_DigestTimers.Count() > 0)
		{
			for (int d = m_DigestTimers.Count() - 1; d >= 0; d--)
			{
				float rem = m_DigestTimers.Get(d) - 0.25;
				if (rem <= 0.0)
				{
					m_DigestTimers.Remove(d);
					if (m_FedCount < 5)
					{
						m_FedCount++;
						SetSynchDirty();
					}
				}
				else
				{
					m_DigestTimers.Set(d, rem);
				}
			}
		}

		// Handle eating dropped food on ground in front of snout
		if (m_IsEatingDroppedFood)
		{
			m_EatAnimTimer -= 0.25;
			input.OverrideAlertLevel(true, false, 0, 0.0);
			input.OverrideTurnSpeed(true, 180.0);
			input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 0.11); // Head-down grazing/eating animation

			if (m_EatAnimTimer <= 0.0)
			{
				if (m_DroppedFoodItem)
				{
					GetGame().ObjectDelete(m_DroppedFoodItem);
					m_DroppedFoodItem = null;
				}
				m_IsEatingDroppedFood = false;
				m_PetHappyTimer = 2.0;
				SetSynchDirty();
				ReleaseKunekuneOverrides();
			}
			return;
		}

		vector myPos = GetPosition();

		// Check nearby predators / zombies (within 12m)
		if (!m_IsFleeing)
		{
			array<Object> nearbyThreats = new array<Object>();
			GetGame().GetObjectsAtPosition3D(myPos, 12.0, nearbyThreats, NULL);
			for (int t = 0; t < nearbyThreats.Count(); t++)
			{
				EntityAI threat = EntityAI.Cast(nearbyThreats.Get(t));
				if (threat && threat.IsAlive() && (threat.IsInherited(ZombieBase) || threat.IsKindOf("Animal_CanisLupus") || threat.IsKindOf("Animal_UrsusArctos")))
				{
					TriggerKunekuneFlee(threat.GetPosition(), 30.0, false, true);
					break;
				}
			}
		}

		// Handle fleeing (30m from threat)
		if (m_IsFleeing)
		{
			float distFromThreat = vector.Distance(myPos, m_ThreatOrigin);
			if (distFromThreat >= m_FleeDistanceGoal)
			{
				m_IsFleeing = false;
				SetSynchDirty();
				ReleaseKunekuneOverrides();
				return;
			}

			vector awayDir = myPos - m_ThreatOrigin;
			awayDir[1] = 0;
			if (awayDir.Length() > 0.01)
			{
				awayDir.Normalize();
				m_TargetHeading = awayDir.VectorToAngles()[0];
			}

			input.OverrideAlertLevel(true, true, 3, 1.0);
			input.OverrideTurnSpeed(true, 180.0);
			input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
			input.OverrideMovementSpeed(true, 3.0);
			return;
		}

		// Find closest alive player
		float closestDist = 9999.0;
		PlayerBase closestPlayer = null;
		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);

		for (int i = 0; i < players.Count(); i++)
		{
			PlayerBase player = PlayerBase.Cast(players.Get(i));
			if (player && player.IsAlive())
			{
				float dist = vector.Distance(myPos, player.GetPosition());
				if (dist < closestDist)
				{
					closestDist = dist;
					closestPlayer = player;
				}
			}
		}

		// Friendly approach from 15m (or follow up to 25m after petting)
		float followLimit = 15.0;
		if (m_PetHappyTimer > 0.0)
		{
			followLimit = 25.0;
		}

		if (closestPlayer && m_PlayerCooldown <= 0.0 && m_FeedCooldown <= 0.0 && closestDist <= followLimit)

		{
			m_IsApproaching = true;
			vector pPos = closestPlayer.GetPosition();
			vector towardDir = pPos - myPos;
			towardDir[1] = 0;
			if (towardDir.Length() > 0.01)
			{
				towardDir.Normalize();
				m_TargetHeading = towardDir.VectorToAngles()[0];
			}

			if (closestDist > 2.8)
			{
				input.OverrideAlertLevel(true, true, 2, 0.5);
				input.OverrideTurnSpeed(true, 220.0);
				input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
				input.OverrideMovementSpeed(true, 2.6);
			}
			else
			{
				input.OverrideAlertLevel(true, true, 0, 0.0);
				input.OverrideTurnSpeed(true, 180.0);
				input.OverrideHeading(true, m_TargetHeading * Math.DEG2RAD);
				input.OverrideMovementSpeed(true, 0.0);
			}

			return;
		}

		// Let native Herbivores_KunekuneDE AI handle smooth wandering, grazing, and resting
		if (m_IsApproaching)
		{
			m_IsApproaching = false;
			ReleaseKunekuneOverrides();
		}
	}

	void ReleaseKunekuneOverrides()
	{
		if (!IsAlive())
		{
			return;
		}

		DayZAnimalInputController input = GetInputController();
		if (input)
		{
			input.OverrideAlertLevel(false, false, 0, 0.0);
			input.OverrideTurnSpeed(false, 0.0);
			input.OverrideHeading(false, 0.0);
			input.OverrideMovementSpeed(false, 0.0);
		}
	}

	void PlayClientPigSound(string soundSet)
	{
		if (GetGame().IsDedicatedServer())
		{
			return;
		}
		if (m_PigSound && m_PigSound.IsSoundPlaying())
		{
			m_PigSound.SoundStop();
		}
		m_PigSound = SEffectManager.PlaySound(soundSet, GetPosition());
		if (m_PigSound)
		{
			m_PigSound.SetSoundAutodestroy(true);
		}
	}

	void UpdateClientSounds()
	{
		if (!IsAlive())
		{
			return;
		}

		if (m_ClientFrightCooldown > 0.0)
		{
			m_ClientFrightCooldown -= 0.5;
		}
		if (m_ClientGruntCooldown > 0.0)
		{
			m_ClientGruntCooldown -= 0.5;
		}

		PlayerBase localPlayer = PlayerBase.Cast(GetGame().GetPlayer());
		if (!localPlayer)
		{
			return;
		}

		float dist = vector.Distance(GetPosition(), localPlayer.GetPosition());
		if (dist > 120.0)
		{
			return;
		}

		if (m_IsFleeing && m_ClientFrightCooldown <= 0.0)
		{
			m_ClientFrightCooldown = 6.0;
			m_ClientGruntCooldown = 10.0;
			PlayClientPigSound("HogSqueal_SoundSet");
			return;
		}

		if (m_IsEatingDroppedFood && m_ClientGruntCooldown <= 0.0)
		{
			m_ClientGruntCooldown = 2.2;
			if (Math.RandomInt(0, 2) == 0)
			{
				PlayClientPigSound("HogSniff_SoundSet");
			}
			else
			{
				PlayClientPigSound("HogGrunt_C_SoundSet");
			}
			return;
		}

		if (m_ClientGruntCooldown <= 0.0 && m_ClientFrightCooldown <= 0.0)
		{
			m_ClientGruntCooldown = Math.RandomFloat(8.0, 18.0);
			int pick = Math.RandomInt(0, 5);
			if (pick == 0)
			{
				PlayClientPigSound("HogGrunt_A_SoundSet");
			}
			else if (pick == 1)
			{
				PlayClientPigSound("HogGrunt_B_SoundSet");
			}
			else if (pick == 2)
			{
				PlayClientPigSound("HogGrunt_D_SoundSet");
			}
			else if (pick == 3)
			{
				PlayClientPigSound("HogGrunt_F_SoundSet");
			}
			else
			{
				PlayClientPigSound("HogSniff_SoundSet");
			}
		}
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			if (source)
			{
				bool isPlayerSource = (source.IsInherited(PlayerBase) || (source.GetHierarchyRootPlayer() != null));
				TriggerKunekuneFlee(source.GetPosition(), 30.0, isPlayerSource, true);
			}
		}

		if (!GetGame().IsDedicatedServer() && m_ClientFrightCooldown <= 0.0)
		{
			m_ClientFrightCooldown = 6.0;
			PlayClientPigSound("HogSqueal_SoundSet");
		}
	}

	override void EEKilled(Object killer)
	{
		if (m_PigSound)
		{
			m_PigSound.SoundStop();
		}
		if (m_RoamTimer)
		{
			m_RoamTimer.Stop();
		}
		if (m_ClientSoundTimer)
		{
			m_ClientSoundTimer.Stop();
		}
		if (m_DroppedFoodItem)
		{
			m_DroppedFoodItem.SetTakeable(true);
			m_DroppedFoodItem = null;
		}

		super.EEKilled(killer);
	}

	// Bonus steaks (+2 per completed 2-min feeding, up to +10) when skinned
	override void EEDelete(EntityAI parent)
	{
		if ((GetGame().IsServer() || !GetGame().IsMultiplayer()) && !IsAlive() && m_FedCount > 0)
		{
			vector dropPos = GetPosition();
			int bonusSteaks = m_FedCount * 2;
			GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(SpawnBonusKunekuneMeat, 60, false, dropPos, bonusSteaks);
		}
		super.EEDelete(parent);
	}

	static void SpawnBonusKunekuneMeat(vector dropPos, int bonusSteaks)
	{
		for (int i = 0; i < bonusSteaks; i++)
		{
			vector offset = Vector(Math.RandomFloat(-0.35, 0.35), 0.05, Math.RandomFloat(-0.35, 0.35));
			ItemBase steak = ItemBase.Cast(GetGame().CreateObjectEx("PigSteakMeat", dropPos + offset, ECE_PLACE_ON_SURFACE));
			if (steak)
			{
				steak.SetQuantityNormalized(Math.RandomFloat(0.75, 1.0));
			}
		}
	}
  }

class Animal_KunekuneDE_Spotted extends Animal_KunekuneDE_Base {};
class Animal_KunekuneDE_BlackTan extends Animal_KunekuneDE_Base {};
class Animal_KunekuneDE_Brown extends Animal_KunekuneDE_Base {};

// Action: Feed Kunekune (only appears when holding fresh or rotten fruit/vegetables)
class ActionFeedKunekuneDE: ActionSingleUseBase
{
	void ActionFeedKunekuneDE()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_DROPITEM_HANDS;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Feed Kunekune";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTNonRuined(UAMaxDistances.DEFAULT);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target || !item)
		{
			return false;
		}
		if (!Animal_KunekuneDE_Base.IsKunekuneFood(item))
		{
			return false;
		}

		Animal_KunekuneDE_Base pig = Animal_KunekuneDE_Base.Cast(target.GetObject());
		return (pig && pig.CanBeFed());
	}

	override void OnExecuteServer(ActionData action_data)
	{
		Animal_KunekuneDE_Base pig = Animal_KunekuneDE_Base.Cast(action_data.m_Target.GetObject());
		if (pig && action_data.m_Player && action_data.m_MainItem)
		{
			pig.FeedKunekune(action_data.m_Player, action_data.m_MainItem);
		}
	}

	override void OnExecuteClient(ActionData action_data)
	{
		Animal_KunekuneDE_Base pig = Animal_KunekuneDE_Base.Cast(action_data.m_Target.GetObject());
		if (pig)
		{
			pig.PlayClientPigSound("HogGrunt_A_SoundSet");
		}
	}
}

class ActionPetKunekuneDE: ActionInteractBase
{
	void ActionPetKunekuneDE()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "Pet Kunekune";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target)
		{
			return false;
		}
		if (player.GetItemInHands() != null)
		{
			return false;
		}

		Animal_KunekuneDE_Base pig = Animal_KunekuneDE_Base.Cast(target.GetObject());
		return (pig && pig.CanInteractWithPlayer());
	}

	override void OnExecuteServer(ActionData action_data)
	{
		Animal_KunekuneDE_Base pig = Animal_KunekuneDE_Base.Cast(action_data.m_Target.GetObject());
		if (pig && action_data.m_Player)
		{
			pig.PetKunekune(action_data.m_Player);
		}
	}

	override void OnExecuteClient(ActionData action_data)
	{
		Animal_KunekuneDE_Base pig = Animal_KunekuneDE_Base.Cast(action_data.m_Target.GetObject());
		if (pig)
		{
			if (Math.RandomInt(0, 2) == 0)
			{
				pig.PlayClientPigSound("HogGrunt_B_Long_SoundSet");
			}
			else
			{
				pig.PlayClientPigSound("HogGrunt_E_SoundSet");
			}
		}
	}
}

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(ActionFeedKunekuneDE);
		actions.Insert(ActionPetKunekuneDE);
	}
}

modded class Edible_Base
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionFeedKunekuneDE);
	}
}

modded class PlayerBase
{
	override void SetActions(out TInputActionMap InputActionMap)
	{
		super.SetActions(InputActionMap);
		AddAction(ActionPetKunekuneDE, InputActionMap);
	}
}

modded class Weapon_Base
{
	override void EEFired(int muzzleType, int mode, string ammoType)
	{
		super.EEFired(muzzleType, mode, ammoType);

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			vector shotPos = GetPosition();
			array<Object> nearbyObjs = new array<Object>();
			GetGame().GetObjectsAtPosition3D(shotPos, 90.0, nearbyObjs, NULL);

			for (int i = 0; i < nearbyObjs.Count(); i++)
			{
				Animal_KunekuneDE_Base pig = Animal_KunekuneDE_Base.Cast(nearbyObjs.Get(i));
				if (pig && pig.IsAlive())
				{
					pig.TriggerKunekuneFlee(shotPos, 30.0, true, true);
				}
			}
		}
	}
}

