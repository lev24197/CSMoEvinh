/*
wpn_pianogunex.cpp - Psychic Harmonium EX / Psychic Sizer (2020/2023 CSN:Z Epic Edition)
Upgraded harmonic overdrive version of Psychic Harmonium: fires rapid twin-phase
sonic waves, wider radial sonic shockwaves, and combo harmonic vortex surges.
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CPianoGunEX : public LinkWeaponTemplate<CPianoGunEX,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AK47>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_pianogunex";
	static constexpr WeaponIdType WeaponId = WEAPON_PIANOGUNEX;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 55;
	static constexpr const auto& DefaultReloadTime = 1.85s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 245.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 220;
	};

	KnockbackData KnockBack = { 460.0f, 350.0f, 290.0f, 240.0f, 0.3f };

private:
	int m_iOverdrive = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_pianogunex.mdl", V_Model, "models/v_pianogun.mdl");
		CSNZ_PrecacheModel("models/p_pianogunex.mdl", P_Model, "models/p_pianogun.mdl");
		CSNZ_PrecacheModel("models/w_pianogunex.mdl", W_Model, "models/w_pianogun.mdl");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_pianogunex.mdl", V_Model, "models/v_pianogun.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_pianogunex.mdl", P_Model, "models/p_pianogun.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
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
		++m_iOverdrive;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 22.0f;

		if (CSNZ_FileExists("models/ef_pianogunwave_a.mdl"))
		{
			CPianoGunWave::Create(1, 0, vecSrc, m_pPlayer->pev->v_angle, m_pPlayer->edict(), (int)m_pPlayer->m_iTeam);
		}
		else
		{
			CSNZProjectileConfig cfg;
			cfg.flSpeed = 1550.0f;
			cfg.flDirectDamage = CSNZ_ScaleDamage(40.0f, 310.0f, 620.0f);
			cfg.flSplashDamage = CSNZ_ScaleDamage(32.0f, 230.0f, 460.0f);
			cfg.flSplashRadius = 155.0f;
			cfg.flKnockback = 300.0f;
			cfg.bPiercing = true;
			cfg.flLifeTime = 1.8f;
			cfg.color = { 255, 200, 70 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cfg);
		}

		if (m_iOverdrive >= 4)
		{
			m_iOverdrive = 0;
			Vector vecEnd;
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 1200.0f, 52.0f,
				CSNZ_ScaleDamage(55.0f, 460.0f, 950.0f), 340.0f, { 255, 185, 60 }, 24, 0.4f, &vecEnd);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xFFC846, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.19s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 4)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.25s;
			return;
		}
		m_iClip -= 4;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		if (CSNZ_FileExists("models/ef_pianogunwave_b.mdl"))
		{
			CPianoGunWave::Create(1, 2, vecSrc + gpGlobals->v_forward * 24.0f, m_pPlayer->pev->v_angle, m_pPlayer->edict(), (int)m_pPlayer->m_iTeam);
		}

		CSNZVortexConfig vCfg;
		vCfg.flRadius = 280.0f;
		vCfg.flDuration = 2.4f;
		vCfg.flTickInterval = 0.3f;
		vCfg.flTickDamage = CSNZ_ScaleDamage(28.0f, 240.0f, 520.0f);
		vCfg.flFinalDamage = CSNZ_ScaleDamage(75.0f, 650.0f, 1400.0f);
		vCfg.flPullForce = -320.0f; // outward sonic shockwave push
		vCfg.bFollowOwner = true;
		vCfg.color = { 255, 195, 75 };
		CCSNZVortexField::Create(m_pPlayer, m_pPlayer->pev->origin, vCfg);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0xFFE066, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.45s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.85s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_pianogunex, CPianoGunEX)

} // namespace sv / cl
