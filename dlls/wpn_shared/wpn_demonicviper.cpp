/*
wpn_demonicviper.cpp - Demonic Viper (September 2026 CSN:Z Epic Weapon!)
Latest 2026 crimson demonic serpent Epic weapon:
- Primary: Zombie auto-aim spirit-spell bursts dealing rear-cone AoE behind hit
  enemies + tagging [Demon Coil] (next hit consumes coil for extra burst + energy).
- Secondary (<Demon Sphere> / <Demon Ray>): Uses special energy (auto-charging):
  - 10..29% energy: fires [Demon Sphere] crimson orb with heavy flinch.
  - >=30% energy: fires [Demon Ray] piercing crimson beam leaving a [Spirit Wedge]
    detonating field!
  - Always activates [Demon Barrier] around the wielder for 4.5s (persists on switch!).
- Passive (<Demon Armor>): Blocks fatal zombie attack, detonates crimson blast,
  and pushes zombies far back!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CDemonicViper : public LinkWeaponTemplate<CDemonicViper,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AWP>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_demonicviper";
	static constexpr WeaponIdType WeaponId = WEAPON_DEMONICVIPER;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 45;
	static constexpr const auto& DefaultReloadTime = 1.8s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 252.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 225;
	};

	KnockbackData KnockBack = { 500.0f, 400.0f, 340.0f, 260.0f, 0.3f };

private:
	int m_iSpecialEnergy = 60;
	int m_iArmorHits = 10;
	bool m_bDemonCoil = false;
	time_point_t m_flLastEnergyTick = invalid_time_point;
	time_point_t m_flArmorCooldown = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_demonicviper.mdl", V_Model, "models/v_frostviper.mdl");
		CSNZ_PrecacheModel("models/p_demonicviper.mdl", P_Model, "models/p_frostviper.mdl");
		CSNZ_PrecacheModel("models/w_demonicviper.mdl", W_Model, "models/w_frostviper.mdl");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_demonicviper.mdl", V_Model, "models/v_frostviper.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_demonicviper.mdl", P_Model, "models/p_frostviper.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556natobox", 100 }; }

	bool OnOwnerFatalDamage(entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage) override
	{
		if (!m_pPlayer || m_iArmorHits < 10)
			return false;
		if (m_flArmorCooldown != invalid_time_point && gpGlobals->time < m_flArmorCooldown)
			return false;

		m_iArmorHits = 0;
		m_flArmorCooldown = gpGlobals->time + 28.0s;

		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(115.0f, 1450.0f, 2900.0f), 340.0f, 720.0f, 1.3f, DMG_BLAST | DMG_NEVERGIB);
		CSNZ_DrawBurst(m_pPlayer->pev->origin, { 255, 35, 65 }, 340.0f, true);
		m_pPlayer->pev->health = std::max(m_pPlayer->pev->health, 85.0f);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Demonic Viper] DEMON ARMOR BLOCKED FATAL ATTACK!");
		return true;
	}
#endif

	void ItemPostFrame() override
	{
		if (m_flLastEnergyTick == invalid_time_point || gpGlobals->time >= m_flLastEnergyTick + 0.4s)
		{
			m_flLastEnergyTick = gpGlobals->time;
			if (m_iSpecialEnergy < 100)
				m_iSpecialEnergy = std::min(100, m_iSpecialEnergy + 4);
		}
		Base::ItemPostFrame();
	}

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

		CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 1300.0f, 16.0f);
		if (pAuto)
			vecDir = (pAuto->BodyTarget(vecSrc) - vecSrc).Normalize();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2500.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 255, 35, 65 }, 16, 2, 7);
		CSNZ_DrawBurst(tr.vecEndPos, { 255, 50, 80 }, 140.0f, false);

		float flBaseDmg = CSNZ_ScaleDamage(46.0f, 470.0f, 960.0f);
		int hits = CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer, flBaseDmg, 115.0f, 260.0f, 0.4f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		hits += CSNZ_ConeDamage(tr.vecEndPos, vecDir, this, m_pPlayer, flBaseDmg * 0.9f, 230.0f, 45.0f, 240.0f, 0.4f, DMG_ENERGYBEAM | DMG_NEVERGIB);

		if (hits > 0)
		{
			m_iArmorHits = std::min(30, m_iArmorHits + hits);
			if (m_bDemonCoil)
			{
				m_bDemonCoil = false;
				m_iSpecialEnergy = std::min(100, m_iSpecialEnergy + 15);
				CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
					CSNZ_ScaleDamage(58.0f, 620.0f, 1300.0f), 185.0f, 360.0f, 0.7f, DMG_BLAST | DMG_NEVERGIB);
				CSNZ_DrawRing(tr.vecEndPos, 185.0f, { 255, 60, 95 }, 24, 3);
			}
			else if (RANDOM_LONG(0, 100) < 50)
			{
				m_bDemonCoil = true;
			}
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xFF2341, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.155s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iSpecialEnergy < 10)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.25s;
			return;
		}

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Activate [Demon Barrier] for 4.5s (persists on weapon switch!)
		CSNZVortexConfig barrier;
		barrier.flRadius = 240.0f;
		barrier.flDuration = 4.5f;
		barrier.flTickInterval = 0.38f;
		barrier.flTickDamage = CSNZ_ScaleDamage(28.0f, 340.0f, 720.0f);
		barrier.flFinalDamage = CSNZ_ScaleDamage(60.0f, 700.0f, 1450.0f);
		barrier.flPullForce = -450.0f;
		barrier.flSlowDuration = 0.75f;
		barrier.bFollowOwner = true;
		barrier.color = { 255, 35, 65 };
		CCSNZVortexField::Create(m_pPlayer, m_pPlayer->pev->origin, barrier);

		if (m_iSpecialEnergy >= 30)
		{
			// [Demon Ray]: Consumes 30% special energy for crimson beam + Spirit Wedge field!
			m_iSpecialEnergy -= 30;
			Vector vecEnd;
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2300.0f, 75.0f,
				CSNZ_ScaleDamage(130.0f, 1850.0f, 3900.0f), 600.0f, { 255, 25, 55 }, 38, 1.0f, &vecEnd);

			// Leave a pulsing [Spirit Wedge] explosion zone at impact
			CSNZVortexConfig wedge;
			wedge.flRadius = 210.0f;
			wedge.flDuration = 2.4f;
			wedge.flTickInterval = 0.4f;
			wedge.flTickDamage = CSNZ_ScaleDamage(32.0f, 360.0f, 760.0f);
			wedge.flFinalDamage = CSNZ_ScaleDamage(95.0f, 1150.0f, 2400.0f);
			wedge.flPullForce = 180.0f;
			wedge.color = { 255, 45, 75 };
			CCSNZVortexField::Create(m_pPlayer, vecEnd, wedge);
		}
		else
		{
			// [Demon Sphere]: Consumes 10% energy to launch crimson Spirit Orb
			m_iSpecialEnergy -= 10;
			CSNZProjectileConfig cfg;
			cfg.flSpeed = 1500.0f;
			cfg.flDirectDamage = CSNZ_ScaleDamage(80.0f, 890.0f, 1850.0f);
			cfg.flSplashDamage = CSNZ_ScaleDamage(75.0f, 820.0f, 1700.0f);
			cfg.flSplashRadius = 220.0f;
			cfg.flKnockback = 460.0f;
			cfg.flSlowDuration = 1.0f;
			cfg.color = { 255, 35, 70 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc + gpGlobals->v_forward * 24.0f, gpGlobals->v_forward, cfg);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0xFF1937, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.8s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_demonicviper, CDemonicViper)

} // namespace sv / cl
