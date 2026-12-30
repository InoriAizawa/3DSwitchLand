#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerInput;

// L or R is held. Statue ends when it is not.
// 0x8 bytes, as far as is known
class PlayerActionConditionHoldLR : public PlayerActionCondition
{
public:
    PlayerActionConditionHoldLR(PlayerInput* input); // 002D5A04
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D59F4 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
};
