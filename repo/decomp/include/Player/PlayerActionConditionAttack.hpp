#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerAttack;

// The player is attacking.
// 0x8 bytes, as far as is known
class PlayerActionConditionAttack : public PlayerActionCondition
{
public:
    PlayerActionConditionAttack(PlayerAttack* attack); // 002D3C60
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3C50 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerAttack* mAttack; // 4
};
