/*
wpn_csnz_transcendent.cpp - CSN:Z Transcendent & Buff Legendary Weapon Series
Includes:
- weapon_buffm4        : M4A1 Dark Knight / Paladin (RMB Explosive Holy Light Rounds)
- weapon_buffak        : AK-47 Paladin / Dark Knight (RMB Piercing Shadow Rounds)
- weapon_buffaug       : AUG Guardians (RMB Auto-Lock Guardian Explosive Orbs)
- weapon_buffsg552     : SG552 Lycanthrope (RMB Feral Werewolf Claw Cleave)
- weapon_buffawp       : AWP Elven Ranger (Piercing Emerald Starlight Rail Beam)
- weapon_buffng7       : Negev NG7 Ajax (150-round MG + RMB Ajax Energy Shield)
- weapon_m95tiger      : Barrett M95 White Tiger (RMB White Tiger Spirit Strike + Fatal Guard)
- weapon_bloodhunter   : Crimson Hunter Dual Deagle (RMB Blood Meteor Barrage)
- weapon_thunderpistol : Thunder Ghost Walker (RMB Thunder Dash Shockwave + Stun)
*/

#include "wpn_csnz_common.h"

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

// ============================================================================
// 1. weapon_buffm4 — M4A1 Dark Knight / Paladin
// ============================================================================
class CBuffM4 : public LinkWeaponTemplate<CBuffM4,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M4A1>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_buffm4";
	static constexpr WeaponIdType WeaponId = WEAPON_BUFFM4;
	static constexpr const char* V_Model = "models/v_m4a1.mdl";
	static constexpr const char* P_Model = "models/p_m4a1.mdl";
	static constexpr const char* W_Model = "models/w_m4a1.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 50;
	static constexpr const auto& DefaultReloadTime = 1.9s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 242.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 200;
	};

	KnockbackData KnockBack = { 480.0f, 380.0f, 320.0f, 250.0f, 0.35f };

private:
	bool m_bHolyMode = false;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_buffm4.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_buffm4.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_buffm4.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_buffm4.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_buffm4.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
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
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2800.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		if (m_bHolyMode)
		{
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 120, 220, 255 }, 18, 2, 4);
			CSNZ_DrawBurst(tr.vecEndPos, { 120, 220, 255 }, 150.0f, false);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(52.0f, 540.0f, 1120.0f), 150.0f, 360.0f, 0.25f, DMG_ENERGYBEAM | DMG_NEVERGIB);
		}
		else
		{
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 180, 235, 255 }, 10, 1, 2);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(38.0f, 340.0f, 700.0f), 58.0f, 230.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 8, 0x78DCFF, m_bHolyMode ? 1 : 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (m_bHolyMode ? 0.22s : 0.095s);
	}

	void SecondaryAttack() override
	{
		m_bHolyMode = !m_bHolyMode;
#ifndef CLIENT_DLL
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER,
			m_bHolyMode ? "[M4A1 Dark Knight] Chế độ đạn Ánh Sáng Nổ!" : "[M4A1 Dark Knight] Chế độ liên thanh");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.45s;
	}
};

// ============================================================================
// 2. weapon_buffak — AK-47 Paladin / Dark Knight
// ============================================================================
class CBuffAK : public LinkWeaponTemplate<CBuffAK,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AK47>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_buffak";
	static constexpr WeaponIdType WeaponId = WEAPON_BUFFAK;
	static constexpr const char* V_Model = "models/v_ak47.mdl";
	static constexpr const char* P_Model = "models/p_ak47.mdl";
	static constexpr const char* W_Model = "models/w_ak47.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 50;
	static constexpr const auto& DefaultReloadTime = 1.95s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 240.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "762Nato";
		static constexpr int iMaxAmmo1 = 200;
	};

	KnockbackData KnockBack = { 500.0f, 400.0f, 340.0f, 260.0f, 0.35f };

private:
	bool m_bShadowMode = false;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_buffak.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_buffak.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_buffak.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_buffak.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_buffak.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_762nato", 80 }; }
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
		if (m_bShadowMode)
		{
			CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2600.0f, 46.0f,
				CSNZ_ScaleDamage(62.0f, 640.0f, 1320.0f), 420.0f, { 255, 50, 75 }, 20, 0.25f);
		}
		else
		{
			TraceResult tr;
			UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2800.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
			CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 255, 110, 70 }, 10, 1, 2);
			CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
				CSNZ_ScaleDamage(42.0f, 380.0f, 780.0f), 58.0f, 250.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xFF324B, m_bShadowMode ? 1 : 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + (m_bShadowMode ? 0.24s : 0.105s);
	}

	void SecondaryAttack() override
	{
		m_bShadowMode = !m_bShadowMode;
#ifndef CLIENT_DLL
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER,
			m_bShadowMode ? "[AK-47 Paladin] Chế độ đạn Xuyên Hắc Ám!" : "[AK-47 Paladin] Chế độ bắn liên thanh");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.45s;
	}
};

// ============================================================================
// 3. weapon_buffaug — AUG Guardians (Auto-Lock Guardian Orbs)
// ============================================================================
class CBuffAUG : public LinkWeaponTemplate<CBuffAUG,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AUG>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_buffaug";
	static constexpr WeaponIdType WeaponId = WEAPON_BUFFAUG;
	static constexpr const char* V_Model = "models/v_aug.mdl";
	static constexpr const char* P_Model = "models/p_aug.mdl";
	static constexpr const char* W_Model = "models/w_aug.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 50;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 242.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 200;
	};

	KnockbackData KnockBack = { 480.0f, 380.0f, 320.0f, 250.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_buffaug.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_buffaug.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_buffaug.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_buffaug.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_buffaug.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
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
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2700.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 255, 225, 110 }, 10, 1, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(39.0f, 360.0f, 740.0f), 58.0f, 240.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0xFFE16E, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.095s;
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
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 24.0f;
		CSNZProjectileConfig orb;
		orb.flSpeed = 1600.0f;
		orb.flDirectDamage = CSNZ_ScaleDamage(85.0f, 940.0f, 1950.0f);
		orb.flSplashDamage = CSNZ_ScaleDamage(80.0f, 880.0f, 1800.0f);
		orb.flSplashRadius = 215.0f;
		orb.flKnockback = 500.0f;
		orb.flHomingRadius = 560.0f;
		orb.color = { 255, 220, 80 };
		CCSNZProjectile::Create(m_pPlayer, vecSrc, gpGlobals->v_forward, orb);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 4, 0xFFDC50, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.9s;
	}
};

// ============================================================================
// 4. weapon_buffsg552 — SG552 Lycanthrope (Werewolf Claw Cleave)
// ============================================================================
class CBuffSG552 : public LinkWeaponTemplate<CBuffSG552,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_SG552>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_buffsg552";
	static constexpr WeaponIdType WeaponId = WEAPON_BUFFSG552;
	static constexpr const char* V_Model = "models/v_sg552.mdl";
	static constexpr const char* P_Model = "models/p_sg552.mdl";
	static constexpr const char* W_Model = "models/w_sg552.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 50;
	static constexpr const auto& DefaultReloadTime = 1.95s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 248.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 1;
	static constexpr int ANIM_DRAW = 2;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556Nato";
		static constexpr int iMaxAmmo1 = 200;
	};

	KnockbackData KnockBack = { 490.0f, 390.0f, 320.0f, 250.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_buffsg552.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_buffsg552.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_buffsg552.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_buffsg552.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_buffsg552.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.6s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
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
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2700.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 20.0f, tr.vecEndPos, { 110, 175, 255 }, 11, 1, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(40.0f, 370.0f, 760.0f), 60.0f, 250.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 3, 0x6EAFFF, 0, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.095s;
	}

	void SecondaryAttack() override
	{
		// Lycanthrope Feral Claw Cleave + shockwave lunge
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		CSNZ_ConeDamage(vecSrc, gpGlobals->v_forward, this, m_pPlayer,
			CSNZ_ScaleDamage(105.0f, 1220.0f, 2500.0f), 260.0f, 75.0f, 680.0f, 0.7f, DMG_SLASH | DMG_ENERGYBEAM | DMG_NEVERGIB);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 32), 240.0f, { 80, 165, 255 }, 24, 3);
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/knife_slash1.wav", VOL_NORM, ATTN_NORM);
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.1s;
	}
};

// ============================================================================
// 5. weapon_buffawp — AWP Elven Ranger (Emerald Starlight Rail Beam)
// ============================================================================
class CBuffAWP : public LinkWeaponTemplate<CBuffAWP,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AWP>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_buffawp";
	static constexpr WeaponIdType WeaponId = WEAPON_BUFFAWP;
	static constexpr const char* V_Model = "models/v_awp.mdl";
	static constexpr const char* P_Model = "models/p_awp.mdl";
	static constexpr const char* W_Model = "models/w_awp.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 15;
	static constexpr const auto& DefaultReloadTime = 2.2s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 235.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "338Magnum";
		static constexpr int iMaxAmmo1 = 60;
	};

	KnockbackData KnockBack = { 620.0f, 500.0f, 420.0f, 340.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_buffawp.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_buffawp.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_buffawp.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_buffawp.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_buffawp.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_338magnum", 125 }; }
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
		const bool bScoped = (m_pPlayer->m_iFOV < 90);
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 3800.0f, bScoped ? 68.0f : 48.0f,
			CSNZ_ScaleDamage(bScoped ? 140.0f : 105.0f, bScoped ? 1750.0f : 1220.0f, bScoped ? 3600.0f : 2500.0f),
			620.0f, { 50, 255, 165 }, bScoped ? 34 : 22, 0.55f);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x32FFA5, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.95s;
	}

	void SecondaryAttack() override
	{
		if (m_pPlayer->m_iFOV == 90)
			m_pPlayer->m_iFOV = m_pPlayer->pev->fov = 40;
		else if (m_pPlayer->m_iFOV == 40)
			m_pPlayer->m_iFOV = m_pPlayer->pev->fov = 10;
		else
			m_pPlayer->m_iFOV = m_pPlayer->pev->fov = 90;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
	}
};

// ============================================================================
// 6. weapon_buffng7 — Negev NG7 Ajax (150-round Fortress MG + Ajax Shield)
// ============================================================================
class CBuffNG7 : public LinkWeaponTemplate<CBuffNG7,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_M249>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_buffng7";
	static constexpr WeaponIdType WeaponId = WEAPON_BUFFNG7;
	static constexpr const char* V_Model = "models/v_m249.mdl";
	static constexpr const char* P_Model = "models/p_m249.mdl";
	static constexpr const char* W_Model = "models/w_m249.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "m249";
	static constexpr int MaxClip = 150;
	static constexpr const auto& DefaultReloadTime = 3.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 230.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 3;
	static constexpr int ANIM_DRAW = 4;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "556NatoBox";
		static constexpr int iMaxAmmo1 = 450;
	};

	KnockbackData KnockBack = { 500.0f, 400.0f, 340.0f, 260.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_buffng7.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_buffng7.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_buffng7.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_buffng7.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_buffng7.mdl", P_Model);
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
		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSrc + gpGlobals->v_forward * 2700.0f, dont_ignore_monsters, m_pPlayer->edict(), &tr);
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 22.0f, tr.vecEndPos, { 85, 200, 255 }, 11, 1, 2);
		CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(37.0f, 350.0f, 720.0f), 62.0f, 240.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x55C8FF, 0, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.088s;
	}

	void SecondaryAttack() override
	{
		// Activate Ajax Repulsor Barrier around wielder for 4.5s!
#ifndef CLIENT_DLL
		CSNZVortexConfig shield;
		shield.flRadius = 235.0f;
		shield.flDuration = 4.5f;
		shield.flTickInterval = 0.4f;
		shield.flTickDamage = CSNZ_ScaleDamage(28.0f, 360.0f, 750.0f);
		shield.flFinalDamage = CSNZ_ScaleDamage(75.0f, 880.0f, 1800.0f);
		shield.flPullForce = -520.0f;
		shield.flSlowDuration = 0.6f;
		shield.bFollowOwner = true;
		shield.color = { 80, 190, 255 };
		CCSNZVortexField::Create(m_pPlayer, m_pPlayer->pev->origin, shield);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Negev NG7 Ajax] Khiên Năng Lượng Ajax kích hoạt!");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 6.5s;
	}
};

// ============================================================================
// 7. weapon_m95tiger — Barrett M95 White Tiger (White Tiger Spirit + Guard)
// ============================================================================
class CM95Tiger : public LinkWeaponTemplate<CM95Tiger,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_AWP>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_m95tiger";
	static constexpr WeaponIdType WeaponId = WEAPON_M95TIGER;
	static constexpr const char* V_Model = "models/v_awp.mdl";
	static constexpr const char* P_Model = "models/p_awp.mdl";
	static constexpr const char* W_Model = "models/w_awp.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PRIMARY_WEAPON_SLOT;
	static constexpr const char* AnimExtension = "rifle";
	static constexpr int MaxClip = 20;
	static constexpr const auto& DefaultReloadTime = 2.3s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 236.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "338Magnum";
		static constexpr int iMaxAmmo1 = 80;
	};

	KnockbackData KnockBack = { 660.0f, 540.0f, 440.0f, 340.0f, 0.35f };

private:
	int m_iTigerHits = 6;
	time_point_t m_flGuardCooldown = invalid_time_point;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_m95tiger.mdl", V_Model, "models/v_m95.mdl");
		CSNZ_PrecacheModel("models/p_m95tiger.mdl", P_Model, "models/p_m95.mdl");
		CSNZ_PrecacheModel("models/w_m95tiger.mdl", W_Model, "models/w_m95.mdl");
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_m95tiger.mdl", V_Model, "models/v_m95.mdl");
		const char* szP = CSNZ_ResolveModel("models/p_m95tiger.mdl", P_Model, "models/p_m95.mdl");
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7s;
		return DefaultDeploy(szV, szP, ANIM_DRAW, AnimExtension, UseDecrement() != FALSE);
	}

	bool HasSecondaryAttack() override { return true; }
#ifndef CLIENT_DLL
	WeaponBuyAmmoConfig GetBuyAmmoConfig() override { return { "ammo_338magnum", 125 }; }

	bool OnOwnerFatalDamage(entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage) override
	{
		if (!m_pPlayer)
			return false;
		if (m_flGuardCooldown != invalid_time_point && gpGlobals->time < m_flGuardCooldown)
			return false;
		m_flGuardCooldown = gpGlobals->time + 32.0s;
		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(110.0f, 1400.0f, 2800.0f), 320.0f, 700.0f, 1.2f, DMG_BLAST | DMG_NEVERGIB);
		CSNZ_DrawBurst(m_pPlayer->pev->origin, { 220, 240, 255 }, 320.0f, true);
		m_pPlayer->pev->health = std::max(m_pPlayer->pev->health, 80.0f);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[M95 Bạch Hổ] HỘ THỂ BẠCH HỔ CHẶN ĐÒN CHÍ MẠNG!");
		return true;
	}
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
		int hits = CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 3800.0f, 52.0f,
			CSNZ_ScaleDamage(120.0f, 1450.0f, 3000.0f), 580.0f, { 220, 240, 255 }, 24, 0.45f);
		m_iTigerHits = std::min(12, m_iTigerHits + std::max(1, hits));
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xDCF0FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.78s;
	}

	void SecondaryAttack() override
	{
		if (m_iTigerHits < 4)
		{
			// Toggle scope when Tiger Spirit isn't charged
			m_pPlayer->m_iFOV = m_pPlayer->pev->fov = (m_pPlayer->m_iFOV == 90) ? 35 : 90;
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iTigerHits -= 4;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition();
		// White Tiger Spirit Roar + Giant Piercing Spectral Beam!
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 3000.0f, 95.0f,
			CSNZ_ScaleDamage(145.0f, 2100.0f, 4200.0f), 740.0f, { 235, 248, 255 }, 44, 1.1f);
		CSNZ_DrawRing(m_pPlayer->pev->origin + Vector(0, 0, 32), 280.0f, { 220, 240, 255 }, 26, 4);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[M95 Bạch Hổ] LINH HỒN BẠCH HỔ GẦM THÉT!");
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0xEBF8FF, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.8s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.4s;
	}
};

// ============================================================================
// 8. weapon_bloodhunter — Crimson Hunter (Dual Blood Deagles)
// ============================================================================
class CBloodHunter : public LinkWeaponTemplate<CBloodHunter,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_ELITE>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_bloodhunter";
	static constexpr WeaponIdType WeaponId = WEAPON_BLOODHUNTER;
	static constexpr const char* V_Model = "models/v_elite.mdl";
	static constexpr const char* P_Model = "models/p_elite.mdl";
	static constexpr const char* W_Model = "models/w_elite.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "dualpistols";
	static constexpr int MaxClip = 28;
	static constexpr const auto& DefaultReloadTime = 2.0s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 255.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 14;
	static constexpr int ANIM_DRAW = 15;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "50AE";
		static constexpr int iMaxAmmo1 = 140;
	};

	KnockbackData KnockBack = { 460.0f, 360.0f, 300.0f, 220.0f, 0.35f };

private:
	int m_iBloodStacks = 5;

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_bloodhunter.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_bloodhunter.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_bloodhunter.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_bloodhunter.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_bloodhunter.mdl", P_Model);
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
		CSNZ_DrawBeam(vecSrc + gpGlobals->v_forward * 18.0f, tr.vecEndPos, { 255, 45, 70 }, 11, 2, 3);
		int hits = CSNZ_AreaDamage(tr.vecEndPos, this, m_pPlayer,
			CSNZ_ScaleDamage(42.0f, 370.0f, 760.0f), 60.0f, 240.0f, 0.0f, DMG_BULLET | DMG_NEVERGIB);
		if (hits > 0)
			m_iBloodStacks = std::min(10, m_iBloodStacks + hits);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 2, 0xFF2D46, 1, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.14s;
	}

	void SecondaryAttack() override
	{
		if (m_iBloodStacks < 3)
		{
			PlayEmptySound();
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3s;
			return;
		}
		m_iBloodStacks -= 3;
#ifndef CLIENT_DLL
		m_pPlayer->SetAnimation(PLAYER_ATTACK1);
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecSrc = m_pPlayer->GetGunPosition() + gpGlobals->v_forward * 22.0f;
		for (int i = -1; i <= 1; ++i)
		{
			Vector vecDir = (gpGlobals->v_forward + gpGlobals->v_right * (0.1f * i)).Normalize();
			CSNZProjectileConfig crimson;
			crimson.flSpeed = 1550.0f;
			crimson.flDirectDamage = CSNZ_ScaleDamage(65.0f, 720.0f, 1480.0f);
			crimson.flSplashDamage = CSNZ_ScaleDamage(55.0f, 620.0f, 1280.0f);
			crimson.flSplashRadius = 175.0f;
			crimson.flKnockback = 420.0f;
			crimson.flHomingRadius = 420.0f;
			crimson.color = { 255, 35, 65 };
			CCSNZProjectile::Create(m_pPlayer, vecSrc, vecDir, crimson);
		}
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 8, 0xFF2341, 1, 0);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.45s;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0s;
	}
};

// ============================================================================
// 9. weapon_thunderpistol — Thunder Ghost Walker (Stealth Thunder Pistol)
// ============================================================================
class CThunderPistol : public LinkWeaponTemplate<CThunderPistol,
	TGeneralData,
	BuildTGetItemInfoFromCSW<WEAPON_DEAGLE>::template type,
	TPrecacheEvent,
	TReloadDefault,
	TWeaponIdleDefault,
	TGetDamageDefault
>
{
public:
	static constexpr const char* ClassName = "weapon_thunderpistol";
	static constexpr WeaponIdType WeaponId = WEAPON_THUNDERPISTOL;
	static constexpr const char* V_Model = "models/v_deagle.mdl";
	static constexpr const char* P_Model = "models/p_deagle.mdl";
	static constexpr const char* W_Model = "models/w_deagle.mdl";
	static constexpr const char* EventFile = "events/csnz_super.sc";
	static constexpr InventorySlotType ItemSlot = PISTOL_SLOT;
	static constexpr const char* AnimExtension = "onehanded";
	static constexpr int MaxClip = 12;
	static constexpr const auto& DefaultReloadTime = 1.7s;
	static constexpr const auto& WeaponIdleTime = 6.0s;
	static constexpr float PlayerMaxSpeed = 262.0f;
	static constexpr int ANIM_IDLE1 = 0;
	static constexpr int ANIM_RELOAD = 4;
	static constexpr int ANIM_DRAW = 5;

	struct ItemInfoData_t : Base::ItemInfoData_t
	{
		static constexpr const char* szAmmo1 = "50AE";
		static constexpr int iMaxAmmo1 = 96;
	};

	KnockbackData KnockBack = { 480.0f, 380.0f, 320.0f, 240.0f, 0.35f };

public:
	void Precache() override
	{
		Base::Precache();
		CSNZ_PrecacheModel("models/v_thunderpistol.mdl", V_Model);
		CSNZ_PrecacheModel("models/p_thunderpistol.mdl", P_Model);
		CSNZ_PrecacheModel("models/w_thunderpistol.mdl", W_Model);
	}

	BOOL Deploy() override
	{
		const char* szV = CSNZ_ResolveModel("models/v_thunderpistol.mdl", V_Model);
		const char* szP = CSNZ_ResolveModel("models/p_thunderpistol.mdl", P_Model);
		m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5s;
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
		CSNZ_PierceBeamAttack(m_pPlayer, this, vecSrc, gpGlobals->v_forward, 2400.0f, 44.0f,
			CSNZ_ScaleDamage(56.0f, 520.0f, 1080.0f), 340.0f, { 110, 215, 255 }, 16, 0.35f);
#endif
		PLAYBACK_EVENT_FULL(FEV_NOTHOST, m_pPlayer->edict(), m_usFire, 0.0f, (float*)&g_vecZero, (float*)&g_vecZero, 0.0f, 0.0f, 1, 0x6ED7FF, 1, 1);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.24s;
	}

	void SecondaryAttack() override
	{
		// Thunder Ghost Dash + Lightning Stun Nova!
#ifndef CLIENT_DLL
		UTIL_MakeVectors(m_pPlayer->pev->v_angle);
		Vector vecDash = gpGlobals->v_forward;
		vecDash.z = 0.15f;
		m_pPlayer->pev->velocity = m_pPlayer->pev->velocity + vecDash.Normalize() * 520.0f;
		CSNZ_AreaDamage(m_pPlayer->pev->origin, this, m_pPlayer,
			CSNZ_ScaleDamage(85.0f, 950.0f, 1950.0f), 250.0f, 560.0f, 1.2f, DMG_SHOCK | DMG_NEVERGIB);
		CSNZ_DrawBurst(m_pPlayer->pev->origin, { 95, 200, 255 }, 250.0f, true);
		ClientPrint(m_pPlayer->pev, HUD_PRINTCENTER, "[Thunder Ghost] LƯỚT SẤM CHOÁNG DIỆN RỘNG!");
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 4.0s;
	}
};

LINK_ENTITY_TO_CLASS(weapon_buffm4, CBuffM4)
LINK_ENTITY_TO_CLASS(weapon_buffak, CBuffAK)
LINK_ENTITY_TO_CLASS(weapon_buffaug, CBuffAUG)
LINK_ENTITY_TO_CLASS(weapon_buffsg552, CBuffSG552)
LINK_ENTITY_TO_CLASS(weapon_buffawp, CBuffAWP)
LINK_ENTITY_TO_CLASS(weapon_buffng7, CBuffNG7)
LINK_ENTITY_TO_CLASS(weapon_m95tiger, CM95Tiger)
LINK_ENTITY_TO_CLASS(weapon_bloodhunter, CBloodHunter)
LINK_ENTITY_TO_CLASS(weapon_thunderpistol, CThunderPistol)

} // namespace sv / cl
