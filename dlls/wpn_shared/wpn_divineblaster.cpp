/*
wpn_divineblaster.cpp - Divine Blaster (2020 CSN:Z Epic Weapon)
Heavenly energy weapon forged by Kal-El's principles: Primary fires rapid golden
energy bolts with splash explosions while charging Divine Energy; Secondary unleashes
a piercing Sacred Wing Beam + activates an orbiting Holy Barrier knockback field.
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CDivineBlaster : public LinkWeaponTemplate<CDivineBlaster,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AK47>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_divineblaster";
	static constexpr WeaponIdType WeaponId = WEAPON_DIVINEBLASTER;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 60;
	static constexpr const auto& DefaultReloadTime = 1.9s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 245.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 240;
	};

	KnockbackData KnockBack = { 440.0f, 340.0f, 280.0f, 220.0f, 0.3f };

private:
	int m_iDivineCharge = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_divineblaster.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_divineblaster.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_divineblaster.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_divineblaster.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_divineblaster.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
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
		m_iDivineCharge = std::min(100, m_iDivineCharge + 8);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		Vector vecDir = gpGlobals->v_forward;

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2400.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + vecDir * 20.0f, tr.vecEndPos, { 255, 235, 130 }, 16, 2, 5);
		CSNZ_DrawBurst(tr.vecEndPos, { 255, 225, 110 }, 120.0f, false);

		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(36.0f, 290.0f, 590.0f), 125.0f, 240.0f, 0.25f, DMG_ENERGYBEAM | DMG_NEVERGIB);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xFFEB82, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.14s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 5)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 5;
		bool bOvercharged = m_iDivineCharge >= 40;
		if (bOvercharged)
			m_iDivineCharge -= 40;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Sacred Wing Piercing Beam
		float flBeamDmg = bOvercharged
			? CSNZ_ScaleDamage(110.0f, 1350.0f, 2900.0f)
			: CSNZ_ScaleDamage(75.0f, 820.0f, 1750.0f);
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 1800.0f, 68.0f,
			flBeamDmg, 480.0f, { 255, 240, 150 }, 34, 0.6f);

		// Holy Barrier pulsing protection around wielder
		CSNZVortexConfig barrier;
		barrier.flRadius = 230.0f;
		barrier.flDuration = bOvercharged ? 4.0f : 2.2f;
		barrier.flTickInterval = 0.35f;
		barrier.flTickDamage = CSNZ_ScaleDamage(25.0f, 260.0f, 540.0f);
		barrier.flFinalDamage = CSNZ_ScaleDamage(55.0f, 520.0f, 1100.0f);
		barrier.flPullForce = -380.0f;
		barrier.bFollowOwner = true;
		barrier.color = { 255, 238, 150 };
		CCSNZVortexField::Create(m_pPlayer, m_pPlayer->pev->origin, barrier);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0xFFF096, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.95s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2.0s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_divineblaster, CDivineBlaster)

} // namespace sv / cl
