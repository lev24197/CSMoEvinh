/*
wpn_recoilblitz.cpp - Recoil Blitz T2 (2026 CSN:Z Transcendent Automatic Pistol!)
Aegis Labs KelTec-P50-inspired dual-ammo automatic sidearm (.44 Magnum + Incendiary):
- Primary: High-speed automatic .44 Magnum / Incendiary shots; while Thermal
  Overdrive is active, every Incendiary round deals splash AoE around BOTH the
  target AND the wielder!
- Secondary (<Thermal Recoil Leap>): Consumes auto-charging thermal energy to
  instantly reload an Incendiary Overdrive magazine AND propel the player in a
  high-speed escape leap opposite their aim direction while blasting forward!
- Reload (<Thermal Shockwave>): Emits a radial shockwave pushing nearby zombies
  away whenever reloading!
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

class CRecoilBlitz : public LinkWeaponTemplate<CRecoilBlitz,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_DEAGLE>::template type,
	TPrecacheEvent,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_recoilblitz";
	static constexpr WeaponIdType WeaponId = WEAPON_RECOILBLITZ;
	static constexpr const char* V_Model = "models/v_deagle.mdl";
	static constexpr const char* P_Model = "models/p_deagle.mdl";
	static constexpr const char* W_Model = "models/w_deagle.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "onehanded";
	static constexpr int MaxClip = 44;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 260.0f;
	static constexpr int ANIM_IDLE1 = 0;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "50AE";
		static constexpr int iMaxAmmo1 = 176;
	};

	KnockbackData KnockBack = { 440.0f, 340.0f, 280.0f, 220.0f, 0.35f };

private:
	int m_iThermalEnergy = 100;
	int m_iIncendiaryRounds = 0;
	time_point_t m_flLastRegen = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_recoilblitz.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_recoilblitz.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_recoilblitz.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_recoilblitz.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_recoilblitz.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		return DefaultDeploy(szV, szP, 5, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_50ae", 40 }; }
#endif

	void ItemPostFrame() override
	{
		if (m_flLastRegen == invalid_time_point || gpGlobals->time >= m_flLastRegen + 0.35s)
		{
			m_flLastRegen = gpGlobals->time;
			if (m_iThermalEnergy < 100)
				m_iThermalEnergy = std::min(100, m_iThermalEnergy + 4);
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
		bool bIncendiary = m_iIncendiaryRounds > 0;
		if (bIncendiary)
			--m_iIncendiaryRounds;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2200.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);

		CSNZColor col = bIncendiary ? CSNZColor{ 255, 95, 25 } : CSNZColor{ 255, 200, 95 };
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 16.0f, tr.vecEndPos, col, bIncendiary ? 16 : 10, 2, 4);

		if (bIncendiary)
		{
			// Incendiary round: splash around target AND protective flame burst around player!
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(44.0f, 440.0f, 920.0f), 145.0f, 340.0f, 0.35f, DMG_BURN | DMG_NEVERGIB);
			CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
				CSNZ_ScaleDamage(22.0f, 220.0f, 460.0f), 165.0f, 360.0f, 0.25f, DMG_BURN | DMG_NEVERGIB);
			CSNZ_DrawBurst(tr.vecEndPos, col, 130.0f, false);
		}
		else
		{
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(34.0f, 290.0f, 600.0f), 70.0f, 220.0f, 0.2f, DMG_BULLET | DMG_NEVERGIB);
		}
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, bIncendiary ? 0xFF5F19 : 0xFFC85F, 2, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.11s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iThermalEnergy < 40)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iThermalEnergy -= 40;
		m_iClip = MaxClip;
		m_iIncendiaryRounds = 24;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();

		// Blast cone forward AND propel player in opposite direction of aim (Recoil Leap!)
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(90.0f, 980.0f, 2050.0f), 420.0f, 45.0f, 620.0f, 0.6f, DMG_BURN | DMG_BLAST | DMG_NEVERGIB);
		CSNZ_DrawBurst(vecSrc + gpGlobals->v_forward * 64.0f, { 255, 110, 30 }, 240.0f, true);

		Vector vecLeap = -gpGlobals->v_forward * 520.0f;
		vecLeap.z = std::max(vecLeap.z, 310.0f);
		m_pPlayer->pev->velocity = vecLeap;
#endif

		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF6E1E, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.4s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.9s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.6s;
	}

	void Reload() override
	{
		if (DefaultReload(MaxClip, 4, 1.55s))
		{
#ifndef CLIENT_DLL
			m_pPlayer->SetAnimation(PLAYER_RELOAD);
			// [Thermal Shockwave] on reload pushes nearby zombies back!
			CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
				CSNZ_ScaleDamage(45.0f, 480.0f, 980.0f), 220.0f, 540.0f, 0.5f, DMG_BURN | DMG_NEVERGIB);
			CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 22), 220.0f, { 255, 130, 40 }, 24, 4);
#endif
		}
	}
};

LINK_ENTITY_TO_CLASS(weapon_recoilblitz, CRecoilBlitz)

} // namespace sv / cl
