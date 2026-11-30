/*
wpn_photonlauncher.cpp - Photon Launcher (2023 CSN:Z Transcendent Shotgun)
Directed-energy photon cannon:
- Primary: Rapid-fire high-impact cyan photon buckshot cone blasts.
- Secondary (<Photon Vortex>): Launches a deep-sea Kraken Photon Vortex orb that
  erupts on impact into a stunning radial vortex pulling and crushing enemies!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CPhotonLauncher : public LinkWeaponTemplate<CPhotonLauncher,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_photonlauncher";
	static constexpr WeaponIdType WeaponId = WEAPON_PHOTONLAUNCHER;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 30;
	static constexpr const auto& DefaultReloadTime = 1.9s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 245.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 120;
	};

	KnockbackData KnockBack = { 500.0f, 380.0f, 320.0f, 240.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_photonlauncher.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_photonlauncher.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_photonlauncher.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_photonlauncher.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_photonlauncher.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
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
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.22s;
			return;
		}
		--m_iClip;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(56.0f, 470.0f, 980.0f), 520.0f, 26.0f, 400.0f, 0.35f, DMG_ENERGYBEAM | DMG_NEVERGIB);

		for (int i = -1; i <= 1; ++i)
		{
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * (0.1f * i)).Normalize();
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + vecDir * 560.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 45, 200, 255 }, 14, 2, 5);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x2DC8FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.26s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.28s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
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
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 26.0f;

		CSNZProjectileConfig cfg;
		cfg.flSpeed = 1350.0f;
		cfg.flDirectDamage = CSNZ_ScaleDamage(80.0f, 840.0f, 1750.0f);
		cfg.flSplashDamage = CSNZ_ScaleDamage(75.0f, 760.0f, 1600.0f);
		cfg.flSplashRadius = 220.0f;
		cfg.flKnockback = 440.0f;
		cfg.flSlowDuration = 0.85f;
		cfg.bSpawnVortexOnHit = true;
		cfg.flVortexRadius = 260.0f;
		cfg.flVortexDuration = 3.0f;
		cfg.flVortexTickDamage = CSNZ_ScaleDamage(30.0f, 320.0f, 680.0f);
		cfg.flVortexPullForce = 290.0f;
		cfg.color = { 35, 190, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cfg);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0x23BEFF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.95s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_photonlauncher, CPhotonLauncher)

} // namespace sv / cl
