#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;

// The wall in front of the player has wall code 1. Push starts only at other walls.
// 0x8 bytes, as far as is known
class PlayerActionConditionWallCode : public PlayerActionCondition
{
public:
    PlayerActionConditionWallCode(PlayerCollision* collision); // 002D3D44
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3CD0 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
};
