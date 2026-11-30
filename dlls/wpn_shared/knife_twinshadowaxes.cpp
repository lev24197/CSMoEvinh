/*
knife_twinshadowaxes.cpp - Twin Shadow Axes (2021 CSN:Z Epic Melee Weapon)
Dual spectral battle-axes:
- Primary: Fast alternating wide 160-degree shadow cleave slashes.
- Secondary: Shadow Whirlwind — 360-degree cleave around the player pushing all
  zombies back AND hurling a piercing spectral shadow axe wave forward!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CKnifeTwinShadowAxes : public LinkWeaponTemplate<CKnifeTwinShadowAxes,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_KNIFE>::template type
>
{
public:
	static constexpr const char* ClassName = "knife_twinshadowaxes";
	static constexpr const char* V_Model = "models/v_knife.mdl";
	static constexpr const char* P_Model = "models/p_knife.mdl";
	static constexpr const char* W_Model = "models/w_knife.mdl";
	static constexpr int MaxClip = -1;
	static constexpr InventorySlotType ItemSlot = KNIFE_SLOT;
	static constexpr const char* AnimExtension = "knife";
	static constexpr float PlayerMaxSpeed = 260.0f;

	KnockbackData KnockBack = { 480.0f, 380.0f, 320.0f, 260.0f, 0.55f };

private:
	int m_iCombo = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_twinshadowaxes.mdl", V_Model, "models/v_dualsword.mdl");
		CSNZ_PrecacheModel("models/p_twinshadowaxes.mdl", P_Model, "models/p_dualsword_a.mdl");
		CSNZ_PrecacheSound("weapons/knife_slash1.wav", "weapons/knife_slash1.wav");
		CSNZ_PrecacheSound("weapons/knife_hit1.wav", "weapons/knife_hit1.wav");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_twinshadowaxes.mdl", V_Model, "models/v_dualsword.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_twinshadowaxes.mdl", P_Model, "models/p_dualsword_a.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

	void PrimaryAttack() override
	{
		m_iCombo = (m_iCombo + 1) % 2;
		SendWeaponAnim(m_iCombo ? 6 : 7, UseDecrement() != FALSE);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		int hits = CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(78.0f, 680.0f, 1350.0f), 135.0f, 80.0f, 380.0f, 0.3f, DMG_SLASH | DMG_NEVERGIB);
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, hits > 0 ? "weapons/knife_hit1.wav" : "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM, 0, 105);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 32), 135.0f, { 165, 55, 255 }, 16, 2);
#endif

		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.32s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.35s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		SendWeaponAnim(4, UseDecrement() != FALSE);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// 360-degree Shadow Whirlwind cleave
		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(115.0f, 1250.0f, 2500.0f), 210.0f, 540.0f, 0.65f, DMG_SLASH | DMG_NEVERGIB);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 210.0f, { 180, 50, 255 }, 26, 4);

		// Launch spinning spectral shadow axe wave forward
		CSNZProjectileConfig cfg;
		cfg.flSpeed = 1350.0f;
		cfg.flDirectDamage = CSNZ_ScaleDamage(85.0f, 920.0f, 1850.0f);
		cfg.flSplashDamage = CSNZ_ScaleDamage(65.0f, 620.0f, 1250.0f);
		cfg.flSplashRadius = 155.0f;
		cfg.flKnockback = 420.0f;
		cfg.bPiercing = true;
		cfg.flLifeTime = 1.4f;
		cfg.color = { 185, 65, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc + gpGlobals->v_forward * 24.0f, gpGlobals->v_forward, cfg);
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM, 0, 80);
#endif

		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.75s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.1s;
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

LINK_ENTITY_TO_CLASS(knife_twinshadowaxes, CKnifeTwinShadowAxes)

} // namespace sv / cl
