/*
wpn_frostviper.cpp - Frost Viper (2025 New Year CSN:Z Epic Weapon)
Arctic-serpent super-weapon:
- Primary: Zombie auto-aim energy bursts dealing cone AoE behind the target hit,
  with probability to tag [Frost Coil] (next attack consumes coil for massive
  bonus damage + special energy recovery).
- Secondary (<Frost Sphere> / <Frost Ray>): Uses special energy (auto-regenerating):
  - At 10..49% energy: fires [Frost Sphere] orb with heavy slow/stiffness.
  - At >=50% energy: fires [Frost Ray] piercing cryo beam + frost spike blast.
  - Consuming special energy always activates [Frost Barrier] for 5 seconds
    (persists even after switching weapons!).
- Passive (<Frost Armor>): On fatal damage when charged, blocks the blow, deals
  area frost damage, and knocks back surrounding zombies!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CFrostViper : public LinkWeaponTemplate<CFrostViper,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AWP>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_frostviper";
	static constexpr WeaponIdType WeaponId = WEAPON_FROSTVIPER;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 45;
	static constexpr const auto& DefaultReloadTime = 1.85s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 225;
	};

	KnockbackData KnockBack = { 480.0f, 380.0f, 320.0f, 250.0f, 0.3f };

private:
	int m_iSpecialEnergy = 60; // 0..100%
	int m_iArmorHits = 10;
	bool m_bCoilMarked = false;
	time_point_t m_flLastEnergyTick = invalid_time_point;
	time_point_t m_flArmorCooldown = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_frostviper.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_frostviper.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_frostviper.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_frostviper.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_frostviper.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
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
		m_flArmorCooldown = gpGlobals->time + 30.0s;

		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(105.0f, 1300.0f, 2600.0f), 320.0f, 680.0f, 1.5f, DMG_FREEZE | DMG_NEVERGIB);
		CSNZ_DrawBurst(m_pPlayer->pev->origin, { 110, 225, 255 }, 320.0f, true);
		m_pPlayer->pev->health = std::max(m_pPlayer->pev->health, 80.0f);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Frost Viper] FROST ARMOR BLOCKED FATAL ATTACK!");
		return true;
	}
#endif

	void ItemPostFrame() override
	{
		if (m_flLastEnergyTick == invalid_time_point || gpGlobals->time >= m_flLastEnergyTick + 0.45s)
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

		// Auto-aim assist in Zombie / general combat
		CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 1250.0f, 15.0f);
		if (pAuto)
			vecDir = (pAuto->BodyTarget(vecSrc) - vecSrc).Normalize();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2500.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 120, 230, 255 }, 16, 2, 5);
		CSNZ_DrawBurst(tr.vecEndPos, { 145, 240, 255 }, 135.0f, false);

		// Primary hit + AoE cone behind target hit
		float flBaseDmg = CSNZ_ScaleDamage(44.0f, 430.0f, 890.0f);
		int hits = CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer, flBaseDmg, 110.0f, 240.0f, 0.45f, DMG_FREEZE | DMG_NEVERGIB);
		hits += CSNZ_ConeDamage(tr.vecEndPos, vecDir, this, m_pPlayer, flBaseDmg * 0.85f, 220.0f, 42.0f, 220.0f, 0.45f, DMG_FREEZE | DMG_NEVERGIB);

		if (hits > 0)
		{
			m_iArmorHits = std::min(30, m_iArmorHits + hits);
			if (m_bCoilMarked)
			{
				// Consume [Frost Coil] for bonus frost burst + energy recovery
				m_bCoilMarked = false;
				m_iSpecialEnergy = std::min(100, m_iSpecialEnergy + 14);
				CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
					CSNZ_ScaleDamage(52.0f, 540.0f, 1150.0f), 170.0f, 320.0f, 0.8f, DMG_FREEZE | DMG_NEVERGIB);
				CSNZ_DrawRing(tr.vecEndPos, 170.0f, { 190, 248, 255 }, 22, 3);
			}
			else if (RANDOM_LONG(0, 100) < 45)
			{
				m_bCoilMarked = true;
			}
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0x78E6FF, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.16s;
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

		// Activate [Frost Barrier] around owner for 5s (persists on weapon switch!)
		CSNZVortexConfig barrier;
		barrier.flRadius = 230.0f;
		barrier.flDuration = 5.0f;
		barrier.flTickInterval = 0.4f;
		barrier.flTickDamage = CSNZ_ScaleDamage(26.0f, 310.0f, 650.0f);
		barrier.flFinalDamage = CSNZ_ScaleDamage(55.0f, 620.0f, 1300.0f);
		barrier.flPullForce = -420.0f;
		barrier.flSlowDuration = 0.9f;
		barrier.bFollowOwner = true;
		barrier.color = { 120, 235, 255 };
		CCSNZVortexField::Create(m_pPlayer, m_pPlayer->pev->origin, barrier);

		if (m_iSpecialEnergy >= 50)
		{
			// [Frost Ray]: Consumes 50% special energy for massive piercing arctic ray + frost spike
			m_iSpecialEnergy -= 50;
			Vector vecEnd;
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2200.0f, 72.0f,
				CSNZ_ScaleDamage(125.0f, 1750.0f, 3700.0f), 580.0f, { 130, 240, 255 }, 38, 1.4f, &vecEnd);
			CSNZ_AreaDamage(vecEnd, this, m_pPlayer,
				CSNZ_ScaleDamage(85.0f, 950.0f, 2000.0f), 240.0f, 480.0f, 1.4f, DMG_FREEZE | DMG_NEVERGIB);
		}
		else
		{
			// [Frost Sphere]: Consumes 10% special energy to launch freezing orb
			m_iSpecialEnergy -= 10;
			CSNZProjectileConfig cfg;
			cfg.flSpeed = 1450.0f;
			cfg.flDirectDamage = CSNZ_ScaleDamage(75.0f, 820.0f, 1700.0f);
			cfg.flSplashDamage = CSNZ_ScaleDamage(70.0f, 760.0f, 1550.0f);
			cfg.flSplashRadius = 210.0f;
			cfg.flKnockback = 420.0f;
			cfg.flSlowDuration = 1.25f;
			cfg.color = { 115, 235, 255 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc + gpGlobals->v_forward * 24.0f, gpGlobals->v_forward, cfg);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0x82F0FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.85s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_frostviper, CFrostViper)

} // namespace sv / cl
