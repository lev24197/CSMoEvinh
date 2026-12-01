/*
wpn_csnz_janus.cpp - CSN:Z Janus (Transformation System) Weapon Series
Includes:
- weapon_janus1   : Janus-1 (Grenade Pistol -> RMB Janus Rapid Explosive Transform)
- weapon_janus3   : Janus-3 (SMG -> RMB Hyper-Fire Plasma Transform)
- weapon_janusmk5 : Janus-5 (Assault Rifle -> RMB Full-Auto Overdrive Transform)
- weapon_janus7   : Janus-7 (200-round MG -> RMB Auto-Lock Lightning Chain Transform)
- weapon_janus11  : Janus-11 (Shotgun -> RMB Piercing Plasma Slug Transform)
- knife_janus9    : Janus-9 (Scythe Blade -> RMB 240-deg Crimson Janus Crescent)
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

// ============================================================================
// 1. weapon_janus1 — Janus-1 (Explosive Pistol + Janus Transform)
// ============================================================================
class CJanus1 : public LinkWeaponTemplate<CJanus1,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_DEAGLE>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_janus1";
	static constexpr WeaponIdType WeaponId = WEAPON_JANUS1;
	static constexpr const char* V_Model = "models/v_deagle.mdl";
	static constexpr const char* P_Model = "models/p_deagle.mdl";
	static constexpr const char* W_Model = "models/w_deagle.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "onehanded";
	static constexpr int MaxClip = 6;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "50AE";
		static constexpr int iMaxAmmo1 = 42;
	};

	KnockbackData KnockBack = { 480.0f, 380.0f, 300.0f, 220.0f, 0.35f };

private:
	int m_iJanusCharge = 5;
	time_point_t m_flTransformEnd = invalid_time_point;

	bool IsTransformed() const { return m_flTransformEnd != invalid_time_point && gpGlobals->time < m_flTransformEnd; }

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_janus1.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_janus1.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_janus1.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_janus1.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_janus1.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_50ae", 40 }; }
#endif

	void PrimaryAttack() override
	{
		const bool bTrans = IsTransformed();
		if (!bTrans && m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		if (!bTrans)
		{
			--m_iClip;
			m_iJanusCharge = std::min(5, m_iJanusCharge + 1);
		}

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 20.0f;

		CSNZProjectileConfig shell;
		shell.flSpeed = bTrans ? 1550.0f : 1250.0f;
		shell.flDirectDamage = CSNZ_ScaleDamage(75.0f, bTrans ? 860.0f : 620.0f, bTrans ? 1750.0f : 1250.0f);
		shell.flSplashDamage = CSNZ_ScaleDamage(68.0f, bTrans ? 760.0f : 540.0f, bTrans ? 1550.0f : 1100.0f);
		shell.flSplashRadius = bTrans ? 210.0f : 170.0f;
		shell.flKnockback = 450.0f;
		shell.color = bTrans ? CSNZColor{ 255, 190, 40 } : CSNZColor{ 255, 80, 50 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, shell);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFFAA28, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (bTrans ? 0.30s : 0.65s);
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iJanusCharge < 5)
		{
#ifndef CLIENT_DLL
			ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-1] Cần đủ 5 tín hiệu để biến hình!");
#endif
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
			return;
		}
		m_iJanusCharge = 0;
		m_flTransformEnd = gpGlobals->time + 6.5s;
#ifndef CLIENT_DLL
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 180.0f, { 255, 200, 40 }, 20, 4);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-1] BIẾN HÌNH JANUS KÍCH HOẠT (6.5s)!");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0s;
	}
};

// ============================================================================
// 2. weapon_janus3 — Janus-3 (SMG + Hyper-Fire Transform)
// ============================================================================
class CJanus3 : public LinkWeaponTemplate<CJanus3,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_MP5N>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_janus3";
	static constexpr WeaponIdType WeaponId = WEAPON_JANUS3;
	static constexpr const char* V_Model = "models/v_mp5.mdl";
	static constexpr const char* P_Model = "models/p_mp5.mdl";
	static constexpr const char* W_Model = "models/w_mp5.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "mp5";
	static constexpr int MaxClip = 50;
	static constexpr const auto& DefaultReloadTime = 1.9s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "45acp";
		static constexpr int iMaxAmmo1 = 200;
	};

	KnockbackData KnockBack = { 360.0f, 280.0f, 230.0f, 180.0f, 0.35f };

private:
	int m_iJanusCharge = 25;
	time_point_t m_flTransformEnd = invalid_time_point;
	bool IsTransformed() const { return m_flTransformEnd != invalid_time_point && gpGlobals->time < m_flTransformEnd; }

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_janus3.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_janus3.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_janus3.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_janus3.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_janus3.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_45acp", 25 }; }
#endif

	void PrimaryAttack() override
	{
		const bool bTrans = IsTransformed();
		if (!bTrans && m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		if (!bTrans)
		{
			--m_iClip;
			m_iJanusCharge = std::min(25, m_iJanusCharge + 1);
		}
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2300.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos,
			bTrans ? CSNZColor{ 255, 210, 45 } : CSNZColor{ 140, 215, 255 }, bTrans ? 16 : 9, 2, bTrans ? 5 : 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(bTrans ? 38.0f : 27.0f, bTrans ? 380.0f : 220.0f, bTrans ? 780.0f : 450.0f),
			bTrans ? 105.0f : 48.0f, bTrans ? 280.0f : 170.0f, 0.0f, DMG_ENERGYBEAM | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xFFD22D, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (bTrans ? 0.068s : 0.095s);
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.4s;
	}

	void SecondaryAttack() override
	{
		if (m_iJanusCharge < 25)
		{
#ifndef CLIENT_DLL
			ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-3] Tín hiệu Janus chưa đủ!");
#endif
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
			return;
		}
		m_iJanusCharge = 0;
		m_flTransformEnd = gpGlobals->time + 7.5s;
#ifndef CLIENT_DLL
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 180.0f, { 255, 210, 45 }, 20, 4);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-3] CHẾ ĐỘ SIÊU TỐC JANUS (7.5s)!");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0s;
	}
};

// ============================================================================
// 3. weapon_janusmk5 — Janus-5 (Assault Rifle + Janus Overdrive)
// ============================================================================
class CJanusMK5 : public LinkWeaponTemplate<CJanusMK5,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M4A1>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_janusmk5";
	static constexpr WeaponIdType WeaponId = WEAPON_JANUSMK5;
	static constexpr const char* V_Model = "models/v_m4a1.mdl";
	static constexpr const char* P_Model = "models/p_m4a1.mdl";
	static constexpr const char* W_Model = "models/w_m4a1.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 35;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 238.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 175;
	};

	KnockbackData KnockBack = { 430.0f, 340.0f, 280.0f, 220.0f, 0.35f };

private:
	int m_iJanusCharge = 25;
	time_point_t m_flTransformEnd = invalid_time_point;
	bool IsTransformed() const { return m_flTransformEnd != invalid_time_point && gpGlobals->time < m_flTransformEnd; }

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_janus5.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_janus5.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_janus5.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_janus5.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_janus5.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556nato", 60 }; }
#endif

	void PrimaryAttack() override
	{
		const bool bTrans = IsTransformed();
		if (!bTrans && m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		if (!bTrans)
		{
			--m_iClip;
			m_iJanusCharge = std::min(25, m_iJanusCharge + 1);
		}
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		if (bTrans)
		{
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2400.0f, 44.0f,
				CSNZ_ScaleDamage(46.0f, 460.0f, 940.0f), 320.0f, { 255, 200, 35 }, 20, 0.2f);
		}
		else
		{
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2600.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 120, 190, 255 }, 10, 1, 2);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(36.0f, 300.0f, 610.0f), 55.0f, 210.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 8, 0xFFC823, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (bTrans ? 0.085s : 0.105s);
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iJanusCharge < 25)
		{
#ifndef CLIENT_DLL
			ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-5] Chưa tích đủ tín hiệu Janus!");
#endif
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
			return;
		}
		m_iJanusCharge = 0;
		m_flTransformEnd = gpGlobals->time + 8.0s;
#ifndef CLIENT_DLL
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 200.0f, { 255, 200, 35 }, 22, 4);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-5] BIẾN HÌNH XUYÊN PHÁ JANUS (8.0s)!");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0s;
	}
};

// ============================================================================
// 4. weapon_janus7 — Janus-7 (Thunder Jail MG + Auto-Lock Lightning)
// ============================================================================
class CJanus7 : public LinkWeaponTemplate<CJanus7,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M249>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_janus7";
	static constexpr WeaponIdType WeaponId = WEAPON_JANUS7;
	static constexpr const char* V_Model = "models/v_m249.mdl";
	static constexpr const char* P_Model = "models/p_m249.mdl";
	static constexpr const char* W_Model = "models/w_m249.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 200;
	static constexpr const auto& DefaultReloadTime = 3.2s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 225.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 4;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 400;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 300.0f, 240.0f, 0.35f };

private:
	int m_iJanusCharge = 40;
	time_point_t m_flTransformEnd = invalid_time_point;
	bool IsTransformed() const { return m_flTransformEnd != invalid_time_point && gpGlobals->time < m_flTransformEnd; }

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_janus7.mdl", V_Model, "models/v_janus7xmas.mdl");
		CSNZ_PrecacheModel("models/p_janus7.mdl", P_Model, "models/p_janus7xmas.mdl");
		CSNZ_PrecacheModel("models/w_janus7.mdl", W_Model, "models/w_janus7xmas.mdl");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_janus7.mdl", V_Model, "models/v_janus7xmas.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_janus7.mdl", P_Model, "models/p_janus7xmas.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.75s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556natobox", 100 }; }
#endif

	void PrimaryAttack() override
	{
		const bool bTrans = IsTransformed();
		if (!bTrans && m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		if (!bTrans)
		{
			--m_iClip;
			m_iJanusCharge = std::min(40, m_iJanusCharge + 1);
		}
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		if (bTrans)
		{
			// Auto-lock lightning chain zapping enemies in front cone!
			CBaseEntity* pTarget = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, gpGlobals->v_forward, 1100.0f, 35.0f);
			Vector vecHit = pTarget ? pTarget->BodyTarget(vecSrc) : (vecSrc + gpGlobals->v_forward * 900.0f);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, vecHit, { 90, 225, 255 }, 22, 2, 18);
			CSNZ_AreaDamage(vecHit, this, m_pPlayer,
				CSNZ_ScaleDamage(45.0f, 490.0f, 1020.0f), 145.0f, 340.0f, 0.35f, DMG_SHOCK | DMG_NEVERGIB);
		}
		else
		{
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2600.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 255, 215, 85 }, 9, 1, 2);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(33.0f, 275.0f, 560.0f), 55.0f, 200.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x5AE1FF, 0, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (bTrans ? 0.11s : 0.095s);
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iJanusCharge < 40)
		{
#ifndef CLIENT_DLL
			ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-7] Tín hiệu Lôi Ngục chưa đủ!");
#endif
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
			return;
		}
		m_iJanusCharge = 0;
		m_flTransformEnd = gpGlobals->time + 9.0s;
#ifndef CLIENT_DLL
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 220.0f, { 90, 225, 255 }, 24, 4);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-7] LÔI NGỤC SẤM SÉT TỰ KHÓA MỤC TIÊU (9.0s)!");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0s;
	}
};

// ============================================================================
// 5. weapon_janus11 — Janus-11 (Shotgun + Plasma Slug Transform)
// ============================================================================
class CJanus11 : public LinkWeaponTemplate<CJanus11,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M3>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_janus11";
	static constexpr WeaponIdType WeaponId = WEAPON_JANUS11;
	static constexpr const char* V_Model = "models/v_m3.mdl";
	static constexpr const char* P_Model = "models/p_m3.mdl";
	static constexpr const char* W_Model = "models/w_m3.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 15;
	static constexpr const auto& DefaultReloadTime = 2.2s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 238.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 75;
	};

	KnockbackData KnockBack = { 540.0f, 430.0f, 360.0f, 280.0f, 0.35f };

private:
	int m_iJanusCharge = 10;
	time_point_t m_flTransformEnd = invalid_time_point;
	bool IsTransformed() const { return m_flTransformEnd != invalid_time_point && gpGlobals->time < m_flTransformEnd; }

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_janus11.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_janus11.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_janus11.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_janus11.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_janus11.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_buckshot", 65 }; }
#endif

	void PrimaryAttack() override
	{
		const bool bTrans = IsTransformed();
		if (!bTrans && m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		if (!bTrans)
		{
			--m_iClip;
			m_iJanusCharge = std::min(10, m_iJanusCharge + 1);
		}
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		if (bTrans)
		{
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 1800.0f, 65.0f,
				CSNZ_ScaleDamage(90.0f, 950.0f, 1950.0f), 620.0f, { 255, 215, 50 }, 30, 0.4f);
		}
		else
		{
			CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
				CSNZ_ScaleDamage(54.0f, 470.0f, 980.0f), 460.0f, 22.0f, 400.0f, 0.15f, DMG_BULLET | DMG_NEVERGIB);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, vecSrc + gpGlobals->v_forward * 440.0f, { 160, 210, 255 }, 14, 2, 4);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFFD732, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (bTrans ? 0.34s : 0.55s);
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.6s;
	}

	void SecondaryAttack() override
	{
		if (m_iJanusCharge < 10)
		{
#ifndef CLIENT_DLL
			ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-11] Cần đủ 10 tín hiệu Janus!");
#endif
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
			return;
		}
		m_iJanusCharge = 0;
		m_flTransformEnd = gpGlobals->time + 7.0s;
#ifndef CLIENT_DLL
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 200.0f, { 255, 215, 50 }, 22, 4);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Janus-11] CHẾ ĐỘ ĐẠN XUYÊN PLASMA (7.0s)!");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0s;
	}
};

// ============================================================================
// 6. knife_janus9 — Janus-9 (Janus Crescent Blade)
// ============================================================================
class CKnifeJanus9 : public LinkWeaponTemplate<CKnifeJanus9,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_KNIFE>::template type
>
{
public:
	static constexpr const char* ClassName = "knife_janus9";
	static constexpr const char* V_Model = "models/v_knife.mdl";
	static constexpr const char* P_Model = "models/p_knife.mdl";
	static constexpr const char* W_Model = "models/w_knife.mdl";
	static constexpr int MaxClip = -1;
	static constexpr InventorySlotType ItemSlot = KNIFE_SLOT;
	static constexpr const char* AnimExtension = "knife";
	static constexpr float PlayerMaxSpeed = 260.0f;

	KnockbackData KnockBack = { 500.0f, 400.0f, 340.0f, 260.0f, 0.5f };

private:
	int m_iSignal = 2;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_janus9.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_janus9.mdl", P_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_janus9.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_janus9.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

	void PrimaryAttack() override
	{
		SendWeaponAnim(6, UseDecrement() != FALSE);
		m_iSignal = std::min(2, m_iSignal + 1);
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		int hits = CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(62.0f, 510.0f, 1050.0f), 125.0f, 75.0f, 340.0f, 0.25f, DMG_SLASH | DMG_NEVERGIB);
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, hits > 0 ? "weapons/knife_hit1.wav" : "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM);
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.35s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
	}

	void SecondaryAttack() override
	{
		SendWeaponAnim(4, UseDecrement() != FALSE);
		const bool bCharged = (m_iSignal >= 2);
		m_iSignal = 0;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(bCharged ? 120.0f : 80.0f, bCharged ? 1320.0f : 720.0f, bCharged ? 2700.0f : 1450.0f),
			bCharged ? 210.0f : 145.0f, bCharged ? 120.0f : 80.0f, bCharged ? 640.0f : 380.0f, 0.5f, DMG_SLASH | DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 32), bCharged ? 210.0f : 140.0f, { 255, 195, 35 }, 22, 3);
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM);
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.75s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.95s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_janus1, CJanus1)
LINK_ENTITY_TO_CLASS(weapon_janus3, CJanus3)
LINK_ENTITY_TO_CLASS(weapon_janusmk5, CJanusMK5)
LINK_ENTITY_TO_CLASS(weapon_janus7, CJanus7)
LINK_ENTITY_TO_CLASS(weapon_janus11, CJanus11)
LINK_ENTITY_TO_CLASS(knife_janus9, CKnifeJanus9)

} // namespace sv / cl
