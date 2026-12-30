#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionBindEndFall;
class PlayerBindPuppetInfo;
struct S_002D36D8;

// 0x4 bytes, as far as is known
struct S_002D36D8
{
    s32* unk0; // 0
};

// Whether the object that held the player let go of them in the normal way.
// 0x8 bytes, as far as is known
class PlayerActionConditionBindEndFall : public PlayerActionCondition
{
public:
    PlayerActionConditionBindEndFall(PlayerBindPuppetInfo* bindPuppetInfo); // 002D36D8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D36C8 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerBindPuppetInfo* mBindPuppetInfo; // 4
};
