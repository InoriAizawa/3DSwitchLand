#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerInput;
class PlayerProperty;

// Whether the stick points within 45 degrees of the player's front.
// 0xc bytes, as far as is known
class PlayerActionConditionInputFront : public PlayerActionCondition
{
public:
    PlayerActionConditionInputFront(PlayerInput* input, PlayerProperty* property); // 002D27A4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2714 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
    PlayerProperty* mProperty; // 8
};
