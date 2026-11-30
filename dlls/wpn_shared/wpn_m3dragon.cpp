/*
wpn_m3dragon.cpp - M3 Black Dragon (CSN:Z Legendary Super Shotgun)
Connects directly to CSMoE's native CM3DragonCannon (fireball) and
CM3DragonCannon_Dragon (summoned Black Dragon) entities when Citrus assets are
present, with seamless CCSNZProjectile/CCSNZVortexField fallback on stock assets:
- Primary (LMB): Heavy 8-round incendiary dragon buckshot cone blast with high
  zombie knockback & fiery tracers; charges Dragon Flame Energy (+16/shot).
- Secondary (RMB — <Dragon Fireball>): Consumes 2 shells to launch a blazing
  Black Dragon Fireball (CM3DragonCannon) exploding with massive AoE burn & knockback!
- Reload (R — <Summon Black Dragon>): When Dragon Flame Energy >= 60, summons
  the towering Giant Black Dragon (CM3DragonCannon_Dragon) at the targeted spot
  ahead to scorch and launch all zombies skyward, then reloads shells!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CM3Dragon : public LinkWeaponTemplate<CM3Dragon,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M3>::template type,
	TPrecacheEvent,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_m3dragon";
	static constexpr WeaponIdType WeaponId = WEAPON_M3DRAGON;
	static constexpr const char* V_Model = "models/v_m3.mdl";
	static constexpr const char* P_Model = "models/p_m3.mdl";
	static constexpr const char* W_Model = "models/w_m3.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 8;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 238.0f;
	static constexpr int ANIM_IDLE1 = 0;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 64;
	};

	KnockbackData KnockBack = { 560.0f, 440.0f, 380.0f, 300.0f, 0.35f };

private:
	int m_iDragonCharge = 100; // 0..100, starts ready to summon Black Dragon
	time_point_t m_flLastRegen = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_m3dragon.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_m3dragon.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_m3dragon.mdl", W_Model);
		CSNZ_PrecacheSound("weapons/m3dragon-1.wav", "weapons/m3-1.wav");
		CSNZ_PrecacheSound("weapons/m3dragon_exp.wav", "weapons/debris1.wav");
		CSNZ_PrecacheSound("weapons/m3dragon_dragon_fx.wav", "weapons/awp1.wav");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_m3dragon.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_m3dragon.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.75s;
		return DefaultDeploy(szV, szP, 6, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_buckshot", 120 }; }
#endif

	void ItemPostFrame() override
	{
		if (m_flLastRegen == invalid_time_point || gpGlobals->time >= m_flLastRegen + 0.6s)
		{
			m_flLastRegen = gpGlobals->time;
			if (m_iDragonCharge < 100)
				m_iDragonCharge = std::min(100, m_iDragonCharge + 3);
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
		m_iDragonCharge = std::min(100, m_iDragonCharge + 16);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Blazing Dragon Buckshot cone attack (high damage + knockback + burn)
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(68.0f, 580.0f, 1220.0f), 490.0f, 24.0f, 480.0f, 0.35f, DMG_BULLET | DMG_BURN | DMG_NEVERGIB);

		for (int i = -1; i <= 1; ++i)
		{
			Vector vecPellet = (gpGlobals->v_forward + gpGlobals->v_right * (0.09f * i) + gpGlobals->v_up * RANDOM_FLOAT(-0.04f, 0.04f)).Normalize();
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + vecPellet * 520.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 255, 115, 25 }, 14, 2, 6);
		}
		CSNZ_DrawDLight(vecSrc + gpGlobals->v_forward * 45.0f, { 255, 110, 20 }, 26, 2);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF7319, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.58s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.45s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.6s;
	}

	void SecondaryAttack() override
	{
		if (m_iClip < 2 && m_iDragonCharge < 25)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		if (m_iClip >= 2)
			m_iClip -= 2;
		else
			m_iDragonCharge -= 25;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 28.0f;

		// Launch Black Dragon Fireball Cannon
		if (CSNZ_FileExists("models/ef_fireball2.mdl"))
		{
			CM3DragonCannon* pCannon = CM3DragonCannon::Create(0, vecSrc, m_pPlayer->pev->v_angle, m_pPlayer->edict(), (int)m_pPlayer->m_iTeam);
			if (pCannon)
				pCannon->pev->velocity = gpGlobals->v_forward * 950.0f;
		}
		else
		{
			CSNZProjectileConfig fireball;
			fireball.flSpeed = 1150.0f;
			fireball.flDirectDamage = CSNZ_ScaleDamage(95.0f, 1050.0f, 2200.0f);
			fireball.flSplashDamage = CSNZ_ScaleDamage(90.0f, 980.0f, 2050.0f);
			fireball.flSplashRadius = 240.0f;
			fireball.flKnockback = 560.0f;
			fireball.flSlowDuration = 0.55f;
			fireball.flLifeTime = 2.5f;
			fireball.szSoundExplode = "weapons/m3dragon_exp.wav";
			fireball.color = { 255, 85, 20 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, fireball);
		}
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 26), 175.0f, { 255, 95, 20 }, 20, 3);
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF5514, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.9s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}

	void Reload() override
	{
		if (m_iDragonCharge >= 60)
		{
			// <Summon Giant Black Dragon> at aimed location ahead!
			m_iDragonCharge -= 60;
#ifndef CLIENT_DLL
			UTIL_MakeVectors(m_pPlayer->pev->v_angle);
			Vector vecSrc = m_pPlayer->GetGunPosition();
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 650.0f, ignore_monsters, m_pPlayer->edict(), &tr);

			// Snap target down to ground so the Black Dragon erupts from the floor
			TraceResult trFloor;
			UTIL_TraceLine(tr.vecEndPos + Vector(0, 0, 24), tr.vecEndPos - Vector(0, 0, 256), ignore_monsters, m_pPlayer->edict(), &trFloor);
			Vector vecDragonPos = trFloor.vecEndPos;

			if (CSNZ_FileExists("models/m3dragon_effect.mdl"))
			{
				CM3DragonCannon_Dragon::Create(0, vecDragonPos, Vector(0, m_pPlayer->pev->v_angle.y, 0), m_pPlayer->edict(), (int)m_pPlayer->m_iTeam);
			}
			else
			{
				CSNZVortexConfig dragon;
				dragon.flRadius = 290.0f;
				dragon.flDuration = 4.5f;
				dragon.flTickInterval = 0.35f;
				dragon.flTickDamage = CSNZ_ScaleDamage(46.0f, 520.0f, 1120.0f);
				dragon.flFinalDamage = CSNZ_ScaleDamage(135.0f, 1850.0f, 3800.0f);
				dragon.flPullForce = -480.0f; // launches zombies skyward & outward!
				dragon.flSlowDuration = 0.7f;
				dragon.bSkyPillars = true;
				dragon.color = { 255, 75, 15 };
				CCSNZVortexField::Create(m_pPlayer, vecDragonPos, dragon);
			}
			ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[M3 Black Dragon] BLACK DRAGON SUMMONED!");
#endif
		}

		if (m_iClip < MaxClip && DefaultReload(MaxClip, 3, 2.0s))
		{
#ifndef CLIENT_DLL
			m_pPlayer->SetAnimation(PLAYER_RELOAD);
#endif
		}
	}
};

LINK_ENTITY_TO_CLASS(weapon_m3dragon, CM3Dragon)

} // namespace sv / cl
