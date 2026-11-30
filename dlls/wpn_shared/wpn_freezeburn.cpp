/*
wpn_freezeburn.cpp - Freezeburn Twin Arms T3 (June 2026 CSN:Z Legend/Transcendent Weapon!)
Dual elemental robotic arms manipulating Ice & Fire:
- Primary (<Ice Spike>): Launches cryo projectile that stuns/slows enemies AND
  splits into 3 homing ice shards targeting nearby zombies! Every 4th ice shot
  automatically triggers an opposite-element Flame Wave!
- Secondary (<Flame Thrower>): Radiates sweeping searing flame cone dealing rapid
  AoE burn damage & heavy knockback! Every 5th flame burst triggers homing ice shards!
- Reload (R) (<Freezeburn Burst>): Consumes special energy to blast surrounding
  zombies away and unleash a 6-shard homing ice barrage!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CFreezeburn : public LinkWeaponTemplate<CFreezeburn,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M249>::template type,
	TPrecacheEvent,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_freezeburn";
	static constexpr WeaponIdType WeaponId = WEAPON_FREEZEBURN;
	static constexpr const char* V_Model = "models/v_m249.mdl";
	static constexpr const char* P_Model = "models/p_m249.mdl";
	static constexpr const char* W_Model = "models/w_m249.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 100;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 300;
	};

	KnockbackData KnockBack = { 540.0f, 420.0f, 360.0f, 280.0f, 0.3f };

private:
	int m_iIceCombo = 0;
	int m_iFireCombo = 0;
	int m_iBurstEnergy = 100;
	time_point_t m_flLastRegen = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_freezeburn.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_freezeburn.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_freezeburn.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_freezeburn.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_freezeburn.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		return DefaultDeploy(szV, szP, 4, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556natobox", 100 }; }
#endif

	void ItemPostFrame() override
	{
		if (m_flLastRegen == invalid_time_point || gpGlobals->time >= m_flLastRegen + 0.4s)
		{
			m_flLastRegen = gpGlobals->time;
			if (m_iBurstEnergy < 100)
				m_iBurstEnergy = std::min(100, m_iBurstEnergy + 4);
		}
		Base::ItemPostFrame();
	}

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			Reload();
			return;
		}
		--m_iClip;
		++m_iIceCombo;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;

		// [Ice Spike]: Stuns/slows and splits into 3 homing ice shards on hit!
		CSNZProjectileConfig iceCfg;
		iceCfg.flSpeed = 1650.0f;
		iceCfg.flDirectDamage = CSNZ_ScaleDamage(46.0f, 480.0f, 980.0f);
		iceCfg.flSplashDamage = CSNZ_ScaleDamage(34.0f, 320.0f, 680.0f);
		iceCfg.flSplashRadius = 135.0f;
		iceCfg.flKnockback = 240.0f;
		iceCfg.flSlowDuration = 1.1f;
		iceCfg.iSplitCount = 3;
		iceCfg.flSplitDamage = CSNZ_ScaleDamage(26.0f, 260.0f, 540.0f);
		iceCfg.color = { 90, 225, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, iceCfg);

		// Opposite-element reaction: every 4th Ice Spike triggers Flame Blast!
		if (m_iIceCombo >= 4)
		{
			m_iIceCombo = 0;
			CSNZ_ConeDamage(m_pPlayer->GetGunPosition(), gpGlobals->v_forward, this, m_pPlayer,
				CSNZ_ScaleDamage(65.0f, 680.0f, 1450.0f), 380.0f, 45.0f, 520.0f, 0.3f, DMG_BURN | DMG_NEVERGIB);
			CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 26), 240.0f, { 255, 110, 30 }, 22, 3);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x5AE1FF, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.24s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip <= 0)
		{
			Reload();
			return;
		}
		--m_iClip;
		++m_iFireCombo;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// [Flame Thrower]: sweeping fire cone with heavy knockback
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(36.0f, 380.0f, 790.0f), 420.0f, 38.0f, 480.0f, 0.2f, DMG_BURN | DMG_NEVERGIB);

		Vector vecFlameEnd = vecSrc + gpGlobals->v_forward * 360.0f + gpGlobals->v_right * RANDOM_FLOAT(-50, 50);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, vecFlameEnd, { 255, 100, 25 }, 24, 2, 16);
		CSNZ_DrawDLight(vecSrc + gpGlobals->v_forward * 140.0f, { 255, 110, 30 }, 24, 2);

		// Opposite-element reaction: every 5th Flame tick launches homing Ice Shards!
		if (m_iFireCombo >= 5)
		{
			m_iFireCombo = 0;
			CSNZProjectileConfig shard;
			shard.flSpeed = 1450.0f;
			shard.flDirectDamage = CSNZ_ScaleDamage(42.0f, 440.0f, 920.0f);
			shard.flSplashDamage = CSNZ_ScaleDamage(35.0f, 340.0f, 700.0f);
			shard.flSplashRadius = 120.0f;
			shard.flHomingRadius = 600.0f;
			shard.flSlowDuration = 1.0f;
			shard.color = { 105, 235, 255 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc + gpGlobals->v_forward * 24.0f, gpGlobals->v_forward + gpGlobals->v_right * 0.12f, shard);
			CCSNZProjectile::Create(m_pPlayer, vecSrc + gpGlobals->v_forward * 24.0f, gpGlobals->v_forward - gpGlobals->v_right * 0.12f, shard);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF6419, 0, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.14s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.12s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void Reload() override
	{
		if (m_iBurstEnergy >= 50)
		{
			// [Freezeburn Burst]: Radial frost-fire knockback + 6 homing ice shards!
			m_iBurstEnergy -= 50;
#ifndef CLIENT_DLL
			CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
				CSNZ_ScaleDamage(95.0f, 1150.0f, 2400.0f), 300.0f, 620.0f, 1.2f, DMG_BLAST | DMG_FREEZE | DMG_NEVERGIB);
			CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 20), 300.0f, { 95, 230, 255 }, 26, 4);
			CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 38), 260.0f, { 255, 105, 30 }, 24, 4);

			CSNZProjectileConfig shard;
			shard.flSpeed = 1400.0f;
			shard.flDirectDamage = CSNZ_ScaleDamage(45.0f, 520.0f, 1100.0f);
			shard.flSplashDamage = CSNZ_ScaleDamage(38.0f, 400.0f, 840.0f);
			shard.flSplashRadius = 130.0f;
			shard.flHomingRadius = 750.0f;
			shard.flHomingTurnRate = 14.0f;
			shard.flSlowDuration = 1.1f;
			shard.color = { 100, 235, 255 };

			for (int i = 0; i < 6; ++i)
			{
				float flAngle = (float)i * (2.0f * (float)M_PI / 6.0f);
				Vector vecDir(cosf(flAngle), sinf(flAngle), 0.3f);
				CCSNZProjectile::Create(m_pPlayer, m_pPlayer->GetGunPosition() + vecDir * 28.0f, vecDir, shard);
			}
#endif
		}

		if (DefaultReload(MaxClip, 3, 2.0s))
		{
#ifndef CLIENT_DLL
			m_pPlayer->SetAnimation(PLAYER_RELOAD);
#endif
		}
	}
};

LINK_ENTITY_TO_CLASS(weapon_freezeburn, CFreezeburn)

} // namespace sv / cl
