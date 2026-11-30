/*
wpn_pianogun.cpp - Psychic Harmonium (2020 CSN:Z Transcendent Weapon)
Sonic energy cannon: Primary launches piercing sonic note waves, Secondary emits
wide knockback sonic pulses, and chained combos trigger harmonic overdrive waves.
Automatically uses native CPianoGunWave when Citrus models are installed, or
seamless CCSNZProjectile/ring VFX fallback on stock assets.
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CPianoGun : public LinkWeaponTemplate<CPianoGun,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AK47>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_pianogun";
	static constexpr WeaponIdType WeaponId = WEAPON_PIANOGUN;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 45;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 240.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 180;
	};

	KnockbackData KnockBack = { 420.0f, 320.0f, 260.0f, 220.0f, 0.35f };

private:
	int m_iComboCharge = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_pianogun.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_pianogun.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_pianogun.mdl", W_Model);
		CSNZ_PrecacheSound("weapons/pianogun-1.wav", "weapons/m4a1_unsil-1.wav");
		CSNZ_PrecacheSound("weapons/pianogun-2.wav", "weapons/awp1.wav");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_pianogun.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_pianogun.mdl", P_Model);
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
		++m_iComboCharge;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle + m_pPlayer->pev->punchangle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 20.0f;

		if (CSNZ_FileExists("models/ef_pianogunwave_a.mdl"))
		{
			CPianoGunWave::Create(0, 0, vecSrc, m_pPlayer->pev->v_angle, m_pPlayer->edict(), (int)m_pPlayer->m_iTeam);
		}
		else
		{
			CSNZProjectileConfig cfg;
			cfg.flSpeed = 1350.0f;
			cfg.flDirectDamage = CSNZ_ScaleDamage(34.0f, 240.0f, 480.0f);
			cfg.flSplashDamage = CSNZ_ScaleDamage(26.0f, 180.0f, 360.0f);
			cfg.flSplashRadius = 135.0f;
			cfg.flKnockback = 260.0f;
			cfg.bPiercing = true;
			cfg.flLifeTime = 1.6f;
			cfg.color = { 170, 90, 255 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cfg);
		}

		// Every 5th sonic shot triggers a radial Harmonic Resonance pulse
		if (m_iComboCharge >= 5)
		{
			m_iComboCharge = 0;
			CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
				CSNZ_ScaleDamage(45.0f, 380.0f, 760.0f), 220.0f, 380.0f, 0.4f);
			CSNZ_DrawRing(m_pPlayer->pev->origin, 220.0f, { 255, 130, 230 }, 24, 4);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xAA5AFF, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.22s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.22s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 3)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.25s;
			return;
		}
		m_iClip -= 3;
		m_iComboCharge += 2;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		if (CSNZ_FileExists("models/ef_pianogunwave_c.mdl"))
		{
			CPianoGunWave::Create(0, 1, vecSrc + gpGlobals->v_forward * 24.0f, m_pPlayer->pev->v_angle, m_pPlayer->edict(), (int)m_pPlayer->m_iTeam);
		}
		else
		{
			CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
				CSNZ_ScaleDamage(65.0f, 520.0f, 1100.0f), 280.0f, 480.0f, 0.6f, DMG_SONIC | DMG_NEVERGIB);
			CSNZ_DrawRing(m_pPlayer->pev->origin, 280.0f, { 120, 210, 255 }, 28, 5);
			CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 230.0f, { 255, 110, 220 }, 20, 4);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0x78D2FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.75s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_pianogun, CPianoGun)

} // namespace sv / cl
