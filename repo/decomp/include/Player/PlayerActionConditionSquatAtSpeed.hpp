#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerInput;
class PlayerProperty;

// The squat was pressed at more than a part of the walking speed. Made by the graph's builder but not used in it.
// 0xc bytes, as far as is known
class PlayerActionConditionSquatAtSpeed : public PlayerActionCondition
{
public:
    PlayerActionConditionSquatAtSpeed(PlayerProperty* property, PlayerInput* input); // 002D5AB8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D5A28 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerProperty* mProperty; // 4
    PlayerInput* mInput; // 8
};
