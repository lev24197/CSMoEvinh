/*
wpn_ascalon5.cpp - Ascalon V (2025 CSN:Z Transcendent Rifle)
Dragon-slayer plasma assault rifle:
- Primary: High-velocity emerald-gold plasma bolts; every 5th shot unleashes
  a piercing Dragon Fang crit beam!
- Secondary (<Dragon Piercer>): Consumes 6 rounds to fire a hyper-accelerated
  piercing incandescent lance punching through crowds with massive knockback!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CAscalon5 : public LinkWeaponTemplate<CAscalon5,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M4A1>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_ascalon5";
	static constexpr WeaponIdType WeaponId = WEAPON_ASCALON5;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 50;
	static constexpr const auto& DefaultReloadTime = 1.8s;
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
	int m_iFangCounter = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_ascalon5.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_ascalon5.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_ascalon5.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_ascalon5.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_ascalon5.mdl", P_Model);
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
		++m_iFangCounter;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		if (m_iFangCounter >= 5)
		{
			m_iFangCounter = 0;
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2200.0f, 48.0f,
				CSNZ_ScaleDamage(85.0f, 920.0f, 1950.0f), 460.0f, { 255, 215, 70 }, 24, 0.5f);
		}
		else
		{
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2500.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 110, 255, 130 }, 12, 2, 3);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(40.0f, 360.0f, 740.0f), 100.0f, 240.0f, 0.25f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0x6EFF82, 0, 0);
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
		Vector vecSrc = m_pPlayer->GetGunPosition();

		Vector vecEnd;
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2600.0f, 68.0f,
			CSNZ_ScaleDamage(130.0f, 1650.0f, 3500.0f), 620.0f, { 255, 195, 55 }, 36, 0.8f, &vecEnd);
		CSNZ_AreaDamage(vecEnd, this, m_pPlayer,
			CSNZ_ScaleDamage(80.0f, 880.0f, 1850.0f), 220.0f, 520.0f, 0.6f, DMG_BLAST | DMG_NEVERGIB);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0xFFC337, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.95s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_ascalon5, CAscalon5)

} // namespace sv / cl
