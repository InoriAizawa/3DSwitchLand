#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionHoldJump;
class PlayerInput;
struct S_C_003D1984_4;
struct S_C_003D1984_4_0;

// 0x2c bytes, as far as is known
struct S_C_003D1984_4_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_003D1984_4
{
    S_C_003D1984_4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class PlayerActionConditionHoldJump : public PlayerActionCondition
{
public:
    PlayerActionConditionHoldJump(PlayerInput* input) : mInput(input) {}
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2C5C v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
};
