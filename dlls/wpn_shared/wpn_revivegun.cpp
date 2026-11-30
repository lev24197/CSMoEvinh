/*
wpn_revivegun.cpp - Quantum Horizon (2021 CSN:Z Epic Weapon)
Sealed quantum super-technology:
- Primary: Quantum pulse shots triggering Quantum Explosions on impact.
- Secondary (<Quantum Disruptor>): Simultaneously locks onto up to 5 enemies
  within 900 units and strikes them with homing quantum lightning beams.
- Passive (<Quantum Dive>): Charges via combat hits; on fatal damage, blocks death,
  blasts surrounding zombies back, restores health/armor, and teleports the wielder
  to a safe spawn/clear spot!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CReviveGun : public LinkWeaponTemplate<CReviveGun,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AK47>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_revivegun";
	static constexpr WeaponIdType WeaponId = WEAPON_REVIVEGUN;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 60;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 245.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 250;
	};

	KnockbackData KnockBack = { 420.0f, 320.0f, 260.0f, 200.0f, 0.3f };

private:
	int m_iHitCharge = 10; // Starts partially charged for responsive play
	time_point_t m_flDiveCooldown = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_revivegun.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_revivegun.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_revivegun.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_revivegun.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_revivegun.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.75s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556natobox", 100 }; }

	bool OnOwnerFatalDamage(entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage) override
	{
		if (!m_pPlayer || m_iHitCharge < 8)
			return false;
		if (m_flDiveCooldown != invalid_time_point && gpGlobals->time < m_flDiveCooldown)
			return false;

		m_iHitCharge = 0;
		m_flDiveCooldown = gpGlobals->time + 35.0s;

		Vector vecOldOrigin = m_pPlayer->pev->origin;
		CSNZ_AreaDamage(vecOldOrigin, this, m_pPlayer,
			CSNZ_ScaleDamage(90.0f, 950.0f, 1800.0f), 320.0f, 620.0f, 1.0f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawBurst(vecOldOrigin, { 80, 235, 255 }, 320.0f, true);

		// Teleport to a safe spawn point (Quantum Dive)
		edict_t* pSpot = FIND_ENTITY_BY_CLASSNAME(nullptr, "info_player_start");
		if (FNullEnt(pSpot))
			pSpot = FIND_ENTITY_BY_CLASSNAME(nullptr, "info_player_deathmatch");
		if (!FNullEnt(pSpot))
		{
			UTIL_SetOrigin(m_pPlayer->pev, pSpot->v.origin + Vector(0, 0, 8));
			m_pPlayer->pev->velocity = g_vecZero;
			CSNZ_DrawRing(m_pPlayer->pev->origin, 180.0f, { 110, 250, 255 }, 26, 5);
		}

		m_pPlayer->pev->health = std::max(m_pPlayer->pev->health, 80.0f);
		m_pPlayer->pev->armorvalue = std::max(m_pPlayer->pev->armorvalue, 50.0f);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Quantum Horizon] QUANTUM DIVE ACTIVATED!");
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

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2400.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 70, 225, 255 }, 16, 2, 6);
		CSNZ_DrawBurst(tr.vecEndPos, { 90, 240, 255 }, 135.0f, false);

		int hits = CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(38.0f, 340.0f, 700.0f), 145.0f, 250.0f, 0.3f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		if (hits > 0)
			m_iHitCharge = std::min(30, m_iHitCharge + hits);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0x46E1FF, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.16s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 4)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 4;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		Vector vecMuzzle = vecSrc + gpGlobals->v_forward * 22.0f;

		// Quantum Disruptor: multi-lock up to 5 targets within 900 units
		int iLocked = 0;
		CBaseEntity* pEnt = nullptr;
		const float flDmg = CSNZ_ScaleDamage(72.0f, 820.0f, 1750.0f);

		while ((pEnt = UTIL_FindEntityInSphere(pEnt, vecSrc, 900.0f)) != nullptr && iLocked < 5)
		{
			if (!CSNZ_IsValidEnemy(m_pPlayer, pEnt))
				continue;
			Vector vecSpot = pEnt->BodyTarget(vecSrc);
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSpot, ignore_monsters, m_pPlayer->edict(), &tr);
			if (tr.flFraction < 0.9f)
				continue;

			CSNZ_DrawBeam(vecMuzzle, vecSpot, { 110, 245, 255 }, 22, 4, 18);
			CSNZ_DrawBurst(vecSpot, { 95, 235, 255 }, 165.0f, true);
			CSNZ_AreaDamage(vecSpot, this, m_pPlayer, flDmg, 165.0f, 380.0f, 0.55f, DMG_ENERGYBEAM | DMG_NEVERGIB);
			++iLocked;
			m_iHitCharge = std::min(30, m_iHitCharge + 2);
		}

		// If no targets in lock range, fire a homing quantum orb forward
		if (iLocked == 0)
		{
			CSNZProjectileConfig cfg;
			cfg.flSpeed = 1450.0f;
			cfg.flDirectDamage = flDmg;
			cfg.flSplashDamage = flDmg * 0.75f;
			cfg.flSplashRadius = 180.0f;
			cfg.flKnockback = 360.0f;
			cfg.flHomingRadius = 600.0f;
			cfg.color = { 90, 235, 255 };
			CCSNZProjectile::Create(m_pPlayer, vecMuzzle, gpGlobals->v_forward, cfg);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0x6EF5FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.8s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_revivegun, CReviveGun)

} // namespace sv / cl
