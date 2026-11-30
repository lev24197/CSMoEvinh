/*
wpn_heavensplitter.cpp - Heaven Splitter (2020 CSN:Z Epic Weapon)
Mythical celestial shotgun-cannon: Primary fires wide piercing celestial blasts
that cleave zombies in front; Secondary launches a fan of 3 explosive Heavenly
Energy Blades that stagger and blast back crowds.
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CHeavenSplitter : public LinkWeaponTemplate<CHeavenSplitter,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_heavensplitter";
	static constexpr WeaponIdType WeaponId = WEAPON_HEAVENSPLITTER;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 24;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 240.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 96;
	};

	KnockbackData KnockBack = { 540.0f, 400.0f, 340.0f, 260.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_heavensplitter.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_heavensplitter.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_heavensplitter.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_heavensplitter.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_heavensplitter.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.75s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_buckshot", 120 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.25s;
			return;
		}
		--m_iClip;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Wide celestial shockwave cone cleave
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(62.0f, 490.0f, 1020.0f), 460.0f, 34.0f, 440.0f, 0.35f);

		for (int i = -1; i <= 1; ++i)
		{
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * (0.14f * i)).Normalize();
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + vecDir * 480.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 255, 85, 65 }, 16, 2, 6);
		}
		CSNZ_DrawDLight(vecSrc + gpGlobals->v_forward * 48.0f, { 255, 95, 65 }, 26, 2);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF5541, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.34s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.34s;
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
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 26.0f;

		// Launch 3 spreading Heavenly Energy Blades
		CSNZProjectileConfig cfg;
		cfg.flSpeed = 1450.0f;
		cfg.flDirectDamage = CSNZ_ScaleDamage(65.0f, 520.0f, 1100.0f);
		cfg.flSplashDamage = CSNZ_ScaleDamage(55.0f, 440.0f, 920.0f);
		cfg.flSplashRadius = 165.0f;
		cfg.flKnockback = 420.0f;
		cfg.flSlowDuration = 0.5f;
		cfg.bPiercing = false;
		cfg.flLifeTime = 2.0f;
		cfg.color = { 255, 70, 50 };

		for (int i = -1; i <= 1; ++i)
		{
			Vector vecBladeDir = (gpGlobals->v_forward + gpGlobals->v_right * (0.16f * i)).Normalize();
			CCSNZProjectile::Create(m_pPlayer, vecSrc, vecBladeDir, cfg);
		}
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 20), 200.0f, { 255, 90, 55 }, 22, 3);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF4632, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.85s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_heavensplitter, CHeavenSplitter)

} // namespace sv / cl
