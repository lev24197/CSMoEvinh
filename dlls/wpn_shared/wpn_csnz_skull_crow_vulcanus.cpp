/*
wpn_csnz_skull_crow_vulcanus.cpp - CSN:Z Skull, Crow & Vulcanus Weapon Series
Includes:
- weapon_skull1     : Skull-1 (Anti-Zombie .50 Deagle, RMB rapid-fire mode)
- weapon_skull4     : Skull-4 (Dual Anti-Zombie Assault Rifles)
- weapon_skull5     : Skull-5 (Semi-Auto Anti-Zombie Sniper Rifle)
- weapon_skull11    : Skull-11 (Auto Anti-Zombie Shotgun, RMB Armor-Piercing Slug mode)
- weapon_crow5      : Crow-5 (Tactical Rifle + RMB Crow Instant Reload Burst)
- weapon_crow7      : Crow-7 (100-round High-Mobility MG + Crow Instant Reload)
- weapon_vulcanus5  : Vulcanus-5 (Smart Lock-On Rifle + RMB Auto-Aim Burst)
- weapon_vulcanus7  : Vulcanus-7 (Heavy MG + Twin Homing Vulcanus Missiles)
- weapon_vulcanus11 : Vulcanus-11 (Tactical Shotgun + RMB Homing Plasma Buckshot)
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

// ============================================================================
// 1. weapon_skull1 — Skull-1 (Anti-Zombie .50 Deagle)
// ============================================================================
class CSkull1 : public LinkWeaponTemplate<CSkull1,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_DEAGLE>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_skull1";
	static constexpr WeaponIdType WeaponId = WEAPON_SKULL1;
	static constexpr const char* V_Model = "models/v_deagle.mdl";
	static constexpr const char* P_Model = "models/p_deagle.mdl";
	static constexpr const char* W_Model = "models/w_deagle.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "onehanded";
	static constexpr int MaxClip = 7;
	static constexpr const auto& DefaultReloadTime = 1.8s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "50AE";
		static constexpr int iMaxAmmo1 = 70;
	};

	KnockbackData KnockBack = { 480.0f, 380.0f, 300.0f, 240.0f, 0.35f };

private:
	bool m_bRapidMode = false;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_skull1.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_skull1.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_skull1.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_skull1.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_skull1.mdl", P_Model);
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
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2500.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 255, 220, 75 }, 11, 2, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(56.0f, 490.0f, 980.0f), 58.0f, 300.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFFDC4B, 1, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (m_bRapidMode ? 0.14s : 0.26s);
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		m_bRapidMode = !m_bRapidMode;
#ifndef CLIENT_DLL
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER,
			m_bRapidMode ? "[Skull-1] Chế độ bắn liên thanh!" : "[Skull-1] Chế độ bắn chuẩn xác");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
	}
};

// ============================================================================
// 2. weapon_skull4 — Skull-4 (Dual Anti-Zombie Assault Rifles)
// ============================================================================
class CSkull4 : public LinkWeaponTemplate<CSkull4,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M4A1>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_skull4";
	static constexpr WeaponIdType WeaponId = WEAPON_SKULL4;
	static constexpr const char* V_Model = "models/v_m4a1.mdl";
	static constexpr const char* P_Model = "models/p_m4a1.mdl";
	static constexpr const char* W_Model = "models/w_m4a1.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 48;
	static constexpr const auto& DefaultReloadTime = 2.3s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 236.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 192;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 300.0f, 240.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_skull4.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_skull4.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_skull4.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_skull4.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_skull4.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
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
		const int used = std::min(2, m_iClip);
		m_iClip -= used;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		// Twin synchronized anti-zombie rounds
		for (int s = 0; s < used; ++s)
		{
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * (s == 0 ? -0.015f : 0.015f)).Normalize();
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2700.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 255, 210, 65 }, 10, 1, 2);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(32.0f, 290.0f, 580.0f), 55.0f, 210.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 8, 0xFFD241, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.16s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}
};

// ============================================================================
// 3. weapon_skull5 — Skull-5 (Anti-Zombie Semi-Auto Sniper)
// ============================================================================
class CSkull5 : public LinkWeaponTemplate<CSkull5,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AWP>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_skull5";
	static constexpr WeaponIdType WeaponId = WEAPON_SKULL5;
	static constexpr const char* V_Model = "models/v_awp.mdl";
	static constexpr const char* P_Model = "models/p_awp.mdl";
	static constexpr const char* W_Model = "models/w_awp.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 24;
	static constexpr const auto& DefaultReloadTime = 2.3s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 232.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "338Magnum";
		static constexpr int iMaxAmmo1 = 96;
	};

	KnockbackData KnockBack = { 540.0f, 430.0f, 360.0f, 280.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_skull5.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_skull5.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_skull5.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_skull5.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_skull5.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_338magnum", 125 }; }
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
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 3200.0f, 40.0f,
			CSNZ_ScaleDamage(86.0f, 880.0f, 1820.0f), 460.0f, { 255, 225, 80 }, 16, 0.25f);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFFE150, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.34s;
	}

	void SecondaryAttack() override
	{
		if (m_pPlayer->m_iFOV == 90)
			m_pPlayer->m_iFOV = m_pPlayer->pev->fov = 40;
		else if (m_pPlayer->m_iFOV == 40)
			m_pPlayer->m_iFOV = m_pPlayer->pev->fov = 15;
		else
			m_pPlayer->m_iFOV = m_pPlayer->pev->fov = 90;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
	}
};

// ============================================================================
// 4. weapon_skull11 — Skull-11 (Anti-Zombie Auto Shotgun + Slug Mode)
// ============================================================================
class CSkull11 : public LinkWeaponTemplate<CSkull11,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_skull11";
	static constexpr WeaponIdType WeaponId = WEAPON_SKULL11;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 28;
	static constexpr const auto& DefaultReloadTime = 2.4s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 234.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 112;
	};

	KnockbackData KnockBack = { 560.0f, 450.0f, 380.0f, 300.0f, 0.35f };

private:
	bool m_bSlugMode = false;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_skull11.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_skull11.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_skull11.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_skull11.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_skull11.mdl", P_Model);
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
		if (m_bSlugMode)
		{
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 1900.0f, 42.0f,
				CSNZ_ScaleDamage(74.0f, 740.0f, 1520.0f), 500.0f, { 255, 215, 70 }, 18, 0.25f);
		}
		else
		{
			CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
				CSNZ_ScaleDamage(56.0f, 520.0f, 1080.0f), 460.0f, 24.0f, 440.0f, 0.2f, DMG_BULLET | DMG_NEVERGIB);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, vecSrc + gpGlobals->v_forward * 440.0f, { 255, 220, 75 }, 14, 2, 4);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFFDC4B, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (m_bSlugMode ? 0.36s : 0.26s);
	}

	void SecondaryAttack() override
	{
		m_bSlugMode = !m_bSlugMode;
#ifndef CLIENT_DLL
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER,
			m_bSlugMode ? "[Skull-11] Chế độ đạn xuyên giáp Slug!" : "[Skull-11] Chế độ đạn chùm Anti-Zombie");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
	}
};

// ============================================================================
// 5. weapon_crow5 — Crow-5 (Rapid Reload Rifle + RMB Crow Burst)
// ============================================================================
class CCrow5 : public LinkWeaponTemplate<CCrow5,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M4A1>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_crow5";
	static constexpr WeaponIdType WeaponId = WEAPON_CROW5;
	static constexpr const char* V_Model = "models/v_m4a1.mdl";
	static constexpr const char* P_Model = "models/p_m4a1.mdl";
	static constexpr const char* W_Model = "models/w_m4a1.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 50;
	static constexpr const auto& DefaultReloadTime = 1.25s; // Crow Fast Reload System
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 242.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 200;
	};

	KnockbackData KnockBack = { 420.0f, 340.0f, 280.0f, 220.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_crow5.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_crow5.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_crow5.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_crow5.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_crow5.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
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
			Reload();
			return;
		}
		--m_iClip;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2700.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 180, 200, 230 }, 9, 1, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(36.0f, 310.0f, 640.0f), 55.0f, 220.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 8, 0xB4C8E6, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.095s;
	}

	void SecondaryAttack() override
	{
		// Crow Instant Tactical Reload + Burst Shockwave
		if (m_iPrimaryAmmoType >= 0 && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0 && m_iClip < MaxClip)
		{
			int need = MaxClip - m_iClip;
			int take = std::min(need, m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]);
			m_iClip += take;
			m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] -= take;
		}
#ifndef CLIENT_DLL
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 160.0f, { 190, 210, 240 }, 18, 3);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Crow-5] Nạp đạn siêu tốc CROW!");
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.35s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 2.5s;
	}
};

// ============================================================================
// 6. weapon_crow7 — Crow-7 (100-round High-Mobility MG + Instant Reload)
// ============================================================================
class CCrow7 : public LinkWeaponTemplate<CCrow7,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M249>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_crow7";
	static constexpr WeaponIdType WeaponId = WEAPON_CROW7;
	static constexpr const char* V_Model = "models/v_m249.mdl";
	static constexpr const char* P_Model = "models/p_m249.mdl";
	static constexpr const char* W_Model = "models/w_m249.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 100;
	static constexpr const auto& DefaultReloadTime = 1.6s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 236.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 4;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 300;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 300.0f, 240.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_crow7.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_crow7.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_crow7.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_crow7.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_crow7.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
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
			Reload();
			return;
		}
		--m_iClip;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2600.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 185, 205, 240 }, 10, 1, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(35.0f, 315.0f, 650.0f), 58.0f, 230.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xB9CDF0, 0, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.088s;
	}

	void SecondaryAttack() override
	{
		if (m_iPrimaryAmmoType >= 0 && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0 && m_iClip < MaxClip)
		{
			int take = std::min(MaxClip - m_iClip, m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]);
			m_iClip += take;
			m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] -= take;
		}
#ifndef CLIENT_DLL
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 180.0f, { 185, 205, 240 }, 20, 3);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Crow-7] Nạp đạn tức thì CROW!");
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.4s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 3.0s;
	}
};

// ============================================================================
// 7. weapon_vulcanus5 — Vulcanus-5 (Smart Lock-On Rifle)
// ============================================================================
class CVulcanus5 : public LinkWeaponTemplate<CVulcanus5,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AK47>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_vulcanus5";
	static constexpr WeaponIdType WeaponId = WEAPON_VULCANUS5;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 40;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 238.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 160;
	};

	KnockbackData KnockBack = { 430.0f, 340.0f, 280.0f, 220.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_vulcanus5.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_vulcanus5.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_vulcanus5.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_vulcanus5.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_vulcanus5.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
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
		Vector vecDir = gpGlobals->v_forward;
		if (CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 1500.0f, 12.0f))
			vecDir = (pAuto->BodyTarget(vecSrc) - vecSrc).Normalize();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2700.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 255, 110, 45 }, 11, 1, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(38.0f, 330.0f, 680.0f), 58.0f, 230.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xFF6E2D, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.105s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 5)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 5;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		Vector vecDir = gpGlobals->v_forward;
		if (CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 1800.0f, 22.0f))
			vecDir = (pAuto->BodyTarget(vecSrc) - vecSrc).Normalize();
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, vecDir, 2400.0f, 52.0f,
			CSNZ_ScaleDamage(95.0f, 980.0f, 2050.0f), 480.0f, { 255, 95, 30 }, 24, 0.35f);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0xFF5F1E, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.1s;
	}
};

// ============================================================================
// 8. weapon_vulcanus7 — Vulcanus-7 (Heavy MG + Twin Homing Missiles)
// ============================================================================
class CVulcanus7 : public LinkWeaponTemplate<CVulcanus7,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M249>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_vulcanus7";
	static constexpr WeaponIdType WeaponId = WEAPON_VULCANUS7;
	static constexpr const char* V_Model = "models/v_m249.mdl";
	static constexpr const char* P_Model = "models/p_m249.mdl";
	static constexpr const char* W_Model = "models/w_m249.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 120;
	static constexpr const auto& DefaultReloadTime = 3.0s;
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

	KnockbackData KnockBack = { 480.0f, 380.0f, 320.0f, 250.0f, 0.35f };

private:
	int m_iShotCount = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_vulcanus7.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_vulcanus7.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_vulcanus7.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_vulcanus7.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_vulcanus7.mdl", P_Model);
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
		++m_iShotCount;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2600.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 255, 120, 40 }, 10, 1, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(35.0f, 310.0f, 640.0f), 55.0f, 220.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);

		if (m_iShotCount % 10 == 0)
		{
			CSNZProjectileConfig micro;
			micro.flSpeed = 1450.0f;
			micro.flDirectDamage = CSNZ_ScaleDamage(60.0f, 620.0f, 1280.0f);
			micro.flSplashDamage = CSNZ_ScaleDamage(55.0f, 560.0f, 1150.0f);
			micro.flSplashRadius = 170.0f;
			micro.flKnockback = 380.0f;
			micro.flHomingRadius = 420.0f;
			micro.color = { 255, 85, 25 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc + gpGlobals->v_forward * 26.0f, gpGlobals->v_forward, micro);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF7828, 0, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.095s;
	}

	void SecondaryAttack() override
	{
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 26.0f;
		for (int s = -1; s <= 1; s += 2)
		{
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * (0.08f * s)).Normalize();
			CSNZProjectileConfig missile;
			missile.flSpeed = 1400.0f;
			missile.flDirectDamage = CSNZ_ScaleDamage(80.0f, 880.0f, 1800.0f);
			missile.flSplashDamage = CSNZ_ScaleDamage(75.0f, 820.0f, 1680.0f);
			missile.flSplashRadius = 210.0f;
			missile.flKnockback = 480.0f;
			missile.flHomingRadius = 520.0f;
			missile.color = { 255, 70, 20 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, vecDir, missile);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF4614, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 2.8s;
	}
};

// ============================================================================
// 9. weapon_vulcanus11 — Vulcanus-11 (Tactical Shotgun + Homing Plasma)
// ============================================================================
class CVulcanus11 : public LinkWeaponTemplate<CVulcanus11,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_vulcanus11";
	static constexpr WeaponIdType WeaponId = WEAPON_VULCANUS11;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 14;
	static constexpr const auto& DefaultReloadTime = 2.1s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 238.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 70;
	};

	KnockbackData KnockBack = { 540.0f, 430.0f, 360.0f, 280.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_vulcanus11.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_vulcanus11.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_vulcanus11.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_vulcanus11.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_vulcanus11.mdl", P_Model);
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
			CSNZ_ScaleDamage(58.0f, 520.0f, 1080.0f), 470.0f, 24.0f, 430.0f, 0.2f, DMG_BULLET | DMG_NEVERGIB);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, vecSrc + gpGlobals->v_forward * 450.0f, { 255, 110, 35 }, 14, 2, 5);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF6E23, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.34s;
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
		for (int i = -1; i <= 1; ++i)
		{
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * (0.12f * i)).Normalize();
			CSNZProjectileConfig orb;
			orb.flSpeed = 1450.0f;
			orb.flDirectDamage = CSNZ_ScaleDamage(65.0f, 700.0f, 1450.0f);
			orb.flSplashDamage = CSNZ_ScaleDamage(55.0f, 600.0f, 1250.0f);
			orb.flSplashRadius = 165.0f;
			orb.flKnockback = 420.0f;
			orb.flHomingRadius = 460.0f;
			orb.color = { 255, 95, 30 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, vecDir, orb);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF5F1E, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.4s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_skull1, CSkull1)
LINK_ENTITY_TO_CLASS(weapon_skull4, CSkull4)
LINK_ENTITY_TO_CLASS(weapon_skull5, CSkull5)
LINK_ENTITY_TO_CLASS(weapon_skull11, CSkull11)
LINK_ENTITY_TO_CLASS(weapon_crow5, CCrow5)
LINK_ENTITY_TO_CLASS(weapon_crow7, CCrow7)
LINK_ENTITY_TO_CLASS(weapon_vulcanus5, CVulcanus5)
LINK_ENTITY_TO_CLASS(weapon_vulcanus7, CVulcanus7)
LINK_ENTITY_TO_CLASS(weapon_vulcanus11, CVulcanus11)

} // namespace sv / cl
