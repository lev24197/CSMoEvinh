/*
csnz_projectiles.cpp - Server-side projectile & persistent vortex/barrier entities
for CSN:Z 2020-2026 Super Weapons in CSMoE.
*/

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "weapons.h"
#include "wpn_shared/wpn_csnz_common.h"

namespace sv {

LINK_ENTITY_TO_CLASS(csnz_projectile, CCSNZProjectile)
LINK_ENTITY_TO_CLASS(csnz_vortex_field, CCSNZVortexField)

CCSNZProjectile* CCSNZProjectile::Create(CBasePlayer* pOwner, const Vector& vecOrigin, const Vector& vecDir, const CSNZProjectileConfig& cfg)
{
	if (!pOwner)
		return nullptr;

	edict_t* pent = CREATE_NAMED_ENTITY(MAKE_STRING("csnz_projectile"));
	if (FNullEnt(pent))
		return nullptr;

	CCSNZProjectile* pProj = static_cast<CCSNZProjectile*>(Instance(pent));
	if (!pProj)
		return nullptr;

	pProj->m_cfg = cfg;
	pProj->m_hOwner = pOwner;
	pProj->pev->owner = pOwner->edict();
	pProj->pev->origin = vecOrigin;
	Vector vecNorm = vecDir.Length() > 0.01f ? vecDir.Normalize() : Vector(1, 0, 0);
	pProj->pev->angles = UTIL_VecToAngles(vecNorm);
	pProj->pev->velocity = vecNorm * cfg.flSpeed;
	pProj->m_vecLastPos = vecOrigin;
	pProj->m_iPierceCount = 0;
	pProj->Spawn();
	return pProj;
}

void CCSNZProjectile::Precache()
{
	CSNZ_PrecacheModel(m_cfg.szModelPreferred, "sprites/laserdot.spr");
	CSNZ_PrecacheSound(m_cfg.szSoundExplode, "weapons/debris1.wav");
}

void CCSNZProjectile::Spawn()
{
	Precache();
	const char* szModel = CSNZ_ResolveModel(m_cfg.szModelPreferred, "sprites/laserdot.spr");
	SET_MODEL(ENT(pev), szModel);
	pev->rendermode = kRenderTransAdd;
	pev->renderamt = 255.0f;
	pev->rendercolor = Vector((float)m_cfg.color.r, (float)m_cfg.color.g, (float)m_cfg.color.b);
	pev->scale = 0.8f;
	pev->solid = SOLID_TRIGGER;
	pev->movetype = MOVETYPE_FLYMISSILE;
	UTIL_SetSize(pev, Vector(-6, -6, -6), Vector(6, 6, 6));
	UTIL_SetOrigin(pev, pev->origin);

	m_flDieTime = gpGlobals->time + duration_t(m_cfg.flLifeTime);
	m_flLastTrailTime = gpGlobals->time;

	SetThink(&CCSNZProjectile::FlyThink);
	SetTouch(&CCSNZProjectile::OnTouch);
	pev->nextthink = gpGlobals->time + 0.03s;
}

void CCSNZProjectile::FlyThink()
{
	CBasePlayer* pOwner = static_cast<CBasePlayer*>(static_cast<CBaseEntity*>(m_hOwner));
	if (!pOwner || !pOwner->IsAlive() || gpGlobals->time >= m_flDieTime)
	{
		Detonate(pev->origin);
		return;
	}

	// Homing guidance toward nearest enemy
	if (m_cfg.flHomingRadius > 0.0f)
	{
		Vector vecDir = pev->velocity.Length() > 1.0f ? pev->velocity.Normalize() : Vector(1, 0, 0);
		CBaseEntity* pTarget = CSNZ_FindAutoAimTarget(pOwner, pev->origin, vecDir, m_cfg.flHomingRadius, 75.0f);
		if (pTarget)
		{
			Vector vecDesired = (pTarget->BodyTarget(pev->origin) - pev->origin).Normalize();
			Vector vecNewDir = (vecDir + vecDesired * (m_cfg.flHomingTurnRate * 0.04f)).Normalize();
			pev->velocity = vecNewDir * m_cfg.flSpeed;
			pev->angles = UTIL_VecToAngles(vecNewDir);
		}
	}

	// Draw energy ribbon trail
	if (gpGlobals->time >= m_flLastTrailTime + 0.04s)
	{
		CSNZ_DrawBeam(m_vecLastPos, pev->origin, m_cfg.color, 14, 2, 4);
		m_vecLastPos = pev->origin;
		m_flLastTrailTime = gpGlobals->time;
	}

	pev->nextthink = gpGlobals->time + 0.03s;
}

void CCSNZProjectile::OnTouch(CBaseEntity* pOther)
{
	if (!pOther || pOther->edict() == pev->owner)
		return;

	CBasePlayer* pOwner = static_cast<CBasePlayer*>(static_cast<CBaseEntity*>(m_hOwner));
	if (!pOwner)
	{
		UTIL_Remove(this);
		return;
	}

	if (pOther->IsBSPModel())
	{
		Detonate(pev->origin);
		return;
	}

	if (!CSNZ_IsValidEnemy(pOwner, pOther))
		return;

	ClearMultiDamage();
	pOther->TakeDamage(pev, pOwner->pev, m_cfg.flDirectDamage, DMG_ENERGYBEAM | DMG_NEVERGIB);
	ApplyMultiDamage(pev, pOwner->pev);
	CSNZ_ApplyKnockbackAndSlow(pOther, pev->velocity, m_cfg.flKnockback, m_cfg.flSlowDuration);

	if (m_cfg.bPiercing && m_iPierceCount < 6)
	{
		++m_iPierceCount;
		CSNZ_DrawBurst(pev->origin, m_cfg.color, 85.0f, false);
		return;
	}

	// Split into homing shards on hit (e.g. Freezeburn Twin Arms Ice Spike)
	if (m_cfg.iSplitCount > 0)
	{
		CSNZProjectileConfig shardCfg = m_cfg;
		shardCfg.iSplitCount = 0;
		shardCfg.bSpawnVortexOnHit = false;
		shardCfg.flDirectDamage = m_cfg.flSplitDamage;
		shardCfg.flSplashDamage = m_cfg.flSplitDamage * 0.65f;
		shardCfg.flSplashRadius = 90.0f;
		shardCfg.flSpeed = 1250.0f;
		shardCfg.flLifeTime = 1.4f;
		shardCfg.flHomingRadius = 520.0f;
		shardCfg.flHomingTurnRate = 14.0f;

		for (int i = 0; i < m_cfg.iSplitCount; ++i)
		{
			float flAngle = (float)i * (2.0f * (float)M_PI / (float)m_cfg.iSplitCount);
			Vector vecShardDir(cosf(flAngle), sinf(flAngle), 0.25f);
			CCSNZProjectile::Create(pOwner, pev->origin + vecShardDir * 24.0f, vecShardDir, shardCfg);
		}
	}

	Detonate(pev->origin);
}

void CCSNZProjectile::Detonate(const Vector& vecPos)
{
	CBasePlayer* pOwner = static_cast<CBasePlayer*>(static_cast<CBaseEntity*>(m_hOwner));
	if (pOwner)
	{
		if (m_cfg.flSplashDamage > 0.0f && m_cfg.flSplashRadius > 0.0f)
		{
			CSNZ_AreaDamage(vecPos, this, pOwner, m_cfg.flSplashDamage, m_cfg.flSplashRadius,
				m_cfg.flKnockback, m_cfg.flSlowDuration, DMG_BLAST | DMG_NEVERGIB, false);
		}
		CSNZ_DrawBurst(vecPos, m_cfg.color, std::max(m_cfg.flSplashRadius, 100.0f), true);

		const char* szSnd = CSNZ_ResolveSound(m_cfg.szSoundExplode, "weapons/debris1.wav");
		EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, szSnd, VOL_NORM, ATTN_NORM, 0, PITCH_NORM);

		if (m_cfg.bSpawnVortexOnHit)
		{
			CSNZVortexConfig vCfg;
			vCfg.flRadius = m_cfg.flVortexRadius;
			vCfg.flDuration = m_cfg.flVortexDuration;
			vCfg.flTickDamage = m_cfg.flVortexTickDamage;
			vCfg.flFinalDamage = m_cfg.flVortexTickDamage * 3.2f;
			vCfg.flPullForce = m_cfg.flVortexPullForce;
			vCfg.flSlowDuration = m_cfg.flSlowDuration;
			vCfg.color = m_cfg.color;
			CCSNZVortexField::Create(pOwner, vecPos, vCfg);
		}
	}

	SetThink(nullptr);
	SetTouch(nullptr);
	pev->effects |= EF_NODRAW;
	UTIL_Remove(this);
}

// ============================================================================
// CCSNZVortexField (Black Hole / Tornado / Archangel Pillars / Defense Barrier)
// ============================================================================

CCSNZVortexField* CCSNZVortexField::Create(CBasePlayer* pOwner, const Vector& vecOrigin, const CSNZVortexConfig& cfg)
{
	if (!pOwner)
		return nullptr;

	edict_t* pent = CREATE_NAMED_ENTITY(MAKE_STRING("csnz_vortex_field"));
	if (FNullEnt(pent))
		return nullptr;

	CCSNZVortexField* pField = static_cast<CCSNZVortexField*>(Instance(pent));
	if (!pField)
		return nullptr;

	pField->m_cfg = cfg;
	pField->m_hOwner = pOwner;
	pField->pev->owner = pOwner->edict();
	pField->pev->origin = vecOrigin;
	pField->Spawn();
	return pField;
}

void CCSNZVortexField::Precache()
{
	PRECACHE_MODEL("sprites/laserdot.spr");
}

void CCSNZVortexField::Spawn()
{
	Precache();
	SET_MODEL(ENT(pev), "sprites/laserdot.spr");
	pev->rendermode = kRenderTransAdd;
	pev->renderamt = 200.0f;
	pev->rendercolor = Vector((float)m_cfg.color.r, (float)m_cfg.color.g, (float)m_cfg.color.b);
	pev->solid = SOLID_NOT;
	pev->movetype = MOVETYPE_NONE;
	UTIL_SetOrigin(pev, pev->origin);

	m_flEndTime = gpGlobals->time + duration_t(m_cfg.flDuration);
	SetThink(&CCSNZVortexField::FieldThink);
	pev->nextthink = gpGlobals->time + 0.05s;
}

void CCSNZVortexField::FieldThink()
{
	CBasePlayer* pOwner = static_cast<CBasePlayer*>(static_cast<CBaseEntity*>(m_hOwner));
	if (!pOwner || !pOwner->IsAlive())
	{
		SetThink(nullptr);
		UTIL_Remove(this);
		return;
	}

	if (m_cfg.bFollowOwner)
	{
		pev->origin = pOwner->pev->origin;
		UTIL_SetOrigin(pev, pev->origin);
	}

	if (gpGlobals->time >= m_flEndTime)
	{
		if (m_cfg.flFinalDamage > 0.0f)
		{
			CSNZ_AreaDamage(pev->origin, this, pOwner, m_cfg.flFinalDamage, m_cfg.flRadius * 1.15f,
				360.0f, m_cfg.flSlowDuration, DMG_BLAST | DMG_NEVERGIB, false);
			CSNZ_DrawBurst(pev->origin, m_cfg.color, m_cfg.flRadius * 1.15f, true);
		}
		SetThink(nullptr);
		UTIL_Remove(this);
		return;
	}

	bool bPull = m_cfg.flPullForce > 0.0f;
	float flForce = fabsf(m_cfg.flPullForce);
	int iHits = CSNZ_AreaDamage(pev->origin, this, pOwner, m_cfg.flTickDamage, m_cfg.flRadius,
		flForce, m_cfg.flSlowDuration, DMG_ENERGYBEAM | DMG_NEVERGIB, bPull);

	// Visual pulse ring
	CSNZ_DrawRing(pev->origin, m_cfg.flRadius, m_cfg.color, 16, 3);
	CSNZ_DrawDLight(pev->origin, m_cfg.color, 26, 3);

	if (m_cfg.bSkyPillars)
	{
		Vector vecSky = pev->origin + Vector(RANDOM_FLOAT(-80, 80), RANDOM_FLOAT(-80, 80), 420.0f);
		Vector vecGround = Vector(vecSky.x, vecSky.y, pev->origin.z - 24.0f);
		CSNZ_DrawBeam(vecSky, vecGround, m_cfg.color, 36, 3, 12);
	}
	else if (iHits > 0 && m_cfg.bFollowOwner)
	{
		// Defensive barrier flash when striking nearby enemy
		CSNZ_DrawRing(pev->origin + Vector(0, 0, 24), m_cfg.flRadius * 0.8f, m_cfg.color, 22, 2);
	}

	pev->nextthink = gpGlobals->time + duration_t(m_cfg.flTickInterval);
}

} // namespace sv
