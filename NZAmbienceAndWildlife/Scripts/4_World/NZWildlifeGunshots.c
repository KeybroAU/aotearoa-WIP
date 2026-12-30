// Animals that react to gunfire. Each one adds itself on the server when it spawns, so a shot
// only checks these short lists instead of searching the world for every object nearby.
class NZWildlifeGunshots
{
	static const float FLEE_RANGE = 90.0;
	static const float MOA_AGGRO_RANGE = 400.0;

	static ref array<Animal_KakapoDE> s_Kakapos = new array<Animal_KakapoDE>();
	static ref array<Animal_KunekuneDE_Base> s_Kunekunes = new array<Animal_KunekuneDE_Base>();
	static ref array<Animal_MoaDE> s_Moas = new array<Animal_MoaDE>();

	// The loops run backwards so entries for deleted animals can be dropped on the way.
	static void OnShot(Weapon_Base weapon)
	{
		vector shotPos = weapon.GetPosition();
		int i;

		for (i = s_Kakapos.Count() - 1; i >= 0; i--)
		{
			Animal_KakapoDE kakapo = s_Kakapos.Get(i);
			if (!kakapo)
			{
				s_Kakapos.Remove(i);
			}
			else if (kakapo.IsAlive() && vector.Distance(shotPos, kakapo.GetPosition()) <= FLEE_RANGE)
			{
				kakapo.DropStolenItemOnGround(false);
				kakapo.TriggerKakapoFlee(shotPos, 45.0);
			}
		}

		for (i = s_Kunekunes.Count() - 1; i >= 0; i--)
		{
			Animal_KunekuneDE_Base pig = s_Kunekunes.Get(i);
			if (!pig)
			{
				s_Kunekunes.Remove(i);
			}
			else if (pig.IsAlive() && vector.Distance(shotPos, pig.GetPosition()) <= FLEE_RANGE)
			{
				pig.TriggerKunekuneFlee(shotPos, 30.0, true, true);
			}
		}

		if (s_Moas.Count() == 0 || HasSuppressor(weapon))
		{
			return;
		}

		PlayerBase shooter = PlayerBase.Cast(weapon.GetHierarchyRootPlayer());
		if (!shooter || !shooter.IsAlive())
		{
			return;
		}

		for (i = s_Moas.Count() - 1; i >= 0; i--)
		{
			Animal_MoaDE moa = s_Moas.Get(i);
			if (!moa)
			{
				s_Moas.Remove(i);
			}
			else if (moa.IsAlive() && vector.Distance(shotPos, moa.GetPosition()) <= MOA_AGGRO_RANGE)
			{
				moa.TriggerMoaAggro(shooter, true);
			}
		}
	}

	protected static bool HasSuppressor(Weapon_Base weapon)
	{
		if (!weapon.GetInventory())
		{
			return false;
		}

		for (int i = 0; i < weapon.GetInventory().AttachmentCount(); i++)
		{
			EntityAI att = weapon.GetInventory().GetAttachmentFromIndex(i);
			if (att && att.IsInherited(ItemSuppressor))
			{
				return true;
			}
		}
		return false;
	}
}

modded class Weapon_Base
{
	override void EEFired(int muzzleType, int mode, string ammoType)
	{
		super.EEFired(muzzleType, mode, ammoType);

		if (GetGame().IsServer() || !GetGame().IsMultiplayer())
		{
			NZWildlifeGunshots.OnShot(this);
		}
	}
}
