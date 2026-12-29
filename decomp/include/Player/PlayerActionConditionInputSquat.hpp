#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerInput;

// Whether squat is held; the code is the same as that of PlayerActionConditionHoldSquat.
// 0x8 bytes, as far as is known
class PlayerActionConditionInputSquat : public PlayerActionCondition
{
public:
    PlayerActionConditionInputSquat(PlayerInput* input); // 002D3148
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3138 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
};
