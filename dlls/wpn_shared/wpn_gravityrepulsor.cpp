/*
wpn_gravityrepulsor.cpp - Gravity Repulsor (2023 CSN:Z Epic Weapon)
Kronos anti-gravity super-weapon:
- Primary: Fires Anti-Gravity Rounds causing area shockwaves AND automatically
  emits protective repulsor pulses around the player every 3 shots.
- Secondary (<Gravity Leap & Slam>): Uses anti-gravity energy to leap upward
  into the air; pressing Secondary while airborne (or upon landing) unleashes
  a devastating radial Gravity Slam knocking all nearby zombies skyward!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CGravityRepulsor : public LinkWeaponTemplate<CGravityRepulsor,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_gravityrepulsor";
	static constexpr WeaponIdType WeaponId = WEAPON_GRAVITYREPULSOR;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 35;
	static constexpr const auto& DefaultReloadTime = 1.95s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 140;
	};

	KnockbackData KnockBack = { 560.0f, 440.0f, 380.0f, 300.0f, 0.3f };

private:
	int m_iPulseCount = 0;
	bool m_bAirborneSlamReady = false;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_gravityrepulsor.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_gravityrepulsor.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_gravityrepulsor.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_gravityrepulsor.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_gravityrepulsor.mdl", P_Model);
		m_bAirborneSlamReady = false;
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_buckshot", 120 }; }
#endif

	void ItemPostFrame() override
	{
#ifndef CLIENT_DLL
		if (m_bAirborneSlamReady && m_pPlayer && (m_pPlayer->pev->flags & FL_ONGROUND))
		{
			m_bAirborneSlamReady = false;
			CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
				CSNZ_ScaleDamage(115.0f, 1450.0f, 3000.0f), 360.0f, 700.0f, 0.9f, DMG_BLAST | DMG_NEVERGIB);
			CSNZ_DrawBurst(m_pPlayer->pev->origin, { 85, 255, 195 }, 360.0f, true);
			CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 32), 300.0f, { 140, 255, 225 }, 28, 5);
		}
#endif
		Base::ItemPostFrame();
	}

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.22s;
			return;
		}
		--m_iClip;
		++m_iPulseCount;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 1800.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 80, 255, 190 }, 18, 2, 8);
		CSNZ_DrawBurst(tr.vecEndPos, { 95, 255, 200 }, 165.0f, false);

		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(48.0f, 440.0f, 920.0f), 175.0f, 380.0f, 0.4f, DMG_ENERGYBEAM | DMG_NEVERGIB);

		// Auto-repulsor protective pulse around player every 3 shots
		if (m_iPulseCount >= 3)
		{
			m_iPulseCount = 0;
			CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
				CSNZ_ScaleDamage(40.0f, 380.0f, 780.0f), 220.0f, 520.0f, 0.5f, DMG_ENERGYBEAM | DMG_NEVERGIB);
			CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 18), 220.0f, { 75, 255, 185 }, 22, 4);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x50FFBE, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.25s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.25s;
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

		if (m_pPlayer->pev->flags & FL_ONGROUND)
		{
			// Anti-gravity Leap upward + forward
			m_pPlayer->pev->velocity = gpGlobals->v_forward * 340.0f + Vector(0, 0, 480.0f);
			m_bAirborneSlamReady = true;
			CSNZ_DrawRing(m_pPlayer->pev->origin, 220.0f, { 90, 255, 200 }, 24, 4);
			CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
				CSNZ_ScaleDamage(55.0f, 560.0f, 1200.0f), 230.0f, 500.0f, 0.5f);
		}
		else
		{
			// Rapid Gravity Dive Slam downward
			m_pPlayer->pev->velocity = gpGlobals->v_forward * 220.0f + Vector(0, 0, -720.0f);
			m_bAirborneSlamReady = true;
			CSNZ_DrawRing(m_pPlayer->pev->origin, 180.0f, { 120, 255, 230 }, 20, 3);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0x5AFFC8, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.45s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.6s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_gravityrepulsor, CGravityRepulsor)

} // namespace sv / cl
