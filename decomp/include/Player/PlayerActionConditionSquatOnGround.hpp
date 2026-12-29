#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;
class PlayerInput;
class PlayerProperty;

// 0x10 bytes, as far as is known
class PlayerActionConditionSquatOnGround : public PlayerActionCondition
{
public:
    PlayerActionConditionSquatOnGround(PlayerCollision* collision, PlayerProperty* property, PlayerInput* input); // 002D34C0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D346C v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
    PlayerProperty* mProperty; // 8
    PlayerInput* mInput; // C
};
