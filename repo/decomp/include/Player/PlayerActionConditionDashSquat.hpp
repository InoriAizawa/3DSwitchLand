#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionDashSquat;
class PlayerActionMove_4;
class PlayerInput;
class PlayerProperty;

// 0x4 bytes, as far as is known
class PlayerActionMove_4
{
public:
    virtual bool isDash() = 0; // v00

};

// The squat was pressed while the player dashes faster than the walking speed. Made by the graph's builder but not used in it.
// 0x10 bytes, as far as is known
class PlayerActionConditionDashSquat : public PlayerActionCondition
{
public:
    PlayerActionConditionDashSquat(PlayerProperty* property, PlayerActionMove_4* dash, PlayerInput* input); // 002D59D8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D5948 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerProperty* mProperty; // 4
    PlayerActionMove_4* mDash; // 8
    PlayerInput* mInput; // C
};
