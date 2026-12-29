#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;

// 0x8 bytes, as far as is known
class PlayerActionConditionTouchUpperFrontWall : public PlayerActionCondition
{
public:
    PlayerActionConditionTouchUpperFrontWall(PlayerCollision* collision); // 002D3754
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3744 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
};
