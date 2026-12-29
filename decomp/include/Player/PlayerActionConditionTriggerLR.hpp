#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerInput;

// 0x8 bytes, as far as is known
class PlayerActionConditionTriggerLR : public PlayerActionCondition
{
public:
    PlayerActionConditionTriggerLR(PlayerInput* input); // 002D37B4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D37A4 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
};
