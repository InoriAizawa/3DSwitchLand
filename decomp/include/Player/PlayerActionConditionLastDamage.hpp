#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionBind_C;
class PlayerActionConditionLastDamage;
class PlayerDamageKeeper;
struct S_002D2B0C;
struct S_002D2B0C_0;

// 0xc bytes, as far as is known
struct S_002D2B0C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002D2B0C
{
    S_002D2B0C_0* unk0; // 0
};

// Whether the damage was the last one; with an action given, that action is asked first.
// 0xc bytes, as far as is known
class PlayerActionConditionLastDamage : public PlayerActionCondition
{
public:
    PlayerActionConditionLastDamage(PlayerDamageKeeper* damageKeeper, PlayerActionBind_C* bind); // 002D2B0C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2ACC v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerActionBind_C* mBind; // 4
    PlayerDamageKeeper* mDamageKeeper; // 8
};
