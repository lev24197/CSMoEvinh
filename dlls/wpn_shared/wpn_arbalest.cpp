/*
wpn_arbalest.cpp - Space Arbalest (2023 New Year CSN:Z Epic Weapon)
Kronos cosmic crossbow:
- Primary: Fires starlight energy bolts dealing splash AoE damage & charging
  Cosmic Energy.
- Secondary (<Astral Wave> + <Cosmic Black Hole>): Unleashes an omnidirectional
  Astral Wave knocking back surrounding enemies AND launches a Cosmic Black Hole
  vortex that pulls zombies in before exploding in a supernova!
- Passive (<Astral Aegis>): On fatal damage when charged, blocks the blow,
  clears movement slow, and triggers an emergency Astral Wave!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CArbalest : public LinkWeaponTemplate<CArbalest,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AK47>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_arbalest";
	static constexpr WeaponIdType WeaponId = WEAPON_ARBALEST;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 50;
	static constexpr const auto& DefaultReloadTime = 1.9s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 248.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 250;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 300.0f, 240.0f, 0.3f };

private:
	int m_iCosmicHits = 8;
	time_point_t m_flAegisCooldown = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_arbalest.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_arbalest.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_arbalest.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_arbalest.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_arbalest.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556natobox", 100 }; }

	bool OnOwnerFatalDamage(entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage) override
	{
		if (!m_pPlayer || m_iCosmicHits < 8)
			return false;
		if (m_flAegisCooldown != invalid_time_point && gpGlobals->time < m_flAegisCooldown)
			return false;

		m_iCosmicHits = 0;
		m_flAegisCooldown = gpGlobals->time + 30.0s;

		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(95.0f, 1150.0f, 2300.0f), 320.0f, 650.0f, 1.0f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 24), 320.0f, { 110, 150, 255 }, 28, 5);
		CSNZ_DrawBurst(m_pPlayer->pev->origin, { 160, 195, 255 }, 260.0f, true);
		m_pPlayer->pev->health = std::max(m_pPlayer->pev->health, 75.0f);
		m_pPlayer->pev->maxspeed = PlayerMaxSpeed;
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Space Arbalest] ASTRAL WAVE AEGIS TRIGGERED!");
		return true;
	}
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

		CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 1200.0f, 14.0f);
		if (pAuto)
			vecDir = (pAuto->BodyTarget(vecSrc) - vecSrc).Normalize();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2400.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 125, 165, 255 }, 16, 2, 6);
		CSNZ_DrawBurst(tr.vecEndPos, { 140, 180, 255 }, 140.0f, false);

		int hits = CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(42.0f, 390.0f, 820.0f), 145.0f, 260.0f, 0.3f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		if (hits > 0)
			m_iCosmicHits = std::min(30, m_iCosmicHits + hits);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0x7DA5FF, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.15s;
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
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 26.0f;

		// Astral Wave around player
		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(65.0f, 650.0f, 1350.0f), 260.0f, 480.0f, 0.6f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 20), 260.0f, { 120, 175, 255 }, 26, 4);

		// Cosmic Black Hole projectile
		CSNZProjectileConfig cfg;
		cfg.flSpeed = 1200.0f;
		cfg.flDirectDamage = CSNZ_ScaleDamage(80.0f, 920.0f, 1950.0f);
		cfg.flSplashDamage = CSNZ_ScaleDamage(70.0f, 750.0f, 1600.0f);
		cfg.flSplashRadius = 210.0f;
		cfg.flKnockback = 240.0f;
		cfg.flSlowDuration = 0.8f;
		cfg.bSpawnVortexOnHit = true;
		cfg.flVortexRadius = 330.0f;
		cfg.flVortexDuration = 3.8f;
		cfg.flVortexTickDamage = CSNZ_ScaleDamage(34.0f, 380.0f, 820.0f);
		cfg.flVortexPullForce = 380.0f;
		cfg.color = { 105, 140, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cfg);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0x698CFF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.1s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_arbalest, CArbalest)

} // namespace sv / cl
