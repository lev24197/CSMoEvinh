/*
wpn_sylphid.cpp - Sylphid (2024 CSN:Z Transcendent Weapon)
Air-elemental spirit weapon:
- Primary: Fires auto-aim-assisted Wind Spirit bolts dealing AoE gust bursts.
- Secondary (<Tempest Spirit>): Summons orbiting air-spirit blades around the
  wielder (persists even on weapon switch!) that slice & repel zombies while
  launching a piercing gale vortex forward!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CSylphid : public LinkWeaponTemplate<CSylphid,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_P90>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_sylphid";
	static constexpr WeaponIdType WeaponId = WEAPON_SYLPHID;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 55;
	static constexpr const auto& DefaultReloadTime = 1.75s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 262.0f; // agile air-spirit movement!
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 220;
	};

	KnockbackData KnockBack = { 480.0f, 380.0f, 320.0f, 250.0f, 0.3f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_sylphid.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_sylphid.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_sylphid.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_sylphid.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_sylphid.mdl", P_Model);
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

		CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 1050.0f, 16.0f);
		if (pAuto)
			vecDir = (pAuto->BodyTarget(vecSrc) - vecSrc).Normalize();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2200.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 150, 255, 235 }, 14, 2, 10);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(38.0f, 350.0f, 720.0f), 130.0f, 280.0f, 0.35f, DMG_ENERGYBEAM | DMG_NEVERGIB);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0x96FFEB, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.13s;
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
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;

		// Summon orbiting Wind Spirit guardian around player (lasts 5s even after weapon switch)
		CSNZVortexConfig windGuard;
		windGuard.flRadius = 240.0f;
		windGuard.flDuration = 5.0f;
		windGuard.flTickInterval = 0.3f;
		windGuard.flTickDamage = CSNZ_ScaleDamage(26.0f, 290.0f, 620.0f);
		windGuard.flFinalDamage = CSNZ_ScaleDamage(65.0f, 720.0f, 1500.0f);
		windGuard.flPullForce = -420.0f; // pushes zombies away!
		windGuard.flSlowDuration = 0.5f;
		windGuard.bFollowOwner = true;
		windGuard.color = { 145, 255, 235 };
		CCSNZVortexField::Create(m_pPlayer, m_pPlayer->pev->origin, windGuard);

		// Also fire a piercing Tempest Gale wave forward
		CSNZProjectileConfig gale;
		gale.flSpeed = 1650.0f;
		gale.flDirectDamage = CSNZ_ScaleDamage(70.0f, 760.0f, 1600.0f);
		gale.flSplashDamage = CSNZ_ScaleDamage(60.0f, 620.0f, 1300.0f);
		gale.flSplashRadius = 180.0f;
		gale.flKnockback = 480.0f;
		gale.bPiercing = true;
		gale.flLifeTime = 1.6f;
		gale.color = { 160, 255, 240 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, gale);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0xA0FFF0, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.1s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_sylphid, CSylphid)

} // namespace sv / cl
