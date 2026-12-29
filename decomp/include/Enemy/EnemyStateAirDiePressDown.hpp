#pragma once

#include "Enemy/EnemyStateAirDamage.hpp"
#include "Types.hpp"

class EnemyStateAirDiePressDown;
struct S_C_003D148C_10;

// 0x10 bytes, as far as is known
struct S_C_003D148C_10
{
    u8 unk0[0xc];
    f32* unkC; // C
};

// The enemy was trampled in the air and is dead when it lands.
// 0x14 bytes, as far as is known
class EnemyStateAirDiePressDown : public EnemyStateAirDamage
{
public:
    EnemyStateAirDiePressDown();
    virtual void appear(); // 001BAA34 v10
    virtual const char* getStartActionName(); // 0032F1B0 v20
    virtual const char* getFallActionName(); // 0032F18C v24
    virtual const char* getLandActionName(); // 0032F194 v28
    virtual bool isTrampled(); // 0032F17C v30
    virtual bool isDie(); // 0032F184 v34

};
