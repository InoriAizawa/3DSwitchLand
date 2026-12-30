#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionBindDead;
class PlayerBindPuppetInfo;
struct S_002D50EC_0;

// 0xc bytes, as far as is known
struct S_002D50EC_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Leads from Bind to BindDead.
// 0x8 bytes, as far as is known
class PlayerActionConditionBindDead : public PlayerActionCondition
{
public:
    PlayerActionConditionBindDead(PlayerBindPuppetInfo* bindPuppetInfo); // 002D50EC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D50DC v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerBindPuppetInfo* mBindPuppetInfo; // 4
};
