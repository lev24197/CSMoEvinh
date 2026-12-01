/*
wpn_csnz_specials.cpp - Iconic CSN:Z / CSO Special, Heavy & Epic Weapons
Includes:
- weapon_laserfist      : Infinity Laser Fist (Cyber Gauntlets + RMB Mega Laser Cannon)
- weapon_sgmissile      : Magnum Launcher (Plasma Shotgun + RMB 6 Homing Magnum Missiles)
- weapon_plasmagun      : Plasma Gun (Rapid Electric Plasma Orb Rifle)
- weapon_railcannon     : Rail Cannon (Overcharged Gauss Piercing Shotgun)
- weapon_speargun       : Gae Bolg / Spear Gun (Explosive Harpoon Launcher)
- weapon_guillotine     : Blood Dripper / Guillotine (Piercing Spinning Sawblade)
- weapon_wondercannonex : Frost Lightning Fury (Cryo-Electric Thunder Mine Cannon EX)
- weapon_chainsawex     : Ripper / Photon Chainsaw EX (Continuous Saw + Repulsor Slash)
- weapon_bunkerbuster   : Bunker Buster LTD (Orbital Napalm Airstrike Designator)
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

// ============================================================================
// 1. weapon_laserfist — Infinity Laser Fist (Cyber Gauntlets)
// ============================================================================
class CLaserFist : public LinkWeaponTemplate<CLaserFist,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_P90>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_laserfist";
	static constexpr WeaponIdType WeaponId = WEAPON_LASERFIST;
	static constexpr const char* V_Model = "models/v_p90.mdl";
	static constexpr const char* P_Model = "models/p_p90.mdl";
	static constexpr const char* W_Model = "models/w_p90.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "mp5";
	static constexpr int MaxClip = 100;
	static constexpr const auto& DefaultReloadTime = 1.9s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 256.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "57mm";
		static constexpr int iMaxAmmo1 = 400;
	};

	KnockbackData KnockBack = { 520.0f, 420.0f, 340.0f, 260.0f, 0.35f };

private:
	int m_iLaserCharge = 60;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_laserfist.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_laserfist.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_laserfist.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_laserfist.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_laserfist.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_57mm", 50 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		--m_iClip;
		m_iLaserCharge = std::min(100, m_iLaserCharge + 4);
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2200.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 80, 230, 255 }, 14, 1, 3);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(34.0f, 320.0f, 660.0f), 75.0f, 240.0f, 0.15f, DMG_ENERGYBEAM | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0x50E6FF, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.085s;
	}

	void SecondaryAttack() override
	{
		if (m_iLaserCharge < 30)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iLaserCharge -= 30;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		// Hyper Mega Laser Beam blasting entire corridor!
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2600.0f, 88.0f,
			CSNZ_ScaleDamage(135.0f, 1850.0f, 3800.0f), 700.0f, { 70, 225, 255 }, 42, 0.85f);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 32), 210.0f, { 70, 225, 255 }, 22, 3);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0x46E1FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.1s;
	}
};

// ============================================================================
// 2. weapon_sgmissile — Magnum Launcher (Plasma Shotgun + 6 Homing Missiles)
// ============================================================================
class CSGMissile : public LinkWeaponTemplate<CSGMissile,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_sgmissile";
	static constexpr WeaponIdType WeaponId = WEAPON_SGMISSILE;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 20;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 246.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 100;
	};

	KnockbackData KnockBack = { 560.0f, 450.0f, 380.0f, 300.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_sgmissile.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_sgmissile.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_sgmissile.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_sgmissile.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_sgmissile.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_buckshot", 65 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		--m_iClip;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(64.0f, 620.0f, 1300.0f), 540.0f, 26.0f, 480.0f, 0.3f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, vecSrc + gpGlobals->v_forward * 520.0f, { 95, 195, 255 }, 18, 2, 5);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x5FC3FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.34s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 4)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 4;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;
		// Launch 6 Homing Magnum Missiles!
		for (int i = 0; i < 6; ++i)
		{
			float rx = (i - 2.5f) * 0.09f;
			float ry = ((i & 1) ? 0.06f : -0.04f);
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * rx + gpGlobals->v_up * ry).Normalize();
			CSNZProjectileConfig msl;
			msl.flSpeed = 1480.0f;
			msl.flDirectDamage = CSNZ_ScaleDamage(55.0f, 640.0f, 1320.0f);
			msl.flSplashDamage = CSNZ_ScaleDamage(50.0f, 560.0f, 1150.0f);
			msl.flSplashRadius = 175.0f;
			msl.flKnockback = 420.0f;
			msl.flHomingRadius = 600.0f;
			msl.color = { 80, 180, 255 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, vecDir, msl);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0x50B4FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.8s;
	}
};

// ============================================================================
// 3. weapon_plasmagun — Plasma Gun (Electric Plasma Orb Rifle)
// ============================================================================
class CPlasmaGun : public LinkWeaponTemplate<CPlasmaGun,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M4A1>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_plasmagun";
	static constexpr WeaponIdType WeaponId = WEAPON_PLASMAGUN;
	static constexpr const char* V_Model = "models/v_m4a1.mdl";
	static constexpr const char* P_Model = "models/p_m4a1.mdl";
	static constexpr const char* W_Model = "models/w_m4a1.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 45;
	static constexpr const auto& DefaultReloadTime = 2.1s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 240.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 180;
	};

	KnockbackData KnockBack = { 480.0f, 380.0f, 320.0f, 250.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_plasmagun.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_plasmagun.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_plasmagun.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_plasmagun.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_plasmagun.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556nato", 60 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		--m_iClip;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 22.0f;
		CSNZProjectileConfig plasma;
		plasma.flSpeed = 1650.0f;
		plasma.flDirectDamage = CSNZ_ScaleDamage(42.0f, 390.0f, 800.0f);
		plasma.flSplashDamage = CSNZ_ScaleDamage(34.0f, 310.0f, 640.0f);
		plasma.flSplashRadius = 125.0f;
		plasma.flKnockback = 360.0f;
		plasma.flSlowDuration = 0.25f;
		plasma.color = { 65, 255, 195 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, plasma);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 8, 0x41FFC3, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.16s;
	}
};

// ============================================================================
// 4. weapon_railcannon — Rail Cannon (Overcharged Gauss Shotgun)
// ============================================================================
class CRailCannon : public LinkWeaponTemplate<CRailCannon,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M3>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_railcannon";
	static constexpr WeaponIdType WeaponId = WEAPON_RAILCANNON;
	static constexpr const char* V_Model = "models/v_m3.mdl";
	static constexpr const char* P_Model = "models/p_m3.mdl";
	static constexpr const char* W_Model = "models/w_m3.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 24;
	static constexpr const auto& DefaultReloadTime = 2.2s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 236.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 96;
	};

	KnockbackData KnockBack = { 620.0f, 500.0f, 400.0f, 300.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_railcannon.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_railcannon.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_railcannon.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_railcannon.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_railcannon.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_buckshot", 65 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		--m_iClip;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(62.0f, 580.0f, 1200.0f), 520.0f, 22.0f, 480.0f, 0.2f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, vecSrc + gpGlobals->v_forward * 500.0f, { 255, 195, 45 }, 16, 2, 4);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFFC32D, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.42s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 3)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 3;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		// Overcharged Gauss Rail Beam!
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 3200.0f, 75.0f,
			CSNZ_ScaleDamage(145.0f, 1950.0f, 4000.0f), 720.0f, { 255, 185, 35 }, 36, 0.75f);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFFB923, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.85s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.35s;
	}
};

// ============================================================================
// 5. weapon_speargun — Gae Bolg / Spear Gun (Explosive Harpoon Launcher)
// ============================================================================
class CSpearGun : public LinkWeaponTemplate<CSpearGun,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AWP>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_speargun";
	static constexpr WeaponIdType WeaponId = WEAPON_SPEARGUN;
	static constexpr const char* V_Model = "models/v_awp.mdl";
	static constexpr const char* P_Model = "models/p_awp.mdl";
	static constexpr const char* W_Model = "models/w_awp.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 1;
	static constexpr const auto& DefaultReloadTime = 1.35s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 245.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "338Magnum";
		static constexpr int iMaxAmmo1 = 45;
	};

	KnockbackData KnockBack = { 700.0f, 560.0f, 460.0f, 360.0f, 0.4f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_speargun.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_speargun.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_speargun.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_speargun.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_speargun.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_338magnum", 125 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			Reload();
			return;
		}
		--m_iClip;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;
		CSNZProjectileConfig spear;
		spear.flSpeed = 1950.0f;
		spear.flDirectDamage = CSNZ_ScaleDamage(125.0f, 1550.0f, 3200.0f);
		spear.flSplashDamage = CSNZ_ScaleDamage(100.0f, 1250.0f, 2600.0f);
		spear.flSplashRadius = 250.0f;
		spear.flKnockback = 720.0f;
		spear.flSlowDuration = 0.6f;
		spear.color = { 80, 175, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, spear);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x50AFFF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5s;
	}
};

// ============================================================================
// 6. weapon_guillotine — Blood Dripper / Guillotine (Piercing Sawblade)
// ============================================================================
class CGuillotine : public LinkWeaponTemplate<CGuillotine,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_SCOUT>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_guillotine";
	static constexpr WeaponIdType WeaponId = WEAPON_GUILLOTINE;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 12;
	static constexpr const auto& DefaultReloadTime = 1.8s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 248.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "762Nato";
		static constexpr int iMaxAmmo1 = 60;
	};

	KnockbackData KnockBack = { 540.0f, 440.0f, 360.0f, 280.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_guillotine.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_guillotine.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_guillotine.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_guillotine.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_guillotine.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_762nato", 80 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			Reload();
			return;
		}
		--m_iClip;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;
		CSNZProjectileConfig blade;
		blade.flSpeed = 1400.0f;
		blade.flDirectDamage = CSNZ_ScaleDamage(95.0f, 1180.0f, 2450.0f);
		blade.flSplashDamage = CSNZ_ScaleDamage(70.0f, 820.0f, 1700.0f);
		blade.flSplashRadius = 180.0f;
		blade.flKnockback = 460.0f;
		blade.bPiercing = true;
		blade.bSpawnVortexOnHit = true;
		blade.flVortexRadius = 165.0f;
		blade.flVortexDuration = 1.6f;
		blade.flVortexTickDamage = CSNZ_ScaleDamage(35.0f, 440.0f, 920.0f);
		blade.flVortexPullForce = 200.0f;
		blade.color = { 235, 35, 50 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, blade);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xEB2332, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.72s;
	}
};

// ============================================================================
// 7. weapon_wondercannonex — Frost Lightning Fury (Wonder Cannon EX)
// ============================================================================
class CWonderCannonEX : public LinkWeaponTemplate<CWonderCannonEX,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_wondercannonex";
	static constexpr WeaponIdType WeaponId = WEAPON_WONDERCANNONEX;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 20;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 246.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 100;
	};

	KnockbackData KnockBack = { 580.0f, 460.0f, 380.0f, 300.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_wondercannonex.mdl", V_Model, "models/v_wondercannon.mdl");
		CSNZ_PrecacheModel("models/p_wondercannonex.mdl", P_Model, "models/p_wondercannon.mdl");
		CSNZ_PrecacheModel("models/w_wondercannonex.mdl", W_Model, "models/w_wondercannon.mdl");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_wondercannonex.mdl", V_Model, "models/v_wondercannon.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_wondercannonex.mdl", P_Model, "models/p_wondercannon.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_buckshot", 65 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		--m_iClip;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		// Cryo-Electric cone shockwave freezing zombies!
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(68.0f, 680.0f, 1420.0f), 540.0f, 28.0f, 520.0f, 0.85f, DMG_SHOCK | DMG_FREEZE | DMG_NEVERGIB);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, vecSrc + gpGlobals->v_forward * 520.0f, { 90, 235, 255 }, 20, 2, 12);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x5AEBFF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.36s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 2)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 2;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;
		CSNZProjectileConfig cryoMine;
		cryoMine.flSpeed = 1350.0f;
		cryoMine.flDirectDamage = CSNZ_ScaleDamage(75.0f, 820.0f, 1700.0f);
		cryoMine.flSplashDamage = CSNZ_ScaleDamage(70.0f, 760.0f, 1560.0f);
		cryoMine.flSplashRadius = 220.0f;
		cryoMine.flKnockback = 420.0f;
		cryoMine.flSlowDuration = 1.4f;
		cryoMine.bSpawnVortexOnHit = true;
		cryoMine.flVortexRadius = 230.0f;
		cryoMine.flVortexDuration = 3.5f;
		cryoMine.flVortexTickDamage = CSNZ_ScaleDamage(35.0f, 420.0f, 880.0f);
		cryoMine.flVortexPullForce = 220.0f;
		cryoMine.color = { 80, 225, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cryoMine);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0x50E1FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.2s;
	}
};

// ============================================================================
// 8. weapon_chainsawex — Ripper / Photon Chainsaw EX
// ============================================================================
class CChainsawEX : public LinkWeaponTemplate<CChainsawEX,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M249>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_chainsawex";
	static constexpr WeaponIdType WeaponId = WEAPON_CHAINSAWEX;
	static constexpr const char* V_Model = "models/v_m249.mdl";
	static constexpr const char* P_Model = "models/p_m249.mdl";
	static constexpr const char* W_Model = "models/w_m249.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 200;
	static constexpr const auto& DefaultReloadTime = 2.2s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 248.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 4;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 400;
	};

	KnockbackData KnockBack = { 620.0f, 520.0f, 440.0f, 360.0f, 0.4f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_chainsawex.mdl", V_Model, "models/v_chainsaw.mdl");
		CSNZ_PrecacheModel("models/p_chainsawex.mdl", P_Model, "models/p_chainsaw.mdl");
		CSNZ_PrecacheModel("models/w_chainsawex.mdl", W_Model, "models/w_chainsaw.mdl");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_chainsawex.mdl", V_Model, "models/v_chainsaw.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_chainsawex.mdl", P_Model, "models/p_chainsaw.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556natobox", 100 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		--m_iClip;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		// High-speed continuous photon saw shred!
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(38.0f, 440.0f, 920.0f), 175.0f, 65.0f, 380.0f, 0.3f, DMG_SLASH | DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawDLight(vecSrc + gpGlobals->v_forward * 75.0f, { 255, 85, 40 }, 20, 1);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF5528, 0, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.095s;
	}

	void SecondaryAttack() override
	{
		// Mega Repulsor Slash sending zombies flying back!
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(110.0f, 1380.0f, 2850.0f), 255.0f, 95.0f, 780.0f, 0.8f, DMG_SLASH | DMG_BLAST | DMG_NEVERGIB);
		CSNZ_DrawBurst(vecSrc + gpGlobals->v_forward * 110.0f, { 255, 75, 30 }, 240.0f, true);
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/debris1.wav", VOL_NORM, ATTN_NORM);
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0s;
	}
};

// ============================================================================
// 9. weapon_bunkerbuster — Bunker Buster LTD (Orbital Napalm Airstrike)
// ============================================================================
class CBunkerBuster : public LinkWeaponTemplate<CBunkerBuster,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_HEGRENADE>::template type,
	TPrecacheEvent
>
{
public:
	static constexpr const char* ClassName = "weapon_bunkerbuster";
	static constexpr WeaponIdType WeaponId = WEAPON_BUNKERBUSTER;
	static constexpr const char* V_Model = "models/v_hegrenade.mdl";
	static constexpr const char* P_Model = "models/p_hegrenade.mdl";
	static constexpr const char* W_Model = "models/w_hegrenade.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = GRENADE_SLOT;
	static constexpr const char* AnimExtension = "grenade";
	static constexpr int MaxClip = -1;
	static constexpr float PlayerMaxSpeed = 250.0f;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "HEGrenade";
		static constexpr int iMaxAmmo1 = 3;
	};

	KnockbackData KnockBack = { 450.0f, 350.0f, 300.0f, 200.0f, 0.5f };

private:
	int m_iStrikeCharges = 3;
	time_point_t m_flLastRegen = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_bunkerbuster.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_bunkerbuster.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_bunkerbuster.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_bunkerbuster.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_bunkerbuster.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

	void ItemPostFrame() override
	{
		if (m_flLastRegen == invalid_time_point)
			m_flLastRegen = gpGlobals->time;
		else if (gpGlobals->time >= m_flLastRegen + 15.0s)
		{
			m_flLastRegen = gpGlobals->time;
			if (m_iStrikeCharges < 3)
				++m_iStrikeCharges;
		}
		Base::ItemPostFrame();
	}

	void PrimaryAttack() override
	{
		if (m_iStrikeCharges <= 0)
		{
#ifndef CLIENT_DLL
			ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Bunker Buster LTD] Đang nạp lại tọa độ không kích...");
#endif
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.6s;
			return;
		}
		--m_iStrikeCharges;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2200.0f, ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc, tr.vecEndPos, { 255, 50, 30 }, 10, 4, 0);

		// Orbital Napalm Airstrike Sky Pillars!
		CSNZVortexConfig airstrike;
		airstrike.flRadius = 340.0f;
		airstrike.flDuration = 4.2f;
		airstrike.flTickInterval = 0.45f;
		airstrike.flTickDamage = CSNZ_ScaleDamage(65.0f, 820.0f, 1750.0f);
		airstrike.flFinalDamage = CSNZ_ScaleDamage(165.0f, 2400.0f, 4800.0f);
		airstrike.flPullForce = -480.0f;
		airstrike.flSlowDuration = 1.0f;
		airstrike.bSkyPillars = true;
		airstrike.color = { 255, 75, 20 };
		CCSNZVortexField::Create(m_pPlayer, tr.vecEndPos, airstrike);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Bunker Buster LTD] KHÔNG KÍCH QUỸ ĐẠO ĐANG GIÁNG XUỐNG!");
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF4B14, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 2.5s;
	}

	void SecondaryAttack() override
	{
		PrimaryAttack();
	}
};

LINK_ENTITY_TO_CLASS(weapon_laserfist, CLaserFist)
LINK_ENTITY_TO_CLASS(weapon_sgmissile, CSGMissile)
LINK_ENTITY_TO_CLASS(weapon_plasmagun, CPlasmaGun)
LINK_ENTITY_TO_CLASS(weapon_railcannon, CRailCannon)
LINK_ENTITY_TO_CLASS(weapon_speargun, CSpearGun)
LINK_ENTITY_TO_CLASS(weapon_guillotine, CGuillotine)
LINK_ENTITY_TO_CLASS(weapon_wondercannonex, CWonderCannonEX)
LINK_ENTITY_TO_CLASS(weapon_chainsawex, CChainsawEX)
LINK_ENTITY_TO_CLASS(weapon_bunkerbuster, CBunkerBuster)

} // namespace sv / cl
