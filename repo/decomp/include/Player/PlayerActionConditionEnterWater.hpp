#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionEnterWater;
class PlayerAreaChecker;
class PlayerProperty;
struct S_002D2880;
struct S_002D2880_0;

// 0x8 bytes, as far as is known
struct S_002D2880_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002D2880
{
    S_002D2880_0* unk0; // 0
};

// Whether the player came back into the water after having been out of it.
// 0x10 bytes, as far as is known
class PlayerActionConditionEnterWater : public PlayerActionCondition
{
public:
    PlayerActionConditionEnterWater(PlayerProperty* property, PlayerAreaChecker* areaChecker); // 002D2880
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2828 v08
    virtual void setup(); // 002D2874 v0C

    PlayerProperty* mProperty; // 4
    PlayerAreaChecker* mAreaChecker; // 8
    bool mIsOutOfWater; // C
    u8 unkD[0x3];
};
