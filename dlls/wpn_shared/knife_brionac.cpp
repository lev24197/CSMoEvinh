/*
knife_brionac.cpp - Brionac / Divine Spear (2024 CSN:Z Epic Melee Weapon)
Sentient radiant spear:
- Primary (<Luminous Gust>): Wide burning spear slashes hitting enemies in a
  155-unit AoE cone and building Radiance charge.
- Secondary (<Luminous Spear>): Hurls a 2000 u/s piercing spear of light that
  explodes in a 300-unit radiant shockwave!
- Reload (R) (<Luminous Storm>): Summons a massive 500-unit radiant vortex
  tornado that pulls zombies inward, shreds them, and detonates!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CKnifeBrionac : public LinkWeaponTemplate<CKnifeBrionac,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_KNIFE>::template type
>
{
public:
	static constexpr const char* ClassName = "knife_brionac";
	static constexpr const char* V_Model = "models/v_knife.mdl";
	static constexpr const char* P_Model = "models/p_knife.mdl";
	static constexpr const char* W_Model = "models/w_knife.mdl";
	static constexpr int MaxClip = -1;
	static constexpr InventorySlotType ItemSlot = KNIFE_SLOT;
	static constexpr const char* AnimExtension = "katana";
	static constexpr float PlayerMaxSpeed = 262.0f;

	KnockbackData KnockBack = { 540.0f, 420.0f, 360.0f, 280.0f, 0.55f };

private:
	int m_iRadiance = 100;
	int m_iSwing = 0;
	time_point_t m_flLastRegen = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_divinespear.mdl", V_Model, "models/v_dualsword.mdl");
		CSNZ_PrecacheModel("models/p_divinespear.mdl", P_Model, "models/p_dualsword_a.mdl");
		CSNZ_PrecacheSound("weapons/knife_slash1.wav", "weapons/knife_slash1.wav");
		CSNZ_PrecacheSound("weapons/knife_hit1.wav", "weapons/knife_hit1.wav");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_divinespear.mdl", V_Model, "models/v_dualsword.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_divinespear.mdl", P_Model, "models/p_dualsword_a.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

	void ItemPostFrame() override
	{
		if (m_flLastRegen == invalid_time_point || gpGlobals->time >= m_flLastRegen + 0.5s)
		{
			m_flLastRegen = gpGlobals->time;
			if (m_iRadiance < 100)
				m_iRadiance = std::min(100, m_iRadiance + 5);
		}
		Base::ItemPostFrame();
	}

	void PrimaryAttack() override
	{
		m_iSwing = (m_iSwing + 1) % 2;
		SendWeaponAnim(m_iSwing ? 6 : 7, UseDecrement() != FALSE);
		m_iRadiance = std::min(100, m_iRadiance + 12);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Luminous Gust burning radiant cleave
		int hits = CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(88.0f, 920.0f, 1900.0f), 155.0f, 85.0f, 440.0f, 0.4f, DMG_SLASH | DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 32), 160.0f, { 255, 240, 120 }, 20, 3);
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, hits > 0 ? "weapons/knife_hit1.wav" : "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM, 0, 108);
#endif

		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.34s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.36s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		SendWeaponAnim(4, UseDecrement() != FALSE);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 28.0f;

		// Luminous Spear: 2000 u/s piercing ranged spear exploding in 300-unit radiant shockwave!
		CSNZProjectileConfig cfg;
		cfg.flSpeed = 2000.0f;
		cfg.flDirectDamage = CSNZ_ScaleDamage(95.0f, 1150.0f, 2400.0f);
		cfg.flSplashDamage = CSNZ_ScaleDamage(110.0f, 1300.0f, 2700.0f);
		cfg.flSplashRadius = 300.0f;
		cfg.flKnockback = 560.0f;
		cfg.flSlowDuration = 0.65f;
		cfg.bPiercing = false;
		cfg.flLifeTime = 2.0f;
		cfg.color = { 255, 242, 130 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, cfg);
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM, 0, 82);
#endif

		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.05s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2.0s;
	}

	void Reload() override
	{
		if (m_iRadiance < 60)
			return;
		m_iRadiance = 0;

#ifndef CLIENT_DLL
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 520.0f, ignore_monsters, m_pPlayer->edict(), &tr);

		// Luminous Storm: 500-radius pulling radiant tornado!
		CSNZVortexConfig storm;
		storm.flRadius = 460.0f;
		storm.flDuration = 4.2f;
		storm.flTickInterval = 0.3f;
		storm.flTickDamage = CSNZ_ScaleDamage(42.0f, 480.0f, 1050.0f);
		storm.flFinalDamage = CSNZ_ScaleDamage(135.0f, 1850.0f, 3800.0f);
		storm.flPullForce = 460.0f; // strong inward vortex pull
		storm.flSlowDuration = 0.6f;
		storm.bSkyPillars = true;
		storm.color = { 255, 245, 145 };
		CCSNZVortexField::Create(m_pPlayer, tr.vecEndPos, storm);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Brionac] LUMINOUS STORM UNLEASHED!");
#endif

		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.8s;
	}

	void WeaponIdle() override
	{
		if (m_flTimeWeaponIdle > UTIL_WeaponTimeBase())
			return;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 8.0s;
		SendWeaponAnim(0, UseDecrement() != FALSE);
	}
};

LINK_ENTITY_TO_CLASS(knife_brionac, CKnifeBrionac)

} // namespace sv / cl
