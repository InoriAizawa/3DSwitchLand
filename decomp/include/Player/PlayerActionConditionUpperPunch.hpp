#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionUpperPunch;
class PlayerUpperPunchTimer;
struct S_002D2C48;
struct S_002D2C48_0;

// 0x8 bytes, as far as is known
struct S_002D2C48_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002D2C48
{
    S_002D2C48_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class PlayerActionConditionUpperPunch : public PlayerActionCondition
{
public:
    PlayerActionConditionUpperPunch(PlayerUpperPunchTimer* upperPunchTimer); // 002D2C48
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2C38 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerUpperPunchTimer* mUpperPunchTimer; // 4
};
