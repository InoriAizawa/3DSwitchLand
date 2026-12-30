#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionTriggerPaddle;
class PlayerInput;
struct S_C_003D1C0C_4;
struct S_C_003D1C0C_4_0;

// 0x50 bytes, as far as is known
struct S_C_003D1C0C_4_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0x4 bytes, as far as is known
struct S_C_003D1C0C_4
{
    S_C_003D1C0C_4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class PlayerActionConditionTriggerPaddle : public PlayerActionCondition
{
public:
    PlayerActionConditionTriggerPaddle(PlayerInput* input) : mInput(input) {}
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3C74 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
};
