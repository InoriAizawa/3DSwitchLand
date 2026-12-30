#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerInput;
class PlayerProperty;

// Whether the stick points so far from the front that the standing player turns first.
// 0xc bytes, as far as is known
class PlayerActionConditionInputTurn : public PlayerActionCondition
{
public:
    PlayerActionConditionInputTurn(PlayerInput* input, PlayerProperty* property); // 002D2BD4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2B24 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
    PlayerProperty* mProperty; // 8
};
