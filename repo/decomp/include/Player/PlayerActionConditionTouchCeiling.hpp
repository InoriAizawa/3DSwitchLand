#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionTouchCeiling;
class PlayerCollision;
struct S_C_003D1754_4;
struct S_C_003D1754_4_0;

// 0x34 bytes, as far as is known
struct S_C_003D1754_4_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x4 bytes, as far as is known
struct S_C_003D1754_4
{
    S_C_003D1754_4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class PlayerActionConditionTouchCeiling : public PlayerActionCondition
{
public:
    PlayerActionConditionTouchCeiling(PlayerCollision* collision) : mCollision(collision) {}
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D1F90 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
};
