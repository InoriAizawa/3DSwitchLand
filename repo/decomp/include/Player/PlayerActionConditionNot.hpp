#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionNot;
struct S_00252078_0;

// 0xc bytes, as far as is known
struct S_00252078_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
class PlayerActionConditionNot : public PlayerActionCondition
{
public:
    PlayerActionConditionNot(PlayerActionCondition* condition); // 00252078
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001A9520 v08
    virtual void setup(); // 001A953C v0C

    PlayerActionCondition* mCondition; // 4
};
