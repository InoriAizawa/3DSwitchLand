#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionFall;
class PlayerProperty;
struct S_C_003D1300_4;

// 0x6c bytes, as far as is known
struct S_C_003D1300_4
{
    u8 unk0[0x24];
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    u8 unk30[0x30];
    f32 unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
};

// 0x8 bytes, as far as is known
class PlayerActionConditionFall : public PlayerActionCondition
{
public:
    PlayerActionConditionFall(PlayerProperty* property) : mProperty(property) {}
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B9ED4 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerProperty* mProperty; // 4
};
