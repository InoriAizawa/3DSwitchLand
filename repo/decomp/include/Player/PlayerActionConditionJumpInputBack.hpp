#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerInput;
class PlayerProperty;

// 0xc bytes, as far as is known
class PlayerActionConditionJumpInputBack : public PlayerActionCondition
{
public:
    PlayerActionConditionJumpInputBack(PlayerInput* input, PlayerProperty* property); // 002D372C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D36EC v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
    PlayerProperty* mProperty; // 8
};
