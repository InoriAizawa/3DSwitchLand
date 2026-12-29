#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Player/PlayerFigure.hpp"
#include "Types.hpp"

class PlayerActionConditionFigure;
class PlayerFigureStatus;
struct S_00251FE4;

// 0x4 bytes, as far as is known
struct S_00251FE4
{
    s32 unk0; // 0
};

// The player has one certain power-up.
// 0xc bytes, as far as is known
class PlayerActionConditionFigure : public PlayerActionCondition
{
public:
    PlayerActionConditionFigure(PlayerFigureStatus* figureStatus, const PlayerFigure& figure); // 00251FE4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D26F8 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerFigureStatus* mFigureStatus; // 4
    PlayerFigure mFigure; // 8
};
