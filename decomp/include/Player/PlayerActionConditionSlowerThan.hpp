#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerProperty;

// 0xc bytes, as far as is known
class PlayerActionConditionSlowerThan : public PlayerActionCondition
{
public:
    PlayerActionConditionSlowerThan(PlayerProperty* property, f32 speed); // 001BAC14
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001BABC0 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerProperty* mProperty; // 4
    f32 mSquaredSpeed; // 8
};
