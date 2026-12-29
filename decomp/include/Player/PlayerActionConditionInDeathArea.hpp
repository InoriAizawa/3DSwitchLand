#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerAreaChecker;
class PlayerProperty;

// 0xc bytes, as far as is known
class PlayerActionConditionInDeathArea : public PlayerActionCondition
{
public:
    PlayerActionConditionInDeathArea(PlayerProperty* property, PlayerAreaChecker* areaChecker); // 001B9FC0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B9FA8 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerProperty* mProperty; // 4
    PlayerAreaChecker* mAreaChecker; // 8
};
