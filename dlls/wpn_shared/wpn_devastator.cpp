/*
wpn_devastator.cpp - M2HB Devastator (2021 CSN:Z Transcendent Machine Gun)
Heavy high-caliber ordnance machine gun:
- Primary: 150-round high-impact explosive micro-rounds with relentless suppression.
- Secondary (<Devastation Barrage>): Fires high-velocity explosive orbital shells
  that detonate with massive AoE blast & knockback.
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CDevastator : public LinkWeaponTemplate<CDevastator,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M249>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_devastator";
	static constexpr WeaponIdType WeaponId = WEAPON_DEVASTATOR;
	static constexpr const char* V_Model = "models/v_m249.mdl";
	static constexpr const char* P_Model = "models/p_m249.mdl";
	static constexpr const char* W_Model = "models/w_m249.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 150;
	static constexpr const auto& DefaultReloadTime = 2.6s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 225.0f;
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
		CSNZ_PrecacheModel("models/v_devastator.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_devastator.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_devastator.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_devastator.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_devastator.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.85s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556natobox", 120 }; }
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
		UTIL_MakeVectors(m_pPlayer->pev->v_angle + m_pPlayer->pev->punchangle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * RANDOM_FLOAT(-0.025f, 0.025f) + gpGlobals->v_up * RANDOM_FLOAT(-0.025f, 0.025f)).Normalize();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2400.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 255, 175, 65 }, 10, 1, 2);

		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(34.0f, 260.0f, 520.0f), 90.0f, 230.0f, 0.15f, DMG_BLAST | DMG_NEVERGIB);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFFAF41, 0, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.105s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.15s;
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
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 28.0f;

		CSNZProjectileConfig cfg;
		cfg.flSpeed = 1650.0f;
		cfg.flDirectDamage = CSNZ_ScaleDamage(95.0f, 920.0f, 1950.0f);
		cfg.flSplashDamage = CSNZ_ScaleDamage(110.0f, 1100.0f, 2300.0f);
		cfg.flSplashRadius = 250.0f;
		cfg.flKnockback = 540.0f;
		cfg.flSlowDuration = 0.5f;
		cfg.color = { 255, 130, 35 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cfg);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF8223, 1, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.95s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2.0s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_devastator, CDevastator)

} // namespace sv / cl
