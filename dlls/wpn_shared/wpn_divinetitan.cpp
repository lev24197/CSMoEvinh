/*
wpn_divinetitan.cpp - Sandalphon (2022 CSN:Z Epic Equipment Weapon — Grenade Slot!)
Archangel relic carried in the Equipment/Grenade slot (Slot 4) so it can be paired
with any Primary Epic weapon:
- Primary: Continuous Sacred Light Laser locking onto targets ahead with golden rays.
- Secondary: Fires explosive Divine Orbs with AoE blast & knockback.
- Reload (R) / Special Summon: Summons Archangel Sandalphon's orbital light pillars
  at the aimed location (CCSNZVortexField with bSkyPillars = true)!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CDivineTitan : public LinkWeaponTemplate<CDivineTitan,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_HEGRENADE>::template type,
	TPrecacheEvent,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_divinetitan";
	static constexpr WeaponIdType WeaponId = WEAPON_DIVINETITAN;
	static constexpr const char* V_Model = "models/v_hegrenade.mdl";
	static constexpr const char* P_Model = "models/p_hegrenade.mdl";
	static constexpr const char* W_Model = "models/w_hegrenade.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = GRENADE_SLOT;
	static constexpr const char* AnimExtension = "grenade";
	static constexpr int MaxClip = 100;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 255.0f;
	static constexpr int ANIM_IDLE1 = 0;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "HEGrenade";
		static constexpr int iMaxAmmo1 = 1;
		static constexpr int iSlot = 3;
		static constexpr int iPosition = 1;
		static constexpr int iFlags = 0;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 300.0f, 240.0f, 0.35f };

private:
	int m_iSummonCharge = 100;
	time_point_t m_flLastRegen = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_divinetitan.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_divinetitan.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_divinetitan.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_divinetitan.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_divinetitan.mdl", P_Model);
		if (m_iClip <= 0)
			m_iClip = MaxClip;
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

	void ItemPostFrame() override
	{
		if (m_flLastRegen == invalid_time_point || gpGlobals->time >= m_flLastRegen + 0.25s)
		{
			m_flLastRegen = gpGlobals->time;
			if (m_iClip < MaxClip)
				m_iClip = std::min(MaxClip, m_iClip + 2);
			if (m_iSummonCharge < 100)
				m_iSummonCharge = std::min(100, m_iSummonCharge + 3);
		}
		Base::ItemPostFrame();
	}

	void PrimaryAttack() override
	{
		if (m_iClip < 2)
		{
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		m_iClip -= 2;
		m_iSummonCharge = std::min(100, m_iSummonCharge + 4);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		Vector vecDir = gpGlobals->v_forward;

		CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 1100.0f, 18.0f);
		Vector vecEnd;
		if (pAuto)
		{
			vecEnd = pAuto->BodyTarget(vecSrc);
			vecDir = (vecEnd - vecSrc).Normalize();
		}
		else
		{
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + vecDir * 1200.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			vecEnd = tr.vecEndPos;
		}

		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, vecEnd, { 255, 240, 140 }, 20, 2, 10);
		CSNZ_AreaDamage(vecEnd, this, m_pPlayer,
			CSNZ_ScaleDamage(30.0f, 260.0f, 540.0f), 110.0f, 220.0f, 0.25f, DMG_ENERGYBEAM | DMG_NEVERGIB);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFFF08C, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.14s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.2s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 12)
		{
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 12;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;

		CSNZProjectileConfig cfg;
		cfg.flSpeed = 1300.0f;
		cfg.flDirectDamage = CSNZ_ScaleDamage(75.0f, 760.0f, 1600.0f);
		cfg.flSplashDamage = CSNZ_ScaleDamage(85.0f, 880.0f, 1850.0f);
		cfg.flSplashRadius = 230.0f;
		cfg.flKnockback = 480.0f;
		cfg.flSlowDuration = 0.6f;
		cfg.flHomingRadius = 420.0f;
		cfg.color = { 255, 230, 120 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cfg);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFFE678, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.75s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.6s;
	}

	void Reload() override
	{
		if (m_iSummonCharge < 60)
			return;
		m_iSummonCharge = 0;

#ifndef CLIENT_DLL
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 900.0f, ignore_monsters, m_pPlayer->edict(), &tr);

		// Summon Archangel Sandalphon's Orbital Light Pillars
		CSNZVortexConfig archCfg;
		archCfg.flRadius = 320.0f;
		archCfg.flDuration = 5.0f;
		archCfg.flTickInterval = 0.35f;
		archCfg.flTickDamage = CSNZ_ScaleDamage(45.0f, 480.0f, 1050.0f);
		archCfg.flFinalDamage = CSNZ_ScaleDamage(125.0f, 1600.0f, 3400.0f);
		archCfg.flPullForce = 220.0f;
		archCfg.flSlowDuration = 0.6f;
		archCfg.bSkyPillars = true;
		archCfg.color = { 255, 238, 145 };
		CCSNZVortexField::Create(m_pPlayer, tr.vecEndPos, archCfg);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Sandalphon] ARCHANGEL SUMMONED!");
#endif

		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_divinetitan, CDivineTitan)

} // namespace sv / cl
