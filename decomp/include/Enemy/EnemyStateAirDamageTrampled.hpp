#pragma once

#include "Enemy/EnemyStateAirDamage.hpp"

// 0x14 bytes, as far as is known
class EnemyStateAirDamageTrampled : public EnemyStateAirDamage
{
public:
    EnemyStateAirDamageTrampled();
    virtual const char* getStartActionName(); // 0032F324 v20
    virtual const char* getFallActionName(); // 0032F304 v24
    virtual const char* getLandActionName(); // 0032F30C v28
    virtual bool isTrampled(); // 0032F2FC v30

};
