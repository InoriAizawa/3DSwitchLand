#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;
class PlayerInput;

// 0xc bytes, as far as is known
class PlayerActionConditionJumpAtBackWall : public PlayerActionCondition
{
public:
    PlayerActionConditionJumpAtBackWall(PlayerInput* input, PlayerCollision* collision); // 002D36AC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3668 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerInput* mInput; // 4
    PlayerCollision* mCollision; // 8
};
