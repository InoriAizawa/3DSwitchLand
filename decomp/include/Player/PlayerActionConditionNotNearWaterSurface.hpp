#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionNotNearWaterSurface;
class PlayerFigureStatus;
class PlayerWaterHeightChecker;
struct S_002D204C;

// 0x4 bytes, as far as is known
struct S_002D204C
{
    s32* unk0; // 0
};

// Whether the swimming player left the surface: none was found, or it is too far above or below.
// 0xc bytes, as far as is known
class PlayerActionConditionNotNearWaterSurface : public PlayerActionCondition
{
public:
    PlayerActionConditionNotNearWaterSurface(PlayerWaterHeightChecker* waterHeightChecker, PlayerFigureStatus* figureStatus); // 002D204C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D1FA0 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerWaterHeightChecker* mWaterHeightChecker; // 4
    PlayerFigureStatus* mFigureStatus; // 8
};
