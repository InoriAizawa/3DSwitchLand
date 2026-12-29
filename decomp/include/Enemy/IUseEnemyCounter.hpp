#pragma once

#include "Types.hpp"

class EnemyCounter;
class IUseEnemyCounter;
struct S_C_003C6E10_64;
struct S_C_003C6E10_64_0_0;

// 0x4 bytes, as far as is known
struct S_C_003C6E10_64
{
    IUseEnemyCounter* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003C6E10_64_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// What an EnemyCounter asks of the enemies it counts.
// 0x4 bytes, as far as is known
class IUseEnemyCounter
{
public:
    virtual void setEnemyCounter(EnemyCounter* counter) {} // v00
    virtual bool isEnemyDead() = 0; // v04

};
