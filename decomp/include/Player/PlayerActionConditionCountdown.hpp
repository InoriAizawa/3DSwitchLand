#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCountdown;

// The countdown is still running. SwimSquat starts only when it is not.
// 0x8 bytes, as far as is known
class PlayerActionConditionCountdown : public PlayerActionCondition
{
public:
    PlayerActionConditionCountdown(PlayerCountdown* countdown); // 002D3C98
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3C84 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCountdown* mCountdown; // 4
};
