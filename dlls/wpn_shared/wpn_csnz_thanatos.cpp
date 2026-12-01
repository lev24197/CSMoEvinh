/*
wpn_csnz_thanatos.cpp - CSN:Z Thanatos (Death Scythe System) Weapon Series
Includes:
- weapon_thanatos1  : Thanatos-1 (Revolver + RMB Piercing Spinning Scythe Blade)
- weapon_thanatos3  : Thanatos-3 (Rapid SMG spawning orbiting Mini Scythes -> RMB Fan Barrage)
- weapon_thanatos5  : Thanatos-5 (Assault Rifle + RMB Splitting Cluster Thanatos Grenade)
- weapon_thanatos7  : Thanatos-7 (120-round MG + RMB Piercing Scythe Death Vortex)
- weapon_thanatos11 : Thanatos-11 (Shotgun + RMB Shredding Energy Scythe Wave)
- knife_thanatos9   : Thanatos-9 (Death Scythe + RMB 360-degree Whirlwind Spin)
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

// ============================================================================
// 1. weapon_thanatos1 — Thanatos-1 (Revolver + Spinning Scythe Blade)
// ============================================================================
class CThanatos1 : public LinkWeaponTemplate<CThanatos1,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_DEAGLE>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_thanatos1";
	static constexpr WeaponIdType WeaponId = WEAPON_THANATOS1;
	static constexpr const char* V_Model = "models/v_deagle.mdl";
	static constexpr const char* P_Model = "models/p_deagle.mdl";
	static constexpr const char* W_Model = "models/w_deagle.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "onehanded";
	static constexpr int MaxClip = 7;
	static constexpr const auto& DefaultReloadTime = 1.9s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "50AE";
		static constexpr int iMaxAmmo1 = 63;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 280.0f, 220.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_thanatos1.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_thanatos1.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_thanatos1.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_thanatos1.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_thanatos1.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_50ae", 40 }; }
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
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2400.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 165, 95, 255 }, 11, 2, 3);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(54.0f, 410.0f, 840.0f), 55.0f, 260.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xA55FFF, 1, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.28s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 22.0f;
		CSNZProjectileConfig scythe;
		scythe.flSpeed = 1350.0f;
		scythe.flDirectDamage = CSNZ_ScaleDamage(85.0f, 920.0f, 1900.0f);
		scythe.flSplashDamage = CSNZ_ScaleDamage(70.0f, 750.0f, 1550.0f);
		scythe.flSplashRadius = 185.0f;
		scythe.flKnockback = 420.0f;
		scythe.bPiercing = true;
		scythe.color = { 170, 75, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, scythe);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xAA4BFF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.8s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.6s;
	}
};

// ============================================================================
// 2. weapon_thanatos3 — Thanatos-3 (SMG + Orbiting Scythe Shards)
// ============================================================================
class CThanatos3 : public LinkWeaponTemplate<CThanatos3,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_MP5N>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_thanatos3";
	static constexpr WeaponIdType WeaponId = WEAPON_THANATOS3;
	static constexpr const char* V_Model = "models/v_mp5.mdl";
	static constexpr const char* P_Model = "models/p_mp5.mdl";
	static constexpr const char* W_Model = "models/w_mp5.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "mp5";
	static constexpr int MaxClip = 60;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 248.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "9mm";
		static constexpr int iMaxAmmo1 = 240;
	};

	KnockbackData KnockBack = { 360.0f, 280.0f, 230.0f, 180.0f, 0.35f };

private:
	int m_iHitAccum = 0;
	int m_iScytheShards = 3;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_thanatos3.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_thanatos3.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_thanatos3.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_thanatos3.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_thanatos3.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_9mm", 20 }; }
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
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2200.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 160, 100, 255 }, 9, 1, 2);
		int hits = CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(27.0f, 230.0f, 480.0f), 50.0f, 175.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
		if (hits > 0)
		{
			m_iHitAccum += hits;
			if (m_iHitAccum >= 6)
			{
				m_iHitAccum = 0;
				m_iScytheShards = std::min(6, m_iScytheShards + 1);
			}
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xA064FF, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.088s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.4s;
	}

	void SecondaryAttack() override
	{
		if (m_iScytheShards <= 0)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		const int count = m_iScytheShards;
		m_iScytheShards = 0;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 22.0f;
		for (int i = 0; i < count; ++i)
		{
			float spread = (i - (count - 1) * 0.5f) * 0.08f;
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * spread).Normalize();
			CSNZProjectileConfig shard;
			shard.flSpeed = 1450.0f;
			shard.flDirectDamage = CSNZ_ScaleDamage(45.0f, 440.0f, 920.0f);
			shard.flSplashDamage = CSNZ_ScaleDamage(35.0f, 360.0f, 750.0f);
			shard.flSplashRadius = 135.0f;
			shard.flKnockback = 280.0f;
			shard.flHomingRadius = 320.0f;
			shard.color = { 175, 85, 255 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, vecDir, shard);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xAF55FF, 1, 0);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
	}
};

// ============================================================================
// 3. weapon_thanatos5 — Thanatos-5 (Assault Rifle + Cluster Split Grenade)
// ============================================================================
class CThanatos5 : public LinkWeaponTemplate<CThanatos5,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AK47>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_thanatos5";
	static constexpr WeaponIdType WeaponId = WEAPON_THANATOS5;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 30;
	static constexpr const auto& DefaultReloadTime = 2.1s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 236.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 150;
	};

	KnockbackData KnockBack = { 440.0f, 350.0f, 280.0f, 220.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_thanatos5.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_thanatos5.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_thanatos5.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_thanatos5.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_thanatos5.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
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
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2700.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 150, 90, 255 }, 10, 1, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(37.0f, 320.0f, 660.0f), 55.0f, 220.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0x965AFF, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.105s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;
		CSNZProjectileConfig cluster;
		cluster.flSpeed = 1200.0f;
		cluster.flDirectDamage = CSNZ_ScaleDamage(80.0f, 880.0f, 1800.0f);
		cluster.flSplashDamage = CSNZ_ScaleDamage(75.0f, 820.0f, 1680.0f);
		cluster.flSplashRadius = 210.0f;
		cluster.flKnockback = 480.0f;
		cluster.iSplitCount = 3;
		cluster.flSplitDamage = CSNZ_ScaleDamage(50.0f, 540.0f, 1100.0f);
		cluster.color = { 165, 70, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cluster);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0xA546FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 3.2s;
	}
};

// ============================================================================
// 4. weapon_thanatos7 — Thanatos-7 (120-round MG + Death Vortex Scythe)
// ============================================================================
class CThanatos7 : public LinkWeaponTemplate<CThanatos7,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M249>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_thanatos7";
	static constexpr WeaponIdType WeaponId = WEAPON_THANATOS7;
	static constexpr const char* V_Model = "models/v_m249.mdl";
	static constexpr const char* P_Model = "models/p_m249.mdl";
	static constexpr const char* W_Model = "models/w_m249.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 120;
	static constexpr const auto& DefaultReloadTime = 3.1s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 228.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 4;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 360;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 300.0f, 240.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_thanatos7.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_thanatos7.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_thanatos7.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_thanatos7.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_thanatos7.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.75s;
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
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2600.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 155, 85, 255 }, 10, 1, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(34.0f, 290.0f, 590.0f), 55.0f, 210.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x9B55FF, 0, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.095s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 26.0f;
		CSNZProjectileConfig bigScythe;
		bigScythe.flSpeed = 1250.0f;
		bigScythe.flDirectDamage = CSNZ_ScaleDamage(90.0f, 960.0f, 1980.0f);
		bigScythe.flSplashDamage = CSNZ_ScaleDamage(70.0f, 760.0f, 1550.0f);
		bigScythe.flSplashRadius = 210.0f;
		bigScythe.flKnockback = 420.0f;
		bigScythe.bSpawnVortexOnHit = true;
		bigScythe.flVortexRadius = 220.0f;
		bigScythe.flVortexDuration = 3.2f;
		bigScythe.flVortexTickDamage = CSNZ_ScaleDamage(32.0f, 360.0f, 760.0f);
		bigScythe.flVortexPullForce = 240.0f;
		bigScythe.color = { 160, 60, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, bigScythe);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xA03CFF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.8s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 4.0s;
	}
};

// ============================================================================
// 5. weapon_thanatos11 — Thanatos-11 (Shotgun + Energy Scythe Wave)
// ============================================================================
class CThanatos11 : public LinkWeaponTemplate<CThanatos11,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_thanatos11";
	static constexpr WeaponIdType WeaponId = WEAPON_THANATOS11;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 15;
	static constexpr const auto& DefaultReloadTime = 2.2s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 236.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 75;
	};

	KnockbackData KnockBack = { 540.0f, 430.0f, 360.0f, 280.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_thanatos11.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_thanatos11.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_thanatos11.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_thanatos11.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_thanatos11.mdl", P_Model);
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
			CSNZ_ScaleDamage(56.0f, 490.0f, 1020.0f), 460.0f, 22.0f, 420.0f, 0.2f, DMG_BULLET | DMG_NEVERGIB);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, vecSrc + gpGlobals->v_forward * 440.0f, { 160, 80, 255 }, 14, 2, 5);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xA050FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.42s;
	}

	void SecondaryAttack() override
	{
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;
		for (int i = -1; i <= 1; ++i)
		{
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * (0.11f * i)).Normalize();
			CSNZProjectileConfig wave;
			wave.flSpeed = 1380.0f;
			wave.flDirectDamage = CSNZ_ScaleDamage(75.0f, 820.0f, 1680.0f);
			wave.flSplashDamage = CSNZ_ScaleDamage(60.0f, 680.0f, 1400.0f);
			wave.flSplashRadius = 175.0f;
			wave.flKnockback = 460.0f;
			wave.bPiercing = true;
			wave.color = { 175, 65, 255 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, vecDir, wave);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xAF41FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 2.5s;
	}
};

// ============================================================================
// 6. knife_thanatos9 — Thanatos-9 (Death Scythe Melee)
// ============================================================================
class CKnifeThanatos9 : public LinkWeaponTemplate<CKnifeThanatos9,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_KNIFE>::template type
>
{
public:
	static constexpr const char* ClassName = "knife_thanatos9";
	static constexpr const char* V_Model = "models/v_knife.mdl";
	static constexpr const char* P_Model = "models/p_knife.mdl";
	static constexpr const char* W_Model = "models/w_knife.mdl";
	static constexpr int MaxClip = -1;
	static constexpr InventorySlotType ItemSlot = KNIFE_SLOT;
	static constexpr const char* AnimExtension = "knife";
	static constexpr float PlayerMaxSpeed = 258.0f;

	KnockbackData KnockBack = { 540.0f, 440.0f, 380.0f, 300.0f, 0.5f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_thanatos9.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_thanatos9.mdl", P_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_thanatos9.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_thanatos9.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

	void PrimaryAttack() override
	{
		SendWeaponAnim(6, UseDecrement() != FALSE);
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		int hits = CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(74.0f, 640.0f, 1320.0f), 145.0f, 95.0f, 400.0f, 0.25f, DMG_SLASH | DMG_NEVERGIB);
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, hits > 0 ? "weapons/knife_hit1.wav" : "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM);
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
	}

	void SecondaryAttack() override
	{
		SendWeaponAnim(4, UseDecrement() != FALSE);
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		// 360-degree Whirlwind Scythe Vortex following player for 2.2s!
		CSNZVortexConfig spin;
		spin.flRadius = 195.0f;
		spin.flDuration = 2.2f;
		spin.flTickInterval = 0.25f;
		spin.flTickDamage = CSNZ_ScaleDamage(35.0f, 420.0f, 880.0f);
		spin.flFinalDamage = CSNZ_ScaleDamage(85.0f, 950.0f, 1950.0f);
		spin.flPullForce = -420.0f;
		spin.flSlowDuration = 0.45f;
		spin.bFollowOwner = true;
		spin.color = { 170, 65, 255 };
		CCSNZVortexField::Create(m_pPlayer, m_pPlayer->pev->origin, spin);
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM);
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1.0s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 2.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_thanatos1, CThanatos1)
LINK_ENTITY_TO_CLASS(weapon_thanatos3, CThanatos3)
LINK_ENTITY_TO_CLASS(weapon_thanatos5, CThanatos5)
LINK_ENTITY_TO_CLASS(weapon_thanatos7, CThanatos7)
LINK_ENTITY_TO_CLASS(weapon_thanatos11, CThanatos11)
LINK_ENTITY_TO_CLASS(knife_thanatos9, CKnifeThanatos9)

} // namespace sv / cl
