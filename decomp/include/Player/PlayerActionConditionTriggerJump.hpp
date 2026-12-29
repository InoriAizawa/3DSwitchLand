#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerInput;

// 0x8 bytes, as far as is known
class PlayerActionConditionTriggerJump : public PlayerActionCondition
{
public:
    PlayerActionConditionTriggerJump(PlayerInput* input); // 002D2814
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2804 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
};
