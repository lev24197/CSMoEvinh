/*
wpn_y22s2sfpistol.cpp - SF Pistol EX / Death Ray EX (2022 Season 2 Super Pistol)
High-tech energy sidearm:
- Primary: Pinpoint rapid cyan laser pulses with zero recoil spread.
- Secondary: Fires an energy field emitter deploying CY22s2SFpistolField (or
  CCSNZVortexField stun zone fallback) that damages and slows zombies in area!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CY22s2SFpistol : public LinkWeaponTemplate<CY22s2SFpistol,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_DEAGLE>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_y22s2sfpistol";
	static constexpr WeaponIdType WeaponId = WEAPON_Y22S2SFPISTOL;
	static constexpr const char* V_Model = "models/v_deagle.mdl";
	static constexpr const char* P_Model = "models/p_deagle.mdl";
	static constexpr const char* W_Model = "models/w_deagle.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "onehanded";
	static constexpr int MaxClip = 28;
	static constexpr const auto& DefaultReloadTime = 1.6s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 255.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "50AE";
		static constexpr int iMaxAmmo1 = 140;
	};

	KnockbackData KnockBack = { 340.0f, 260.0f, 220.0f, 180.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_y22s2sfpistol.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_y22s2sfpistol.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_y22s2sfpistol.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_y22s2sfpistol.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_y22s2sfpistol.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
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
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 16.0f, tr.vecEndPos, { 40, 220, 255 }, 14, 2, 4);

		CBaseEntity* pHit = tr.pHit ? CBaseEntity::Instance(tr.pHit) : nullptr;
		if (pHit && CSNZ_IsValidEnemy(m_pPlayer, pHit))
		{
			ClearMultiDamage();
			pHit->TakeDamage(pev, m_pPlayer->pev, CSNZ_ScaleDamage(38.0f, 320.0f, 640.0f), DMG_ENERGYBEAM | DMG_NEVERGIB);
			ApplyMultiDamage(pev, m_pPlayer->pev);
			CSNZ_ApplyKnockbackAndSlow(pHit, gpGlobals->v_forward, 210.0f, 0.35f);
		}
		CSNZ_DrawDLight(tr.vecEndPos, { 40, 215, 255 }, 18, 2);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x28DCFF, 2, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.14s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 6)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 6;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 1200.0f, ignore_monsters, m_pPlayer->edict(), &tr);

		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 60, 240, 255 }, 22, 4, 10);

		if (CSNZ_FileExists("models/ef_y22s2sfpistol.mdl"))
		{
			CY22s2SFpistolField::Create(1, tr.vecEndPos, g_vecZero, m_pPlayer->edict(), (int)m_pPlayer->m_iTeam);
		}
		else
		{
			CSNZVortexConfig fCfg;
			fCfg.flRadius = 210.0f;
			fCfg.flDuration = 4.0f;
			fCfg.flTickInterval = 0.35f;
			fCfg.flTickDamage = CSNZ_ScaleDamage(22.0f, 220.0f, 460.0f);
			fCfg.flFinalDamage = CSNZ_ScaleDamage(60.0f, 600.0f, 1250.0f);
			fCfg.flPullForce = 120.0f;
			fCfg.flSlowDuration = 0.85f;
			fCfg.color = { 45, 225, 255 };
			CCSNZVortexField::Create(m_pPlayer, tr.vecEndPos, fCfg);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0x3CF0FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_y22s2sfpistol, CY22s2SFpistol)

} // namespace sv / cl
