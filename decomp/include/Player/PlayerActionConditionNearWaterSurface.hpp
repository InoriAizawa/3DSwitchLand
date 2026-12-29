#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionNearWaterSurface;
class PlayerFigureStatus;
class PlayerWaterHeightChecker;
struct S_002D3584;

// 0x4 bytes, as far as is known
struct S_002D3584
{
    s32* unk0; // 0
};

// Whether the water's surface is close enough above the swimming player to go up to it.
// 0xc bytes, as far as is known
class PlayerActionConditionNearWaterSurface : public PlayerActionCondition
{
public:
    PlayerActionConditionNearWaterSurface(PlayerWaterHeightChecker* waterHeightChecker, PlayerFigureStatus* figureStatus); // 002D3584
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D34D8 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerWaterHeightChecker* mWaterHeightChecker; // 4
    PlayerFigureStatus* mFigureStatus; // 8
};
