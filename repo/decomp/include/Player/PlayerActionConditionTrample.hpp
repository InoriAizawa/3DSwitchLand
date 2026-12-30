#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerTrigger;

// Is met when the player has just landed on an enemy.
// 0x8 bytes, as far as is known
class PlayerActionConditionTrample : public PlayerActionCondition
{
public:
    PlayerActionConditionTrample(PlayerTrigger* trigger) : mTrigger(trigger) {}
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 0026EA4C v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerTrigger* mTrigger; // 4
};
