#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;
class PlayerProperty;

// The player is on the ground and not moving up.
// 0xc bytes, as far as is known
class PlayerActionConditionLand : public PlayerActionCondition
{
public:
    PlayerActionConditionLand(PlayerCollision* collision, PlayerProperty* property); // 002D50C4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D5088 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
    PlayerProperty* mProperty; // 8
};
