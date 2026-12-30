#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionFrame;
struct S_C_003D108C_0;

// 0x10 bytes, as far as is known
struct S_C_003D108C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// Is met in the frame in which its condition has held for so many frames; without a condition, so many frames after the action began.
// 0x10 bytes, as far as is known
class PlayerActionConditionFrame : public PlayerActionCondition
{
public:
    PlayerActionConditionFrame(u32 frameMax, PlayerActionCondition* condition); // 00251F4C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B89E0 v08
    virtual void setup(); // 001B8A34 v0C

    PlayerActionCondition* mCondition; // 4
    u32 mFrameMax; // 8
    u32 mFrame; // C
};
