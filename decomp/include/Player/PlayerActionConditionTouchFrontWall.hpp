#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;

// 0x8 bytes, as far as is known
class PlayerActionConditionTouchFrontWall : public PlayerActionCondition
{
public:
    PlayerActionConditionTouchFrontWall(PlayerCollision* collision); // 002D1F7C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D1F6C v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
};
