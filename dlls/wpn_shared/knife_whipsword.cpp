/*
knife_whipsword.cpp - Whip Sword (2022 CSN:Z Transcendent Melee Weapon)
Segmented crimson chain-blade:
- Primary: Long-range whip-blade lash reaching 175 units ahead, cleaving enemies
  along the arc with glowing crimson trails.
- Secondary (<Whip Tornado>): 360-degree high-speed chain sweep striking all
  surrounding zombies for massive knockback and multi-hit damage.
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CKnifeWhipSword : public LinkWeaponTemplate<CKnifeWhipSword,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_KNIFE>::template type
>
{
public:
	static constexpr const char* ClassName = "knife_whipsword";
	static constexpr const char* V_Model = "models/v_knife.mdl";
	static constexpr const char* P_Model = "models/p_knife.mdl";
	static constexpr const char* W_Model = "models/w_knife.mdl";
	static constexpr int MaxClip = -1;
	static constexpr InventorySlotType ItemSlot = KNIFE_SLOT;
	static constexpr const char* AnimExtension = "katana";
	static constexpr float PlayerMaxSpeed = 260.0f;

	KnockbackData KnockBack = { 520.0f, 400.0f, 340.0f, 260.0f, 0.55f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_whipsword.mdl", V_Model, "models/v_katana.mdl");
		CSNZ_PrecacheModel("models/p_whipsword.mdl", P_Model, "models/p_katana.mdl");
		CSNZ_PrecacheSound("weapons/knife_slash1.wav", "weapons/knife_slash1.wav");
		CSNZ_PrecacheSound("weapons/knife_hit1.wav", "weapons/knife_hit1.wav");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_whipsword.mdl", V_Model, "models/v_katana.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_whipsword.mdl", P_Model, "models/p_katana.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

	void PrimaryAttack() override
	{
		SendWeaponAnim(6, UseDecrement() != FALSE);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Long-range 175-unit whip lash
		int hits = CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(74.0f, 720.0f, 1480.0f), 175.0f, 55.0f, 390.0f, 0.35f, DMG_SLASH | DMG_NEVERGIB);

		Vector vecTip = vecSrc + gpGlobals->v_forward * 175.0f;
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_right * 14.0f, vecTip, { 255, 45, 75 }, 16, 2, 16);
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, hits > 0 ? "weapons/knife_hit1.wav" : "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM, 0, 112);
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
		// 360-degree Whip Tornado sweep
		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(110.0f, 1180.0f, 2400.0f), 230.0f, 580.0f, 0.7f, DMG_SLASH | DMG_NEVERGIB);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 26), 230.0f, { 255, 35, 65 }, 26, 4);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 44), 190.0f, { 255, 110, 140 }, 18, 3);
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM, 0, 88);
#endif

		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.95s;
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

LINK_ENTITY_TO_CLASS(knife_whipsword, CKnifeWhipSword)

} // namespace sv / cl
