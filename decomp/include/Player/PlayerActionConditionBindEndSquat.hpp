#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionBindEndSquat;
class PlayerBindPuppetInfo;
struct S_002D1E0C;
struct S_002D1E0C_0;

// 0x8 bytes, as far as is known
struct S_002D1E0C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002D1E0C
{
    S_002D1E0C_0* unk0; // 0
};

// Whether the object that held the player let go of them into a squat.
// 0x8 bytes, as far as is known
class PlayerActionConditionBindEndSquat : public PlayerActionCondition
{
public:
    PlayerActionConditionBindEndSquat(PlayerBindPuppetInfo* bindPuppetInfo); // 002D1E0C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D1DFC v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerBindPuppetInfo* mBindPuppetInfo; // 4
};
