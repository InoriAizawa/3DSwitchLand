#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;
class PlayerInput;
class PlayerProperty;

// 0x10 bytes, as far as is known
class PlayerActionConditionStopOnGround : public PlayerActionCondition
{
public:
    PlayerActionConditionStopOnGround(PlayerProperty* property, PlayerInput* input, PlayerCollision* collision); // 002D2D2C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2CD8 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerProperty* mProperty; // 4
    PlayerInput* mInput; // 8
    PlayerCollision* mCollision; // C
};
