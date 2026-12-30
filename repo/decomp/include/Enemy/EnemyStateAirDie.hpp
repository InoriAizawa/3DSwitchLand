#pragma once

#include "Enemy/EnemyStateAirDamage.hpp"
#include "Types.hpp"

class EnemyStateAirDamageNrvStart;
class EnemyStateAirDie;
struct S_C_003D0A28_10;

// 0x10 bytes, as far as is known
struct S_C_003D0A28_10
{
    u8 unk0[0xc];
    f32* unkC; // C
};

// Like the damage in the air, but the enemy is dead when it lands.
// 0x14 bytes, as far as is known
class EnemyStateAirDie : public EnemyStateAirDamage
{
public:
    EnemyStateAirDie();
    virtual void appear(); // 001A8530 v10
    virtual const char* getStartActionName(); // 0032E4AC v20
    virtual const char* getFallActionName(); // 0032E484 v24
    virtual const char* getLandActionName(); // 0032E498 v28
    virtual bool isDie(); // 0032E47C v34

};

extern EnemyStateAirDamageNrvStart sEnemyStateAirDamageNrvStart;
