/*
wpn_csnz_common.h - Shared CSN:Z 2020-2026 Super Weapon Framework for CSMoE
Provides safe asset fallback (prefers authentic Nexon CSN:Z models/sounds/sprites
when installed, seamlessly falls back to stock CSMoE/CS1.6 assets otherwise),
mode-aware damage scaling, auto-aim target acquisition, colored GoldSrc beam/ring
VFX, AoE/cone/piercing attacks, fatal-damage defense guards, and reusable
super-weapon projectile/vortex entities.
*/

#pragma once

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "weapons.h"
#include "weapons/WeaponTemplate.hpp"
#include "weapons/KnifeAttack.h"

#ifndef CLIENT_DLL
#include "gamemode/mods.h"
#include "gamemode/mod_zb1.h"
#endif

#include <cmath>
#include <algorithm>
#include <vector>
#include <string>
#include <unordered_map>

#ifdef CLIENT_DLL
namespace cl {
#else
namespace sv {
#endif

struct CSNZColor
{
	int r, g, b;
};

// Smart asset resolvers: prefer genuine Nexon CSN:Z models/sounds/sprites when
// present on device, otherwise fall back cleanly to guaranteed stock assets.
inline bool CSNZ_FileExists(const char* szPath)
{
	if (!szPath || !szPath[0])
		return false;

	static std::unordered_map<std::string, bool> s_cache;
	auto it = s_cache.find(szPath);
	if (it != s_cache.end())
		return it->second;

	bool bExists = false;
#ifndef CLIENT_DLL
	bExists = GET_FILE_SIZE(szPath) > 0;
#else
	int iLen = 0;
	auto* pBuf = gEngfuncs.COM_LoadFile(const_cast<char*>(szPath), 5, &iLen);
	if (pBuf)
	{
		bExists = (iLen > 0);
		gEngfuncs.COM_FreeFile(pBuf);
	}
#endif
	s_cache.emplace(szPath, bExists);
	return bExists;
}

inline const char* CSNZ_ResolveModel(const char* szPreferred, const char* szFallback, const char* szAlt = nullptr)
{
	if (szPreferred && szPreferred[0] && CSNZ_FileExists(szPreferred))
		return szPreferred;
	if (szAlt && szAlt[0] && CSNZ_FileExists(szAlt))
		return szAlt;
	return szFallback;
}

inline const char* CSNZ_ResolveSound(const char* szPreferred, const char* szFallback)
{
	if (szPreferred && szPreferred[0])
	{
		char szFull[128];
		snprintf(szFull, sizeof(szFull), "sound/%s", szPreferred);
		if (CSNZ_FileExists(szFull))
			return szPreferred;
	}
	return szFallback;
}

inline int CSNZ_PrecacheModel(const char* szPreferred, const char* szFallback, const char* szAlt = nullptr)
{
	const char* szChosen = CSNZ_ResolveModel(szPreferred, szFallback, szAlt);
	return PRECACHE_MODEL(szChosen);
}

inline const char* CSNZ_PrecacheSound(const char* szPreferred, const char* szFallback)
{
	const char* szChosen = CSNZ_ResolveSound(szPreferred, szFallback);
	PRECACHE_SOUND(szChosen);
	return szChosen;
}

inline float CSNZ_ScaleDamage(float flNormal, float flZB, float flZBS)
{
#ifndef CLIENT_DLL
	if (g_pModRunning)
	{
		if (g_pModRunning->DamageTrack() == DT_ZBS)
			return flZBS;
		if (g_pModRunning->DamageTrack() == DT_ZB)
			return flZB;
	}
#endif
	return flNormal;
}

#ifndef CLIENT_DLL

inline bool CSNZ_IsValidEnemy(CBasePlayer* pAttacker, CBaseEntity* pTarget)
{
	if (!pAttacker || !pTarget || pTarget == pAttacker)
		return false;
	if (pTarget->pev->takedamage == DAMAGE_NO || pTarget->pev->deadflag != DEAD_NO || pTarget->pev->health <= 0.0f)
		return false;
	if (pTarget->IsDormant() || pTarget->IsBSPModel())
		return false;
	if (pTarget->IsPlayer())
	{
		CBasePlayer* pVictim = static_cast<CBasePlayer*>(pTarget);
		if (!pVictim->IsAlive())
			return false;
		if (g_pGameRules && !g_pGameRules->FPlayerCanTakeDamage(pVictim, pAttacker))
			return false;
	}
	return true;
}

inline void CSNZ_DrawBeam(const Vector& vecStart, const Vector& vecEnd, CSNZColor col, int iWidth = 18, int iLifeTenths = 2, int iNoise = 6)
{
	MESSAGE_BEGIN(MSG_BROADCAST, SVC_TEMPENTITY);
	WRITE_BYTE(TE_BEAMPOINTS);
	WRITE_COORD(vecStart.x);
	WRITE_COORD(vecStart.y);
	WRITE_COORD(vecStart.z);
	WRITE_COORD(vecEnd.x);
	WRITE_COORD(vecEnd.y);
	WRITE_COORD(vecEnd.z);
	WRITE_SHORT(g_sModelIndexLaser);
	WRITE_BYTE(0);
	WRITE_BYTE(30);
	WRITE_BYTE(iLifeTenths);
	WRITE_BYTE(iWidth);
	WRITE_BYTE(iNoise);
	WRITE_BYTE(col.r);
	WRITE_BYTE(col.g);
	WRITE_BYTE(col.b);
	WRITE_BYTE(240);
	WRITE_BYTE(25);
	MESSAGE_END();
}

inline void CSNZ_DrawRing(const Vector& vecOrigin, float flRadius, CSNZColor col, int iWidth = 22, int iLifeTenths = 4)
{
	MESSAGE_BEGIN(MSG_BROADCAST, SVC_TEMPENTITY);
	WRITE_BYTE(TE_BEAMCYLINDER);
	WRITE_COORD(vecOrigin.x);
	WRITE_COORD(vecOrigin.y);
	WRITE_COORD(vecOrigin.z);
	WRITE_COORD(vecOrigin.x);
	WRITE_COORD(vecOrigin.y);
	WRITE_COORD(vecOrigin.z + flRadius);
	WRITE_SHORT(g_sModelIndexLaser);
	WRITE_BYTE(0);
	WRITE_BYTE(0);
	WRITE_BYTE(iLifeTenths);
	WRITE_BYTE(iWidth);
	WRITE_BYTE(0);
	WRITE_BYTE(col.r);
	WRITE_BYTE(col.g);
	WRITE_BYTE(col.b);
	WRITE_BYTE(230);
	WRITE_BYTE(0);
	MESSAGE_END();
}

inline void CSNZ_DrawDLight(const Vector& vecOrigin, CSNZColor col, int iRadius = 24, int iLifeTenths = 3)
{
	MESSAGE_BEGIN(MSG_BROADCAST, SVC_TEMPENTITY);
	WRITE_BYTE(TE_DLIGHT);
	WRITE_COORD(vecOrigin.x);
	WRITE_COORD(vecOrigin.y);
	WRITE_COORD(vecOrigin.z);
	WRITE_BYTE(iRadius);
	WRITE_BYTE(col.r);
	WRITE_BYTE(col.g);
	WRITE_BYTE(col.b);
	WRITE_BYTE(iLifeTenths);
	WRITE_BYTE(40);
	MESSAGE_END();
}

inline void CSNZ_DrawBurst(const Vector& vecOrigin, CSNZColor col, float flRingRadius = 110.0f, bool bExplosionSprite = true)
{
	if (bExplosionSprite)
	{
		MESSAGE_BEGIN(MSG_BROADCAST, SVC_TEMPENTITY);
		WRITE_BYTE(TE_EXPLOSION);
		WRITE_COORD(vecOrigin.x);
		WRITE_COORD(vecOrigin.y);
		WRITE_COORD(vecOrigin.z);
		WRITE_SHORT(g_sModelIndexFireball);
		WRITE_BYTE(16);
		WRITE_BYTE(25);
		WRITE_BYTE(TE_EXPLFLAG_NOSOUND);
		MESSAGE_END();
	}
	CSNZ_DrawRing(vecOrigin, flRingRadius, col, 18, 3);
	CSNZ_DrawDLight(vecOrigin, col, 28, 3);
}

inline void CSNZ_ApplyKnockbackAndSlow(CBaseEntity* pTarget, const Vector& vecPushDir, float flForce, float flSlowDurationSec = 0.0f, float flSlowFactor = 0.55f)
{
	if (!pTarget || pTarget->IsBSPModel())
		return;
	if (flForce != 0.0f)
	{
		Vector vecDir = vecPushDir;
		if (vecDir.Length() > 0.01f)
		{
			vecDir = vecDir.Normalize();
			pTarget->pev->velocity = pTarget->pev->velocity + vecDir * flForce;
			if (flForce > 160.0f)
				pTarget->pev->velocity.z = std::max(pTarget->pev->velocity.z, 120.0f);
		}
	}
	if (flSlowDurationSec > 0.0f && pTarget->IsPlayer())
	{
		CBasePlayer* pVictim = static_cast<CBasePlayer*>(pTarget);
		pVictim->pev->velocity = pVictim->pev->velocity * flSlowFactor;
		if (pVictim->m_bIsZombie && pVictim->m_pModStrategy)
		{
			auto pStrategy = dynamic_cast<CPlayerModStrategy_ZB1*>(pVictim->m_pModStrategy.get());
			if (pStrategy)
				pStrategy->SetStunSpeedTime(duration_t(flSlowDurationSec), 120.0f * flSlowFactor);
		}
	}
}

// Find best auto-aim target in front FOV cone (authentic CSN:Z 2021-2026 mechanic)
inline CBaseEntity* CSNZ_FindAutoAimTarget(CBasePlayer* pAttacker, const Vector& vecSrc, const Vector& vecForward, float flMaxRange, float flHalfAngleDeg)
{
	const float flMinDot = cosf(flHalfAngleDeg * (float)(M_PI / 180.0));
	CBaseEntity* pBest = nullptr;
	float flBestScore = 1e9f;

	CBaseEntity* pEnt = nullptr;
	while ((pEnt = UTIL_FindEntityInSphere(pEnt, vecSrc, flMaxRange)) != nullptr)
	{
		if (!CSNZ_IsValidEnemy(pAttacker, pEnt))
			continue;
		Vector vecSpot = pEnt->BodyTarget(vecSrc);
		Vector vecDelta = vecSpot - vecSrc;
		float flDist = vecDelta.Length();
		if (flDist < 1.0f || flDist > flMaxRange)
			continue;
		float flDot = DotProduct(vecDelta / flDist, vecForward);
		if (flDot < flMinDot)
			continue;

		TraceResult tr;
		UTIL_TraceLine(vecSrc, vecSpot, dont_ignore_monsters, pAttacker->edict(), &tr);
		if (tr.flFraction < 1.0f && tr.pHit != pEnt->edict())
			continue;

		float flScore = flDist * (2.0f - flDot);
		if (flScore < flBestScore)
		{
			flBestScore = flScore;
			pBest = pEnt;
		}
	}
	return pBest;
}

// Radial AoE damage with optional push (>0) or inward pull (<0) & frost slow
inline int CSNZ_AreaDamage(const Vector& vecOrigin, CBaseEntity* pInflictor, CBasePlayer* pAttacker,
	float flDamage, float flRadius, float flKnockback = 250.0f, float flSlowSec = 0.0f,
	int bitsDamageType = DMG_BULLET | DMG_NEVERGIB, bool bPullInward = false)
{
	if (!pAttacker)
		return 0;
	entvars_t* pevInf = pInflictor ? pInflictor->pev : pAttacker->pev;
	int iHits = 0;

	CBaseEntity* pEnt = nullptr;
	while ((pEnt = UTIL_FindEntityInSphere(pEnt, vecOrigin, flRadius)) != nullptr)
	{
		if (!CSNZ_IsValidEnemy(pAttacker, pEnt))
			continue;
		Vector vecSpot = pEnt->BodyTarget(vecOrigin);
		float flDist = (vecSpot - vecOrigin).Length();
		float flScale = 1.0f - 0.35f * (flDist / std::max(flRadius, 1.0f));
		flScale = std::max(0.55f, flScale);

		TraceResult tr;
		UTIL_TraceLine(vecOrigin, vecSpot, ignore_monsters, pAttacker->edict(), &tr);
		if (tr.flFraction < 0.9f)
			continue;

		ClearMultiDamage();
		pEnt->TakeDamage(pevInf, pAttacker->pev, flDamage * flScale, bitsDamageType);
		ApplyMultiDamage(pevInf, pAttacker->pev);

		Vector vecDir = bPullInward ? (vecOrigin - vecSpot) : (vecSpot - vecOrigin);
		CSNZ_ApplyKnockbackAndSlow(pEnt, vecDir, flKnockback, flSlowSec);
		++iHits;
	}
	return iHits;
}

// Directional cone damage (melee cleaves, flamethrower jets, rear-cone splashes)
inline int CSNZ_ConeDamage(const Vector& vecOrigin, const Vector& vecForward, CBaseEntity* pInflictor, CBasePlayer* pAttacker,
	float flDamage, float flRange, float flHalfAngleDeg, float flKnockback = 260.0f, float flSlowSec = 0.0f,
	int bitsDamageType = DMG_BULLET | DMG_NEVERGIB)
{
	if (!pAttacker)
		return 0;
	const float flMinDot = cosf(flHalfAngleDeg * (float)(M_PI / 180.0));
	entvars_t* pevInf = pInflictor ? pInflictor->pev : pAttacker->pev;
	int iHits = 0;

	CBaseEntity* pEnt = nullptr;
	while ((pEnt = UTIL_FindEntityInSphere(pEnt, vecOrigin, flRange)) != nullptr)
	{
		if (!CSNZ_IsValidEnemy(pAttacker, pEnt))
			continue;
		Vector vecSpot = pEnt->BodyTarget(vecOrigin);
		Vector vecDelta = vecSpot - vecOrigin;
		float flDist = vecDelta.Length();
		if (flDist < 0.5f)
			continue;
		if (flHalfAngleDeg < 179.0f && DotProduct(vecDelta / flDist, vecForward) < flMinDot)
			continue;

		TraceResult tr;
		UTIL_TraceLine(vecOrigin, vecSpot, ignore_monsters, pAttacker->edict(), &tr);
		if (tr.flFraction < 0.9f)
			continue;

		ClearMultiDamage();
		pEnt->TakeDamage(pevInf, pAttacker->pev, flDamage, bitsDamageType);
		ApplyMultiDamage(pevInf, pAttacker->pev);

		CSNZ_ApplyKnockbackAndSlow(pEnt, vecDelta, flKnockback, flSlowSec);
		++iHits;
	}
	return iHits;
}

// Piercing high-energy ray/lance beam hitting all enemies along line
inline int CSNZ_PierceBeamAttack(CBasePlayer* pAttacker, CBaseEntity* pInflictor, const Vector& vecSrc, const Vector& vecDir,
	float flRange, float flBeamRadius, float flDamage, float flKnockback, CSNZColor col,
	int iBeamWidth = 26, float flSlowSec = 0.0f, Vector* pOutEnd = nullptr)
{
	TraceResult trWall;
	Vector vecMaxEnd = vecSrc + vecDir * flRange;
	UTIL_TraceLine(vecSrc, vecMaxEnd, ignore_monsters, pAttacker->edict(), &trWall);
	Vector vecEnd = trWall.vecEndPos;
	if (pOutEnd)
		*pOutEnd = vecEnd;

	CSNZ_DrawBeam(vecSrc, vecEnd, col, iBeamWidth, 4, 8);
	CSNZ_DrawBurst(vecEnd, col, 120.0f, true);

	float flLen = (vecEnd - vecSrc).Length();
	Vector vecMid = (vecSrc + vecEnd) * 0.5f;
	entvars_t* pevInf = pInflictor ? pInflictor->pev : pAttacker->pev;
	int iHits = 0;

	CBaseEntity* pEnt = nullptr;
	while ((pEnt = UTIL_FindEntityInSphere(pEnt, vecMid, flLen * 0.5f + flBeamRadius + 64.0f)) != nullptr)
	{
		if (!CSNZ_IsValidEnemy(pAttacker, pEnt))
			continue;
		Vector vecSpot = pEnt->BodyTarget(vecSrc);
		Vector vecToEnt = vecSpot - vecSrc;
		float flProj = DotProduct(vecToEnt, vecDir);
		if (flProj < 0.0f || flProj > flLen + 32.0f)
			continue;
		Vector vecClosest = vecSrc + vecDir * flProj;
		if ((vecSpot - vecClosest).Length() > flBeamRadius + 36.0f)
			continue;

		ClearMultiDamage();
		pEnt->TakeDamage(pevInf, pAttacker->pev, flDamage, DMG_ENERGYBEAM | DMG_NEVERGIB);
		ApplyMultiDamage(pevInf, pAttacker->pev);
		CSNZ_ApplyKnockbackAndSlow(pEnt, vecDir, flKnockback, flSlowSec);
		++iHits;
	}
	return iHits;
}

// Reusable super-weapon flying projectile entity (homing / piercing / splitting / vortex-spawning)
struct CSNZProjectileConfig
{
	float flSpeed = 1400.0f;
	float flDirectDamage = 80.0f;
	float flSplashDamage = 120.0f;
	float flSplashRadius = 170.0f;
	float flKnockback = 320.0f;
	float flSlowDuration = 0.0f;
	float flLifeTime = 3.0f;
	float flHomingRadius = 0.0f;       // >0 enables homing steering
	float flHomingTurnRate = 8.0f;
	bool bPiercing = false;            // passes through enemies instead of dying on first hit
	int iSplitCount = 0;               // >0 spawns homing shards on hit (e.g. Freezeburn Twin Arms)
	float flSplitDamage = 60.0f;
	bool bSpawnVortexOnHit = false;    // spawns CCSNZVortexField on impact (Black Hole / Storm)
	float flVortexRadius = 240.0f;
	float flVortexDuration = 2.6f;
	float flVortexTickDamage = 65.0f;
	float flVortexPullForce = 280.0f;
	CSNZColor color = { 80, 200, 255 };
	const char* szModelPreferred = nullptr;
	const char* szSoundExplode = "weapons/hegrenade-1.wav";
};

class CCSNZProjectile : public CBaseEntity
{
public:
	static CCSNZProjectile* Create(CBasePlayer* pOwner, const Vector& vecOrigin, const Vector& vecDir, const CSNZProjectileConfig& cfg);
	void Spawn() override;
	void Precache() override;
	void EXPORT FlyThink();
	void EXPORT OnTouch(CBaseEntity* pOther);

private:
	void Detonate(const Vector& vecPos);
	CSNZProjectileConfig m_cfg;
	EHANDLE m_hOwner;
	time_point_t m_flDieTime;
	time_point_t m_flLastTrailTime;
	Vector m_vecLastPos;
	int m_iPierceCount;
};

// Reusable persistent field entity (Black Hole / Tornado / Archangel Orbital / Orbiting Defense Barrier)
struct CSNZVortexConfig
{
	float flRadius = 250.0f;
	float flTickInterval = 0.25f;
	float flTickDamage = 75.0f;
	float flFinalDamage = 260.0f;
	float flDuration = 3.2f;
	float flPullForce = 260.0f;       // positive = pull inward; negative = push outward
	float flSlowDuration = 0.4f;
	bool bFollowOwner = false;        // true = barrier/wind-spirit follows owner even when weapon switched!
	bool bSkyPillars = false;         // true = Sandalphon vertical heavenly beams
	CSNZColor color = { 160, 80, 255 };
};

class CCSNZVortexField : public CBaseEntity
{
public:
	static CCSNZVortexField* Create(CBasePlayer* pOwner, const Vector& vecOrigin, const CSNZVortexConfig& cfg);
	void Spawn() override;
	void Precache() override;
	void EXPORT FieldThink();

private:
	CSNZVortexConfig m_cfg;
	EHANDLE m_hOwner;
	time_point_t m_flEndTime;
};

#endif // !CLIENT_DLL

} // namespace sv / cl
