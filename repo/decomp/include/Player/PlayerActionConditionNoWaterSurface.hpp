#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionNoWaterSurface;
class PlayerWaterHeightChecker;
struct S_002D35B8;

// 0x4 bytes, as far as is known
struct S_002D35B8
{
    s32* unk0; // 0
};

// 0x8 bytes, as far as is known
class PlayerActionConditionNoWaterSurface : public PlayerActionCondition
{
public:
    PlayerActionConditionNoWaterSurface(PlayerWaterHeightChecker* waterHeightChecker); // 002D35B8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D359C v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerWaterHeightChecker* mWaterHeightChecker; // 4
};
