/*
zb1_zclass.h - CSMoE Gameplay server : zombie class for zb1
Copyright (C) 2018 Moemod Hyakuya

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/

#ifndef PROJECT_ZB1_ZCLASS_H
#define PROJECT_ZB1_ZCLASS_H

#include "player/player_mod_strategy.h"

namespace sv {

class IZombieModeCharacter
{
public:
	virtual ~IZombieModeCharacter() = default;

	virtual void Think() = 0;
	virtual void ResetMaxSpeed() const = 0;
	virtual bool ApplyKnockback(CBasePlayer *attacker, const KnockbackData & kbd) = 0;
	virtual float AdjustDamageTaken(entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType) const = 0;
	virtual void Pain_Zombie(int m_LastHitGroup, bool HasArmour) = 0;
	virtual void DeathSound_Zombie() = 0;
	virtual void SetStunSpeedTime(duration_t dt, float speed = 100.0f) {}
	virtual void SetStunGravityTime(duration_t dt, float gravity = 1.0f) {}
	// activation on constructor in order to RAII
};

class CHuman_ZB1 : public BasePlayerExtra, virtual public IZombieModeCharacter
{
public:
	explicit CHuman_ZB1(CBasePlayer *player); // player_zombie.cpp
	void Think() override {}
	void ResetMaxSpeed() const override {}
	bool ApplyKnockback(CBasePlayer *attacker, const KnockbackData & kbd) override { return false;}
	float AdjustDamageTaken(entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType) const override { return flDamage; }
	void Pain_Zombie(int m_LastHitGroup, bool HasArmour) override {}
	void DeathSound_Zombie() override {}
};

class CZombie_ZB1 : public BasePlayerExtra, virtual public IZombieModeCharacter
{
public:
	explicit CZombie_ZB1(CBasePlayer *player, ZombieLevel lv); // player_zombie.cpp
	void Think() override {}
	bool ApplyKnockback(CBasePlayer *attacker, const KnockbackData & data) override { ApplyKnockbackData(m_pPlayer, m_pPlayer->pev->origin - attacker->pev->origin, data); return true; }
	float AdjustDamageTaken(entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType) const override { return flDamage; }
	void ResetMaxSpeed() const override;
	void Pain_Zombie(int m_LastHitGroup, bool HasArmour) override;
	void DeathSound_Zombie() override;
	void SetStunSpeedTime(duration_t dt, float speed = 100.0f) override { m_tStunSpeedTime = gpGlobals->time + dt; ResetMaxSpeed(); }
	void SetStunGravityTime(duration_t dt, float gravity = 1.0f) override { m_tStunGravityTime = gpGlobals->time + dt; ResetMaxSpeed(); }

protected:
	time_point_t m_tStunSpeedTime = invalid_time_point;
	time_point_t m_tStunGravityTime = invalid_time_point;
};

}

#endif //PROJECT_ZB1_ZCLASS_H
