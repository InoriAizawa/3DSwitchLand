#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerProperty;

// 0x8 bytes, as far as is known
class PlayerActionConditionRise : public PlayerActionCondition
{
public:
    PlayerActionConditionRise(PlayerProperty* property); // 001B7288
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B7244 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerProperty* mProperty; // 4
};
