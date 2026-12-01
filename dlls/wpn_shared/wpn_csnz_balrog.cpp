/*
wpn_csnz_balrog.cpp - CSN:Z Balrog (BCS Incendiary) Weapon Series
Includes:
- weapon_balrog1  : Balrog-I (Fiery BCS Pistol, RMB explosive flame bullet mode)
- weapon_balrog3  : Balrog-III (Rapid SMG, continuous fire triggers unlimited flame bursts)
- weapon_balrog5  : Balrog-V (Assault Rifle, 4th-shot BCS Incendiary Core blasts)
- weapon_balrog11 : Balrog-XI (Dragon Flame Auto-Shotgun, RMB BCS Dragon Cone Flame Wave)
- knife_balrog9   : Balrog-IX (Inferno Gauntlets, LMB fast punches, RMB charged Inferno Blast)
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

// ============================================================================
// 1. weapon_balrog1 — Balrog-I (BCS Fiery Pistol)
// ============================================================================
class CBalrog1 : public LinkWeaponTemplate<CBalrog1,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_DEAGLE>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_balrog1";
	static constexpr WeaponIdType WeaponId = WEAPON_BALROG1;
	static constexpr const char* V_Model = "models/v_deagle.mdl";
	static constexpr const char* P_Model = "models/p_deagle.mdl";
	static constexpr const char* W_Model = "models/w_deagle.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "onehanded";
	static constexpr int MaxClip = 10;
	static constexpr const auto& DefaultReloadTime = 1.9s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "50AE";
		static constexpr int iMaxAmmo1 = 70;
	};

	KnockbackData KnockBack = { 420.0f, 320.0f, 260.0f, 200.0f, 0.35f };

private:
	bool m_bFlameMode = false;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_balrog1.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_balrog1.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_balrog1.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_balrog1.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_balrog1.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_50ae", 40 }; }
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
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2400.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);

		if (m_bFlameMode)
		{
			m_bFlameMode = false;
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 255, 90, 20 }, 24, 3, 8);
			CSNZ_DrawBurst(tr.vecEndPos, { 255, 80, 15 }, 190.0f, true);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(85.0f, 820.0f, 1650.0f), 190.0f, 480.0f, 0.45f, DMG_BLAST | DMG_BURN | DMG_NEVERGIB);
		}
		else
		{
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 255, 145, 45 }, 10, 2, 3);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(48.0f, 340.0f, 680.0f), 55.0f, 220.0f, 0.0f, DMG_BULLET | DMG_BURN | DMG_NEVERGIB);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF6418, 1, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (m_bFlameMode ? 0.45s : 0.24s);
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		m_bFlameMode = !m_bFlameMode;
#ifndef CLIENT_DLL
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER,
			m_bFlameMode ? "[Balrog-I] Đạn nổ BCS: SẴN SÀNG!" : "[Balrog-I] Chế độ bắn thường");
		CSNZ_DrawDLight(m_pPlayer->GetGunPosition(), { 255, 95, 20 }, 18, 2);
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.45s;
	}
};

// ============================================================================
// 2. weapon_balrog3 — Balrog-III (BCS Rapid SMG)
// ============================================================================
class CBalrog3 : public LinkWeaponTemplate<CBalrog3,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_MP5N>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_balrog3";
	static constexpr WeaponIdType WeaponId = WEAPON_BALROG3;
	static constexpr const char* V_Model = "models/v_mp5.mdl";
	static constexpr const char* P_Model = "models/p_mp5.mdl";
	static constexpr const char* W_Model = "models/w_mp5.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "mp5";
	static constexpr int MaxClip = 40;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 250.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "9mm";
		static constexpr int iMaxAmmo1 = 180;
	};

	KnockbackData KnockBack = { 340.0f, 260.0f, 220.0f, 180.0f, 0.35f };

private:
	int m_iContinuousShots = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_balrog3.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_balrog3.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_balrog3.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		m_iContinuousShots = 0;
		const char* szV = CSNZ_ResolveModel("models/v_balrog3.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_balrog3.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_9mm", 20 }; }
#endif

	void PrimaryAttack() override
	{
		if (m_iClip <= 0)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.2s;
			return;
		}
		++m_iContinuousShots;
		const bool bBCSOverdrive = (m_iContinuousShots >= 15);
		// BCS Overdrive saves every 2nd bullet and triggers fiery burst!
		if (!bBCSOverdrive || (m_iContinuousShots % 2 == 0))
			--m_iClip;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2200.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);

		if (bBCSOverdrive && (m_iContinuousShots % 3 == 0))
		{
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 255, 85, 25 }, 16, 2, 5);
			CSNZ_DrawBurst(tr.vecEndPos, { 255, 90, 20 }, 135.0f, false);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(36.0f, 360.0f, 760.0f), 135.0f, 260.0f, 0.25f, DMG_BURN | DMG_NEVERGIB);
		}
		else
		{
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 255, 160, 60 }, 8, 1, 2);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(26.0f, 210.0f, 440.0f), 48.0f, 160.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xFF7020, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (bBCSOverdrive ? 0.075s : 0.092s);
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.4s;
	}

	void WeaponIdle() override
	{
		if (m_flTimeWeaponIdle <= UTIL_WeaponTimeBase())
			m_iContinuousShots = 0;
		Base::WeaponIdle();
	}
};

// ============================================================================
// 3. weapon_balrog5 — Balrog-V (BCS Assault Rifle)
// ============================================================================
class CBalrog5 : public LinkWeaponTemplate<CBalrog5,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AK47>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_balrog5";
	static constexpr WeaponIdType WeaponId = WEAPON_BALROG5;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 40;
	static constexpr const auto& DefaultReloadTime = 2.2s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 235.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 160;
	};

	KnockbackData KnockBack = { 420.0f, 340.0f, 280.0f, 220.0f, 0.35f };

private:
	int m_iShotCounter = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_balrog5.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_balrog5.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_balrog5.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		m_iShotCounter = 0;
		const char* szV = CSNZ_ResolveModel("models/v_balrog5.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_balrog5.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_556nato", 60 }; }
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
		++m_iShotCounter;
		const bool bBCSBlast = (m_iShotCounter % 4 == 0);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2800.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);

		if (bBCSBlast)
		{
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 255, 70, 15 }, 20, 3, 6);
			CSNZ_DrawBurst(tr.vecEndPos, { 255, 80, 20 }, 165.0f, true);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(62.0f, 620.0f, 1280.0f), 165.0f, 380.0f, 0.35f, DMG_BLAST | DMG_BURN | DMG_NEVERGIB);
		}
		else
		{
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 255, 130, 35 }, 10, 1, 2);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(37.0f, 300.0f, 620.0f), 55.0f, 210.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xFF5515, bBCSBlast ? 1 : 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.105s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}
};

// ============================================================================
// 4. weapon_balrog11 — Balrog-XI (Dragon Flame Auto-Shotgun)
// ============================================================================
class CBalrog11 : public LinkWeaponTemplate<CBalrog11,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_XM1014>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_balrog11";
	static constexpr WeaponIdType WeaponId = WEAPON_BALROG11;
	static constexpr const char* V_Model = "models/v_xm1014.mdl";
	static constexpr const char* P_Model = "models/p_xm1014.mdl";
	static constexpr const char* W_Model = "models/w_xm1014.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "shotgun";
	static constexpr int MaxClip = 7;
	static constexpr const auto& DefaultReloadTime = 2.1s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 236.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 6;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "buckshot";
		static constexpr int iMaxAmmo1 = 64;
	};

	KnockbackData KnockBack = { 560.0f, 440.0f, 360.0f, 280.0f, 0.4f };

private:
	int m_iBCSStacks = 4;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_balrog11.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_balrog11.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_balrog11.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_balrog11.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_balrog11.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.65s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_buckshot", 65 }; }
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
		m_iBCSStacks = std::min(7, m_iBCSStacks + 1);

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(56.0f, 490.0f, 1020.0f), 460.0f, 22.0f, 420.0f, 0.25f, DMG_BULLET | DMG_BURN | DMG_NEVERGIB);
		for (int i = -1; i <= 1; ++i)
		{
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * (0.08f * i)).Normalize();
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + vecDir * 480.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 255, 110, 25 }, 12, 2, 5);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xFF6B18, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.36s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.5s;
	}

	void SecondaryAttack() override
	{
		if (m_iBCSStacks <= 0)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		--m_iBCSStacks;

#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(95.0f, 1120.0f, 2350.0f), 540.0f, 38.0f, 680.0f, 0.65f, DMG_BLAST | DMG_BURN | DMG_NEVERGIB);
		for (int i = -2; i <= 2; ++i)
		{
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * (0.14f * i)).Normalize();
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + vecDir * 540.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 255, 55, 10 }, 24, 3, 9);
		}
		CSNZ_DrawBurst(vecSrc + gpGlobals->v_forward * 140.0f, { 255, 70, 15 }, 220.0f, true);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF380A, 1, 0);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.6s;
	}
};

// ============================================================================
// 5. knife_balrog9 — Balrog-IX (Inferno Gauntlet Melee)
// ============================================================================
class CKnifeBalrog9 : public LinkWeaponTemplate<CKnifeBalrog9,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_KNIFE>::template type
>
{
public:
	static constexpr const char* ClassName = "knife_balrog9";
	static constexpr const char* V_Model = "models/v_knife.mdl";
	static constexpr const char* P_Model = "models/p_knife.mdl";
	static constexpr const char* W_Model = "models/w_knife.mdl";
	static constexpr int MaxClip = -1;
	static constexpr InventorySlotType ItemSlot = KNIFE_SLOT;
	static constexpr const char* AnimExtension = "knife";
	static constexpr float PlayerMaxSpeed = 258.0f;

	KnockbackData KnockBack = { 540.0f, 420.0f, 360.0f, 280.0f, 0.5f };

private:
	int m_iPunchStep = 0;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_balrog9.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_balrog9.mdl", P_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_balrog9.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_balrog9.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		return DefaultDeploy(szV, szP, 3, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }

	void PrimaryAttack() override
	{
		m_iPunchStep = (m_iPunchStep + 1) & 1;
		SendWeaponAnim(m_iPunchStep ? 6 : 7, UseDecrement() != FALSE);
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		int hits = CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(65.0f, 520.0f, 1080.0f), 115.0f, 65.0f, 340.0f, 0.25f, DMG_CLUB | DMG_BURN | DMG_NEVERGIB);
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, hits > 0 ? "weapons/knife_hit1.wav" : "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM);
		if (hits > 0)
			CSNZ_DrawDLight(vecSrc + gpGlobals->v_forward * 60.0f, { 255, 85, 20 }, 24, 2);
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.32s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.4s;
	}

	void SecondaryAttack() override
	{
		SendWeaponAnim(4, UseDecrement() != FALSE);
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecCenter = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 95.0f;
		CSNZ_AreaDamage(vecCenter, this, m_pPlayer,
			CSNZ_ScaleDamage(115.0f, 1280.0f, 2600.0f), 210.0f, 650.0f, 0.7f, DMG_BLAST | DMG_BURN | DMG_NEVERGIB);
		CSNZ_DrawBurst(vecCenter, { 255, 65, 15 }, 210.0f, true);
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/debris1.wav", VOL_NORM, ATTN_NORM);
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.85s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.05s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_balrog1, CBalrog1)
LINK_ENTITY_TO_CLASS(weapon_balrog3, CBalrog3)
LINK_ENTITY_TO_CLASS(weapon_balrog5, CBalrog5)
LINK_ENTITY_TO_CLASS(weapon_balrog11, CBalrog11)
LINK_ENTITY_TO_CLASS(knife_balrog9, CKnifeBalrog9)

} // namespace sv / cl
