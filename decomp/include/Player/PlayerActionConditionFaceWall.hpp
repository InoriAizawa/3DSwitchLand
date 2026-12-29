#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;
class PlayerProperty;

// The player touches a wall and faces straight at it. Part of what starts Push.
// 0xc bytes, as far as is known
class PlayerActionConditionFaceWall : public PlayerActionCondition
{
public:
    PlayerActionConditionFaceWall(PlayerProperty* property, PlayerCollision* collision); // 002D5644
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D55A0 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerProperty* mProperty; // 4
    PlayerCollision* mCollision; // 8
};
