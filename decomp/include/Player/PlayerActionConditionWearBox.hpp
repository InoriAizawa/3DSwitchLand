#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerWearBox;

// 0x8 bytes, as far as is known
class PlayerActionConditionWearBox : public PlayerActionCondition
{
public:
    PlayerActionConditionWearBox(PlayerWearBox* wearBox); // 002D27F0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D27E0 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerWearBox* mWearBox; // 4
};
