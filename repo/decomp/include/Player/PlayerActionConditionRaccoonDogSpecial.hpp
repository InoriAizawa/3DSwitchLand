#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerFigureStatus;

// 0x8 bytes, as far as is known
class PlayerActionConditionRaccoonDogSpecial : public PlayerActionCondition
{
public:
    PlayerActionConditionRaccoonDogSpecial(PlayerFigureStatus* figureStatus); // 001B9F30
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B9F18 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerFigureStatus* mFigureStatus; // 4
};
