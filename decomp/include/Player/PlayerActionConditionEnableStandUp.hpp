#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerStandUpChecker;

// 0x8 bytes, as far as is known
class PlayerActionConditionEnableStandUp : public PlayerActionCondition
{
public:
    PlayerActionConditionEnableStandUp(PlayerStandUpChecker* standUpChecker); // 002D2C00
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2BF0 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerStandUpChecker* mStandUpChecker; // 4
};
