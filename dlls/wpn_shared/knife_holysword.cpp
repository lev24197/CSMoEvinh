/*
knife_holysword.cpp - Holy Sword Divine Order (2022/2020 CSN:Z Transcendent Melee)
Sacred knight's greatsword:
- Primary: Wide radiant greatsword slashes with strong zombie cleave & light burst.
- Secondary (<Divine Judgement>): Launches CHolySwordCannon piercing crescent wave
  (when Citrus assets exist, or CCSNZProjectile golden crescent fallback) + emits
  a sacred parry knockback aura around the wielder!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CKnifeHolySword : public LinkWeaponTemplate<CKnifeHolySword,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_KNIFE>::template type
>
{
public:
	static constexpr const char* ClassName = "knife_holysword";
	static constexpr const char* V_Model = "models/v_knife.mdl";
	static constexpr const char* P_Model = "models/p_knife.mdl";
	static constexpr const char* W_Model = "models/w_knife.mdl";
	static constexpr int MaxClip = -1;
	static constexpr InventorySlotType ItemSlot = KNIFE_SLOT;
	static constexpr const char* AnimExtension = "katana";
	static constexpr float PlayerMaxSpeed = 260.0f;

	KnockbackData KnockBack = { 500.0f, 380.0f, 320.0f, 250.0f, 0.55f };

private:
	int m_iSlashStep = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_holysword.mdl", V_Model, "models/v_dualsword.mdl");
		CSNZ_PrecacheModel("models/p_holysword.mdl", P_Model, "models/p_dualsword_a.mdl");
		CSNZ_PrecacheSound("weapons/knife_slash1.wav", "weapons/knife_slash1.wav");
		CSNZ_PrecacheSound("weapons/knife_hit1.wav", "weapons/knife_hit1.wav");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_holysword.mdl", V_Model, "models/v_dualsword.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_holysword.mdl", P_Model, "models/p_dualsword_a.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

	void PrimaryAttack() override
	{
		m_iSlashStep = (m_iSlashStep + 1) % 2;
		SendWeaponAnim(m_iSlashStep ? 6 : 7, UseDecrement() != FALSE);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		int hits = CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(82.0f, 780.0f, 1600.0f), 150.0f, 75.0f, 420.0f, 0.35f, DMG_SLASH | DMG_NEVERGIB);
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, hits > 0 ? "weapons/knife_hit1.wav" : "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM, 0, 100);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 34), 150.0f, { 255, 225, 110 }, 18, 2);
#endif

		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.38s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		SendWeaponAnim(4, UseDecrement() != FALSE);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Sacred parry & shockwave aura
		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(75.0f, 750.0f, 1500.0f), 185.0f, 520.0f, 0.6f, DMG_SLASH | DMG_NEVERGIB);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 24), 195.0f, { 255, 235, 130 }, 24, 4);

		// Launch piercing Divine Judgement wave
		if (CSNZ_FileExists("models/ef_holysword_chargecannon.mdl"))
		{
			CHolySwordCannon* pCannon = static_cast<CHolySwordCannon*>(
				CBaseEntity::Create("holysword_cannon", vecSrc + gpGlobals->v_forward * 28.0f, m_pPlayer->pev->v_angle, m_pPlayer->edict()));
			if (pCannon)
			{
				pCannon->Init(gpGlobals->v_forward * 1400.0f,
					CSNZ_ScaleDamage(80.0f, 820.0f, 1650.0f),
					CSNZ_ScaleDamage(95.0f, 1100.0f, 2200.0f));
			}
		}
		else
		{
			CSNZProjectileConfig cfg;
			cfg.flSpeed = 1450.0f;
			cfg.flDirectDamage = CSNZ_ScaleDamage(85.0f, 920.0f, 1850.0f);
			cfg.flSplashDamage = CSNZ_ScaleDamage(90.0f, 1050.0f, 2100.0f);
			cfg.flSplashRadius = 210.0f;
			cfg.flKnockback = 480.0f;
			cfg.bPiercing = true;
			cfg.flLifeTime = 1.4f;
			cfg.color = { 255, 230, 120 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc + gpGlobals->v_forward * 26.0f, gpGlobals->v_forward, cfg);
		}
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM, 0, 82);
#endif

		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.8s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.15s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2.0s;
	}

	void WeaponIdle() override
	{
		if (m_flTimeWeaponIdle > UTIL_WeaponTimeBase())
			return;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 8.0s;
		SendWeaponAnim(0, UseDecrement() != FALSE);
	}
};

LINK_ENTITY_TO_CLASS(knife_holysword, CKnifeHolySword)

} // namespace sv / cl
