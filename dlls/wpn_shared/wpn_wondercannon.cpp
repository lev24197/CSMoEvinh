/*
wpn_wondercannon.cpp - Lightning Fury / Wonder Cannon (2020 CSN:Z Transcendent Weapon)
Primary unleashes instant chain-lightning electric bursts that leap across enemies
and detonate; Secondary plants arc-lightning mines (CWonderCannonMine when Citrus
assets exist, or CCSNZVortexField electric mines on stock assets).
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CWonderCannon : public LinkWeaponTemplate<CWonderCannon,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_wondercannon";
	static constexpr WeaponIdType WeaponId = WEAPON_WONDERCANNON;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 25;
	static constexpr const auto& DefaultReloadTime = 2.1s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 240.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 100;
	};

	KnockbackData KnockBack = { 480.0f, 360.0f, 300.0f, 240.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_wondercannon.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_wondercannon.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_wondercannon.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_wondercannon.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_wondercannon.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.8s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_buckshot", 120 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.25s;
			return;
		}
		--m_iClip;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Chain-lightning cone blast hitting up to 6 targets + arcing lightning beams
		const float flConeDmg = CSNZ_ScaleDamage(46.0f, 360.0f, 740.0f);
		std::vector<CBaseEntity*> hitList;
		CBaseEntity* pEnt = nullptr;
		const float flMinDot = cosf(32.0f * (float)(M_PI / 180.0));

		while ((pEnt = UTIL_FindEntityInSphere(pEnt, vecSrc, 560.0f)) != nullptr && hitList.size() < 6)
		{
			if (!CSNZ_IsValidEnemy(m_pPlayer, pEnt))
				continue;
			Vector vecSpot = pEnt->BodyTarget(vecSrc);
			Vector vecDir = (vecSpot - vecSrc).Normalize();
			if (DotProduct(vecDir, gpGlobals->v_forward) < flMinDot)
				continue;
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSpot, ignore_monsters, m_pPlayer->edict(), &tr);
			if (tr.flFraction < 0.9f)
				continue;

			hitList.push_back(pEnt);
			ClearMultiDamage();
			pEnt->TakeDamage(pev, m_pPlayer->pev, flConeDmg, DMG_SHOCK | DMG_NEVERGIB);
			ApplyMultiDamage(pev, m_pPlayer->pev);
			CSNZ_ApplyKnockbackAndSlow(pEnt, vecDir, 310.0f, 0.35f);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 24.0f, vecSpot, { 255, 120, 40 }, 20, 3, 18);
		}

		// Chain lightning between struck targets
		for (size_t i = 1; i < hitList.size(); ++i)
		{
			CSNZ_DrawBeam(hitList[i - 1]->BodyTarget(vecSrc), hitList[i]->BodyTarget(vecSrc), { 255, 220, 80 }, 16, 4, 22);
			CSNZ_DrawBurst(hitList[i]->pev->origin, { 255, 130, 40 }, 110.0f, false);
		}

		if (hitList.empty())
		{
			Vector vecEnd = vecSrc + gpGlobals->v_forward * 480.0f;
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecEnd, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 255, 130, 50 }, 18, 2, 16);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF7828, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.38s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.38s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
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
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 36.0f;

		if (CSNZ_FileExists("models/bomb_wondercannon.mdl"))
		{
			CWonderCannonMine* pMine = CWonderCannonMine::Create(0, vecSrc, m_pPlayer->pev->v_angle, m_pPlayer->edict());
			if (pMine)
				pMine->Init(m_pPlayer, this);
		}
		else
		{
			CSNZProjectileConfig cfg;
			cfg.flSpeed = 950.0f;
			cfg.flDirectDamage = CSNZ_ScaleDamage(65.0f, 480.0f, 950.0f);
			cfg.flSplashDamage = CSNZ_ScaleDamage(85.0f, 680.0f, 1450.0f);
			cfg.flSplashRadius = 240.0f;
			cfg.flKnockback = 420.0f;
			cfg.flSlowDuration = 0.6f;
			cfg.bSpawnVortexOnHit = true;
			cfg.flVortexRadius = 230.0f;
			cfg.flVortexDuration = 2.5f;
			cfg.flVortexTickDamage = CSNZ_ScaleDamage(24.0f, 210.0f, 420.0f);
			cfg.flVortexPullForce = -220.0f;
			cfg.color = { 255, 145, 45 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cfg);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF912D, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.9s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_wondercannon, CWonderCannon)

} // namespace sv / cl
