#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCeilingHitCounter;

// Whether the player has hit the ceiling for at least that many frames.
// 0xc bytes, as far as is known
class PlayerActionConditionCeilingHitFrame : public PlayerActionCondition
{
public:
    PlayerActionConditionCeilingHitFrame(PlayerCeilingHitCounter* ceilingHitCounter, s32 frame); // 002D26E0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D26C8 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCeilingHitCounter* mCeilingHitCounter; // 4
    s32 mFrame; // 8
};
