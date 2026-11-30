/*
wpn_naberius.cpp - Arcane Naberius / Soul Reaper (2024 New Year CSN:Z Epic Weapon)
Underworld soul-harvesting super-rifle:
- Primary: Fires underworld energy bolts building the Soul Gauge; killing enemies
  triggers Soul Harvest (WpnDeathCallBack) granting bonus special Soul Bullets!
- Secondary (B-Mode): Fires spiraling Twin Soul Spheres that detonate for heavy
  AoE damage & knockback.
- Special Overdrive (C-Mode, triggered automatically when Soul Gauge is full or
  via Secondary while charged): Unleashes a massive piercing Underworld Soul Helix
  Laser dealing devastating multi-target beam damage!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CNaberius : public LinkWeaponTemplate<CNaberius,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M4A1>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_naberius";
	static constexpr WeaponIdType WeaponId = WEAPON_NABERIUS;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 60;
	static constexpr const auto& DefaultReloadTime = 1.85s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 248.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 240;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 300.0f, 240.0f, 0.3f };

private:
	int m_iSoulBullets = 3;
	int m_iSoulGauge = 0;
	time_point_t m_flLastSoulTick = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_soulreaper_a.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_soulreaper.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_soulreaper.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_soulreaper_a.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_soulreaper.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556natobox", 100 }; }

	void WpnDeathCallBack(CBaseEntity* pVictim, entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage, int bitsDamageType) override
	{
		// Harvest target's soul on kill!
		m_iSoulBullets = std::min(10, m_iSoulBullets + 2);
		m_iSoulGauge = std::min(100, m_iSoulGauge + 25);
		if (pVictim && m_pPlayer)
		{
			CSNZ_DrawBeam(pVictim->pev->origin + Vector(0, 0, 32), m_pPlayer->GetGunPosition(), { 120, 255, 190 }, 16, 4, 14);
			CSNZ_DrawRing(pVictim->pev->origin, 140.0f, { 80, 255, 175 }, 20, 3);
		}
	}
#endif

	void ItemPostFrame() override
	{
		if (m_flLastSoulTick == invalid_time_point || gpGlobals->time >= m_flLastSoulTick + 2.5s)
		{
			m_flLastSoulTick = gpGlobals->time;
			if (m_iSoulBullets < 10)
				++m_iSoulBullets;
		}
		Base::ItemPostFrame();
	}

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		--m_iClip;
		m_iSoulGauge = std::min(100, m_iSoulGauge + 10);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		Vector vecDir = gpGlobals->v_forward;

		CBaseEntity* pAuto = CSNZ_FindAutoAimTarget(m_pPlayer, vecSrc, vecDir, 1100.0f, 14.0f);
		if (pAuto)
			vecDir = (pAuto->BodyTarget(vecSrc) - vecSrc).Normalize();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + vecDir * 2400.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 80, 255, 185 }, 16, 2, 7);
		CSNZ_DrawBurst(tr.vecEndPos, { 95, 255, 195 }, 130.0f, false);

		int hits = CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(42.0f, 390.0f, 810.0f), 140.0f, 260.0f, 0.3f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		if (hits > 0 && m_iSoulGauge >= 100)
		{
			// Auto C-Mode Underworld Soul Helix Laser burst when Soul Gauge hits 100!
			m_iSoulGauge = 0;
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, vecDir, 2000.0f, 65.0f,
				CSNZ_ScaleDamage(105.0f, 1450.0f, 3100.0f), 500.0f, { 70, 255, 175 }, 32, 0.7f);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0x50FFB9, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.14s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iSoulBullets <= 0 && m_iClip < 5)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		if (m_iSoulBullets > 0)
			--m_iSoulBullets;
		else
			m_iClip -= 5;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;

		// Twin Soul Spheres + piercing Soul Helix beam
		CSNZProjectileConfig cfg;
		cfg.flSpeed = 1400.0f;
		cfg.flDirectDamage = CSNZ_ScaleDamage(78.0f, 860.0f, 1800.0f);
		cfg.flSplashDamage = CSNZ_ScaleDamage(72.0f, 780.0f, 1650.0f);
		cfg.flSplashRadius = 210.0f;
		cfg.flKnockback = 420.0f;
		cfg.flSlowDuration = 0.65f;
		cfg.flHomingRadius = 520.0f;
		cfg.color = { 75, 255, 180 };

		Vector vecLeft = (gpGlobals->v_forward - gpGlobals->v_right * 0.09f).Normalize();
		Vector vecRight = (gpGlobals->v_forward + gpGlobals->v_right * 0.09f).Normalize();
		CCSNZProjectile::Create(m_pPlayer, vecSrc, vecLeft, cfg);
		CCSNZProjectile::Create(m_pPlayer, vecSrc, vecRight, cfg);

		if (m_iSoulGauge >= 50)
		{
			m_iSoulGauge -= 50;
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2000.0f, 68.0f,
				CSNZ_ScaleDamage(110.0f, 1500.0f, 3200.0f), 540.0f, { 110, 255, 210 }, 34, 0.7f);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0x6EFFD2, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.85s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_naberius, CNaberius)

} // namespace sv / cl
