/*
wpn_huntbow.cpp - Failnaught (2021 CSN:Z Transcendent Bow)
Mythical hunter's bow:
- Primary: Rapid auto-aim-assisted energy arrows (250 reserve) applying Hunter's
  Mark stacks; every 5 hits triggers a Hunter's Mark AoE explosion!
- Secondary: Charged piercing Hunter's Instinct arrow dealing massive piercing
  damage (1350 ZB / 2050 ZBS) and knockback across lines of zombies.
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CHuntBow : public LinkWeaponTemplate<CHuntBow,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_SCOUT>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_huntbow";
	static constexpr WeaponIdType WeaponId = WEAPON_HUNTBOW;
	static constexpr const char* V_Model = "models/v_scout.mdl";
	static constexpr const char* P_Model = "models/p_scout.mdl";
	static constexpr const char* W_Model = "models/w_scout.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 25;
	static constexpr const auto& DefaultReloadTime = 1.5s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 4;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 250;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 300.0f, 220.0f, 0.3f };

private:
	int m_iMarkStacks = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_huntbow.mdl", V_Model, "models/v_bow.mdl");
		CSNZ_PrecacheModel("models/p_huntbow.mdl", P_Model, "models/p_bow.mdl");
		CSNZ_PrecacheModel("models/w_huntbow.mdl", W_Model, "models/w_bow.mdl");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_huntbow.mdl", V_Model, "models/v_bow.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_huntbow.mdl", P_Model, "models/p_bow.mdl");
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

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		Vector vecDir = gpGlobals->v_forward;

		// Auto-aim assist within 1400 units (35m Hunter's Eye)
		CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 1400.0f, 16.0f);
		if (pAuto)
			vecDir = (pAuto->BodyTarget(vecSrc) - vecSrc).Normalize();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2800.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 255, 65, 110 }, 12, 2, 2);

		CBaseEntity* pHit = tr.pHit ? CBaseEntity::Instance(tr.pHit) : nullptr;
		if (pHit && CSNZ_IsValidEnemy(m_pPlayer, pHit))
		{
			ClearMultiDamage();
			pHit->TakeDamage(pev, m_pPlayer->pev, CSNZ_ScaleDamage(42.0f, 340.0f, 680.0f), DMG_BULLET | DMG_NEVERGIB);
			ApplyMultiDamage(pev, m_pPlayer->pev);
			CSNZ_ApplyKnockbackAndSlow(pHit, vecDir, 220.0f, 0.25f);

			++m_iMarkStacks;
			if (m_iMarkStacks >= 5)
			{
				m_iMarkStacks = 0;
				CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
					CSNZ_ScaleDamage(95.0f, 1150.0f, 2200.0f), 190.0f, 450.0f, 0.7f, DMG_BLAST | DMG_NEVERGIB);
				CSNZ_DrawBurst(tr.vecEndPos, { 255, 45, 95 }, 190.0f, true);
			}
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF416E, 2, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.24s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.28s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 3)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iClip -= 3;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Piercing Hunter's Instinct Lance Arrow (CSO Wiki authentic 1350 ZB / 2050 ZBS)
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2600.0f, 52.0f,
			CSNZ_ScaleDamage(115.0f, 1350.0f, 2050.0f), 520.0f, { 255, 50, 90 }, 26, 0.8f);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF325A, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.9s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_huntbow, CHuntBow)

} // namespace sv / cl
