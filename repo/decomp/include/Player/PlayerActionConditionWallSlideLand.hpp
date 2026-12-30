#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;

// The player is on the ground. Leads from WallSlide to Land.
// 0x8 bytes, as far as is known
class PlayerActionConditionWallSlideLand : public PlayerActionCondition
{
public:
    PlayerActionConditionWallSlideLand(PlayerCollision* collision); // 002D3CBC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3CAC v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
};
