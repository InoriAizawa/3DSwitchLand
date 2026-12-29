#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionBindEndJump;
class PlayerBindPuppetInfo;
struct S_001BAB9C_0;

// 0x10 bytes, as far as is known
struct S_001BAB9C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// Is met when what held the player let go of it with a jump.
// 0x8 bytes, as far as is known
class PlayerActionConditionBindEndJump : public PlayerActionCondition
{
public:
    PlayerActionConditionBindEndJump(PlayerBindPuppetInfo* bindPuppetInfo); // 001BAB9C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001BAB7C v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerBindPuppetInfo* mBindPuppetInfo; // 4
};
