/*
wpn_voidpistolex.cpp - Void Avenger EX (2022 CSN:Z Super Pistol)
Enhanced Overseer dark-matter sidearm:
- Primary: High-impact dark-matter bursts that accumulate Singularity Energy.
- Secondary (<Void Singularity>): Launches a dark-matter singularity orb that
  erupts into a violent Black Hole pulling nearby zombies inward before collapsing!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CVoidpistolEX : public LinkWeaponTemplate<CVoidpistolEX,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_DEAGLE>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_voidpistolex";
	static constexpr WeaponIdType WeaponId = WEAPON_VOIDPISTOLEX;
	static constexpr const char* V_Model = "models/v_deagle.mdl";
	static constexpr const char* P_Model = "models/p_deagle.mdl";
	static constexpr const char* W_Model = "models/w_deagle.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "onehanded";
	static constexpr int MaxClip = 50;
	static constexpr const auto& DefaultReloadTime = 1.9s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 260.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "50AE";
		static constexpr int iMaxAmmo1 = 150;
	};

	KnockbackData KnockBack = { 380.0f, 300.0f, 240.0f, 190.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_voidpistolex.mdl", V_Model, "models/v_voidpistol.mdl");
		CSNZ_PrecacheModel("models/p_voidpistolex.mdl", P_Model, "models/p_voidpistol.mdl");
		CSNZ_PrecacheModel("models/w_voidpistolex.mdl", W_Model, "models/w_voidpistol.mdl");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_voidpistolex.mdl", V_Model, "models/v_voidpistol.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_voidpistolex.mdl", P_Model, "models/p_voidpistol.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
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
		Vector vecDir = gpGlobals->v_forward;

		CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 700.0f, 14.0f);
		if (pAuto)
			vecDir = (pAuto->BodyTarget(vecSrc) - vecSrc).Normalize();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2200.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 16.0f, tr.vecEndPos, { 150, 55, 255 }, 14, 2, 8);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(36.0f, 310.0f, 620.0f), 85.0f, 200.0f, 0.25f, DMG_ENERGYBEAM | DMG_NEVERGIB);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x9637FF, 2, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.13s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 10)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 10;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;

		// Singularity Black Hole launcher
		CSNZProjectileConfig cfg;
		cfg.flSpeed = 1100.0f;
		cfg.flDirectDamage = CSNZ_ScaleDamage(60.0f, 650.0f, 1350.0f);
		cfg.flSplashDamage = CSNZ_ScaleDamage(45.0f, 450.0f, 950.0f);
		cfg.flSplashRadius = 180.0f;
		cfg.flKnockback = 180.0f;
		cfg.flSlowDuration = 0.7f;
		cfg.bSpawnVortexOnHit = true;
		cfg.flVortexRadius = 290.0f;
		cfg.flVortexDuration = 3.5f;
		cfg.flVortexTickDamage = CSNZ_ScaleDamage(28.0f, 280.0f, 620.0f);
		cfg.flVortexPullForce = 340.0f; // pulls enemies into the black hole!
		cfg.color = { 135, 45, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cfg);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0x872DFF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.1s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_voidpistolex, CVoidpistolEX)

} // namespace sv / cl
