#pragma once

#include "Enemy/EnemyStateAirDamage.hpp"

// 0x14 bytes, as far as is known
class EnemyStateAirDamageHit : public EnemyStateAirDamage
{
public:
    EnemyStateAirDamageHit();
    virtual const char* getStartActionName(); // 0032E8E4 v20
    virtual const char* getFallActionName(); // 0032E8BC v24
    virtual const char* getLandActionName(); // 0032E8D0 v28

};
