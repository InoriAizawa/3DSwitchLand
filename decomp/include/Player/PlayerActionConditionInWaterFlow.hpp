#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerWaterFlow;

// The water around the player flows.
// 0x8 bytes, as far as is known
class PlayerActionConditionInWaterFlow : public PlayerActionCondition
{
public:
    PlayerActionConditionInWaterFlow(PlayerWaterFlow* waterFlow); // 002D3BC8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3BA0 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerWaterFlow* mWaterFlow; // 4
};
