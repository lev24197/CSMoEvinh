/*
mod_base.h - CSMoE Gameplay server : Base Classes and Interfaces
Copyright (C) 2019 Moemod Yanase

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/

#ifndef MOD_BASE_H
#define MOD_BASE_H
#ifdef _WIN32
#pragma once
#endif

#include "mods.h"
#include "ruleof350.h"

#include "monsters.h"

#include <memory>
#include <string>
#include <variant>

namespace sv {

class CBaseEntity;

class CBasePlayer; // player.h

using ModConfigValue = std::variant<std::monostate, int, float, duration_t, std::string>;

inline int to_int(const ModConfigValue &v, int def = 0)
{
	if (auto p = std::get_if<int>(&v))
		return *p;
	if (auto p = std::get_if<float>(&v))
		return static_cast<int>(*p);
	return def;
}

inline duration_t to_duration(const ModConfigValue &v, duration_t def = 0s)
{
	if (auto p = std::get_if<duration_t>(&v))
		return *p;
	if (auto p = std::get_if<float>(&v))
		return duration_t(*p);
	if (auto p = std::get_if<int>(&v))
		return duration_t(static_cast<float>(*p));
	return def;
}

class IBaseMod
{
public:
	virtual ~IBaseMod() = default;

	virtual DamageTrack_e DamageTrack() { return DT_NONE; }
	virtual void InstallPlayerModStrategy(CBasePlayer *player);
	virtual float
	GetAdjustedEntityDamage(CBaseEntity *victim, entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage,
	                        int bitsDamageType) { return flDamage; }
	virtual int MaxMoney() { return 16000; }
	virtual HitBoxGroup GetAdjustedTraceAttackHitgroup(CBaseEntity *victim, entvars_t * pevAttacker, float flDamage, const Vector & vecDir, TraceResult * ptr, int bitsDamageType) { return static_cast<HitBoxGroup>(ptr->iHitgroup); }
	virtual int AddToFullPack_Post(struct entity_state_s *state, int e, edict_t *ent, edict_t *host, int hostflags, int player, unsigned char *pSet) { return 0; }
	virtual int ShouldCollide(CBaseEntity *pTouched, CBaseEntity *pOther) { return 1; }
	virtual void W_Precache() {}
	virtual bool CanChangeTeam(CBasePlayer *player, int newTeam, int oldTeam) { return true; }
	virtual bool Host_Say(edict_t *pEntity, int teamonly, const char *p) { return false; }
	virtual int OverrideGameScenarioImpl(int orig) { return orig; }
	template<typename E>
	E OverrideGameScenario(E orig) { return static_cast<E>(OverrideGameScenarioImpl(static_cast<int>(orig))); }
	virtual ModConfigValue QueryModConfig(const char *key, ModConfigValue def = {})
	{
		if (key && !strcmp(key, "MaxMoney"))
			return MaxMoney();
		return def;
	}
};

class CBaseModDefault : public CHalfLifeMultiplay, ruleof350::unique, virtual public IBaseMod
{

};

template<class CBase = CBaseModDefault>
class TBaseMod_RemoveObjects : public CBase
{
	friend BOOL _IBaseMod_RemoveObjects_IsAllowedToSpawn_impl(CHalfLifeMultiplay *mod, CBaseEntity *pEntity);
	friend void _IBaseMod_RemoveObjects_CheckMapConditions_impl(CHalfLifeMultiplay *mod);

public: // CHalfLifeMultiplay
	BOOL IsAllowedToSpawn(CBaseEntity *pEntity) override
	{
		return _IBaseMod_RemoveObjects_IsAllowedToSpawn_impl(this, pEntity);
	}
	void CheckMapConditions() override
	{
		return _IBaseMod_RemoveObjects_CheckMapConditions_impl(this);
	}

protected:
	using Base = TBaseMod_RemoveObjects;
};

template<class CBase = CBaseModDefault>
class TBaseMod_RandomSpawn : public CBase
{
	friend edict_t *_IBaseMod_RandomSpawn_GetPlayerSpawnSpot_impl(CHalfLifeMultiplay *mod, CBasePlayer *pPlayer);

public: // CHalfLifeMultiplay
	edict_t *GetPlayerSpawnSpot(CBasePlayer *pPlayer) override
	{
		return _IBaseMod_RandomSpawn_GetPlayerSpawnSpot_impl(this, pPlayer);
	}

protected:
	using Base = TBaseMod_RandomSpawn;
};

}

#endif
