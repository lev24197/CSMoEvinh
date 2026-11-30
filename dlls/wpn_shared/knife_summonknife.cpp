/*
knife_summonknife.cpp - Dread Nova (CSN:Z Overseer Epic Melee Weapon)
Authentic internal CSMoE/CSN:Z classname: knife_summonknife (KNIFE_SUMMONKNIFE).
- Primary (Slash Combo): Rapid 150-degree twin-blade combo slashes (130u range)
  charging Summon Energy; while Overseer Wraith is active, every slash triggers
  a synchronized Wraith Twin-Slash (165u range) with crimson-violet arc VFX!
- Secondary (Heavy Stab + Nova Cannon): Wide 180-degree sweeping cleave (200u)
  with strong knockback AND fires a piercing crimson-violet Nova Energy Cannon
  wave forward! While Wraith is active, also unleashes a piercing Wraith Beam!
- Reload (R) (<Summon Overseer Wraith>): When Summon Energy >= 50, unleashes
  a 180-degree Charged Nova Detonation and summons the orbiting Overseer Wraith
  for 7 seconds (persists even after switching weapons!) slashing & repelling
  nearby zombies while empowering Primary/Secondary strikes.
- Passive (<Dread Nova Parry Aegis>): Automatically blocks a fatal hit when
  charged (>= 60 energy), blasts nearby zombies back, and restores health!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CKnifeSummonKnife : public LinkWeaponTemplate<CKnifeSummonKnife,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_KNIFE>::template type
>
{
public:
	static constexpr const char* ClassName = "knife_summonknife";
	static constexpr const char* V_Model = "models/v_knife.mdl";
	static constexpr const char* P_Model = "models/p_knife.mdl";
	static constexpr const char* W_Model = "models/w_knife.mdl";
	static constexpr int MaxClip = -1;
	static constexpr InventorySlotType ItemSlot = KNIFE_SLOT;
	static constexpr const char* AnimExtension = "katana";
	static constexpr float PlayerMaxSpeed = 262.0f;

	KnockbackData KnockBack = { 520.0f, 420.0f, 360.0f, 280.0f, 0.55f };

private:
	int m_iComboStep = 0;
	int m_iSummonEnergy = 100;
	time_point_t m_flSummonEndTime = invalid_time_point;
	time_point_t m_flLastRegen = invalid_time_point;
	time_point_t m_flAegisCooldown = invalid_time_point;

	bool IsWraithActive() const
	{
		return m_flSummonEndTime != invalid_time_point && gpGlobals->time < m_flSummonEndTime;
	}

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_summonknife.mdl", V_Model, "models/v_dualsword.mdl");
		CSNZ_PrecacheModel("models/p_summonknife_a.mdl", P_Model, "models/p_dualsword_a.mdl");
		CSNZ_PrecacheSound("weapons/summonknife1.wav", "weapons/knife_slash1.wav");
		CSNZ_PrecacheSound("weapons/summonknife_stab.wav", "weapons/knife_slash1.wav");
		CSNZ_PrecacheSound("weapons/summon_summon.wav", "weapons/knife_slash1.wav");
		CSNZ_PrecacheSound("weapons/katana_hit1.wav", "weapons/knife_hit1.wav");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_summonknife.mdl", V_Model, "models/v_dualsword.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_summonknife_a.mdl", P_Model, "models/p_dualsword_a.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	bool OnOwnerFatalDamage(entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage) override
	{
		if (!m_pPlayer || m_iSummonEnergy < 60)
			return false;
		if (m_flAegisCooldown != invalid_time_point && gpGlobals->time < m_flAegisCooldown)
			return false;

		m_iSummonEnergy -= 60;
		m_flAegisCooldown = gpGlobals->time + 30.0s;

		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(115.0f, 1350.0f, 2700.0f), 300.0f, 680.0f, 1.1f, DMG_SLASH | DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawBurst(m_pPlayer->pev->origin, { 215, 45, 255 }, 300.0f, true);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 260.0f, { 255, 40, 90 }, 24, 4);
		m_pPlayer->pev->health = std::max(m_pPlayer->pev->health, 80.0f);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Dread Nova] OVERSEER PARRY AEGIS ACTIVATED!");
		return true;
	}
#endif

	void ItemPostFrame() override
	{
		if (m_flLastRegen == invalid_time_point || gpGlobals->time >= m_flLastRegen + 0.5s)
		{
			m_flLastRegen = gpGlobals->time;
			if (m_iSummonEnergy < 100)
				m_iSummonEnergy = std::min(100, m_iSummonEnergy + 4);
		}
		Base::ItemPostFrame();
	}

	void PrimaryAttack() override
	{
		m_iComboStep = (m_iComboStep + 1) % 4;
		SendWeaponAnim((m_iComboStep & 1) ? 6 : 7, UseDecrement() != FALSE);
		m_iSummonEnergy = std::min(100, m_iSummonEnergy + 8);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// 150-degree twin-blade slash (130u range, 165u when Overseer Wraith is active)
		const bool bWraith = IsWraithActive();
		const float flRange = bWraith ? 165.0f : 130.0f;
		const float flDmg = CSNZ_ScaleDamage(76.0f, 780.0f, 1560.0f) * (bWraith ? 1.45f : 1.0f);

		int hits = CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			flDmg, flRange, 75.0f, 360.0f, 0.35f, DMG_SLASH | DMG_NEVERGIB);

		CSNZColor slashCol = (m_iComboStep & 1) ? CSNZColor{ 255, 45, 95 } : CSNZColor{ 195, 50, 255 };
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 32), flRange, slashCol, 18, 2);

		if (bWraith)
		{
			// Synchronized Overseer Wraith twin-slash energy arc
			Vector vecArcEnd = vecSrc + gpGlobals->v_forward * flRange;
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_right * 24.0f, vecArcEnd - gpGlobals->v_right * 24.0f, { 220, 60, 255 }, 16, 2, 12);
		}

		const char* szSnd = hits > 0
			? CSNZ_ResolveSound("weapons/katana_hit1.wav", "weapons/knife_hit1.wav")
			: CSNZ_ResolveSound("weapons/summonknife1.wav", "weapons/knife_slash1.wav");
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, szSnd, VOL_NORM, ATTN_NORM, 0, 100 + m_iComboStep * 5);
#endif

		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.28s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.32s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		SendWeaponAnim(4, UseDecrement() != FALSE);
		m_iSummonEnergy = std::min(100, m_iSummonEnergy + 12);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		const bool bWraith = IsWraithActive();

		// 180-degree sweeping Heavy Stab Cleave (200u range, strong knockback)
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(115.0f, 1150.0f, 2300.0f), 200.0f, 90.0f, 540.0f, 0.65f, DMG_SLASH | DMG_NEVERGIB);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 28), 200.0f, { 255, 40, 110 }, 24, 3);

		// Piercing Crimson-Violet Nova Cannon energy wave forward
		CSNZProjectileConfig wave;
		wave.flSpeed = 1650.0f;
		wave.flDirectDamage = CSNZ_ScaleDamage(88.0f, 980.0f, 1980.0f);
		wave.flSplashDamage = CSNZ_ScaleDamage(78.0f, 880.0f, 1800.0f);
		wave.flSplashRadius = 195.0f;
		wave.flKnockback = 480.0f;
		wave.flSlowDuration = 0.6f;
		wave.bPiercing = true;
		wave.flLifeTime = 1.4f;
		wave.szModelPreferred = "models/ef_summonknife_cannon.mdl";
		wave.color = { 215, 45, 255 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc + gpGlobals->v_forward * 26.0f, gpGlobals->v_forward, wave);

		if (bWraith)
		{
			// Empowered Wraith piercing lance
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 1200.0f, 56.0f,
				CSNZ_ScaleDamage(95.0f, 1080.0f, 2200.0f), 500.0f, { 255, 45, 115 }, 28, 0.7f);
		}

		const char* szStab = CSNZ_ResolveSound("weapons/summonknife_stab.wav", "weapons/knife_slash1.wav");
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, szStab, VOL_NORM, ATTN_NORM, 0, 86);
#endif

		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.95s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.8s;
	}

	void Reload() override
	{
		if (m_iSummonEnergy < 50)
			return;
		m_iSummonEnergy -= 50;
		m_flSummonEndTime = gpGlobals->time + 7.0s;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);

		// Instant Charged Nova Detonation around player (180u-240u)
		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(130.0f, 1450.0f, 2950.0f), 250.0f, 620.0f, 0.85f, DMG_SLASH | DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawBurst(m_pPlayer->pev->origin + Vector(0, 0, 20), { 215, 40, 255 }, 250.0f, true);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 40), 220.0f, { 255, 35, 95 }, 24, 4);

		// Summon orbiting Overseer Wraith guardian field (persists 7s even on weapon switch!)
		CSNZVortexConfig wraith;
		wraith.flRadius = 225.0f;
		wraith.flDuration = 7.0f;
		wraith.flTickInterval = 0.4f;
		wraith.flTickDamage = CSNZ_ScaleDamage(32.0f, 380.0f, 780.0f);
		wraith.flFinalDamage = CSNZ_ScaleDamage(95.0f, 1150.0f, 2400.0f);
		wraith.flPullForce = -420.0f; // pushes zombies away!
		wraith.flSlowDuration = 0.55f;
		wraith.bFollowOwner = true;
		wraith.color = { 210, 45, 255 };
		CCSNZVortexField::Create(m_pPlayer, m_pPlayer->pev->origin, wraith);

		const char* szSummon = CSNZ_ResolveSound("weapons/summon_summon.wav", "weapons/knife_slash1.wav");
		EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_WEAPON, szSummon, VOL_NORM, ATTN_NORM, 0, 95);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Dread Nova] OVERSEER WRAITH SUMMONED!");
#endif

		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
	}

	void WeaponIdle() override
	{
		if (m_flTimeWeaponIdle > UTIL_WeaponTimeBase())
			return;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 8.0s;
		SendWeaponAnim(0, UseDecrement() != FALSE);
	}
};

LINK_ENTITY_TO_CLASS(knife_summonknife, CKnifeSummonKnife)

} // namespace sv / cl
