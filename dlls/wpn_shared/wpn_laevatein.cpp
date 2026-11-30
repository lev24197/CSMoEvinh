/*
wpn_laevatein.cpp - FN57 Laevatein (2021 CSN:Z Transcendent Pistol)
Fiery Norse-forged automatic sidearm:
- Primary: Rapid-fire flaming plasma bolts with fiery micro-splash on impact.
- Secondary (<Flame Eruption>): Consumes 5 rounds to fire a piercing incandescent
  flame lance leaving a blazing knockback shockwave.
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CLaevatein : public LinkWeaponTemplate<CLaevatein,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_FIVESEVEN>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_laevatein";
	static constexpr WeaponIdType WeaponId = WEAPON_LAEVATEIN;
	static constexpr const char* V_Model = "models/v_deagle.mdl";
	static constexpr const char* P_Model = "models/p_deagle.mdl";
	static constexpr const char* W_Model = "models/w_deagle.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "onehanded";
	static constexpr int MaxClip = 30;
	static constexpr const auto& DefaultReloadTime = 1.65s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 255.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "57mm";
		static constexpr int iMaxAmmo1 = 150;
	};

	KnockbackData KnockBack = { 360.0f, 280.0f, 240.0f, 180.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_laevatein.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_laevatein.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_laevatein.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_laevatein.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_laevatein.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_57mm", 50 }; }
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
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2200.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 16.0f, tr.vecEndPos, { 255, 110, 35 }, 12, 2, 4);
		CSNZ_DrawDLight(tr.vecEndPos, { 255, 95, 25 }, 18, 2);

		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(32.0f, 240.0f, 490.0f), 95.0f, 220.0f, 0.2f, DMG_BURN | DMG_NEVERGIB);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF6E23, 2, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.13s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.18s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 5)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.25s;
			return;
		}
		m_iClip -= 5;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		Vector vecEnd;
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 1600.0f, 54.0f,
			CSNZ_ScaleDamage(85.0f, 880.0f, 1850.0f), 460.0f, { 255, 85, 20 }, 26, 0.5f, &vecEnd);
		CSNZ_AreaDamage(vecEnd, this, m_pPlayer,
			CSNZ_ScaleDamage(65.0f, 650.0f, 1300.0f), 190.0f, 440.0f, 0.4f, DMG_BURN | DMG_NEVERGIB);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF5514, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.9s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_laevatein, CLaevatein)

} // namespace sv / cl
