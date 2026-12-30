#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionInWater;
class PlayerAreaChecker;
class PlayerProperty;
struct S_001B9F5C_0;

// 0x8 bytes, as far as is known
struct S_001B9F5C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
class PlayerActionConditionInWater : public PlayerActionCondition
{
public:
    PlayerActionConditionInWater(PlayerProperty* property, PlayerAreaChecker* areaChecker); // 001B9F5C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B9F44 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerProperty* mProperty; // 4
    PlayerAreaChecker* mAreaChecker; // 8
};
