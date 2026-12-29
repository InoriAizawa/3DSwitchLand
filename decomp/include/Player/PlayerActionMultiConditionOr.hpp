#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class PlayerActionMultiConditionOr;
struct S_C_003D0858_C;

// 0x4 bytes, as far as is known
struct S_C_003D0858_C
{
    u8 unk0[0x4];
};

// Is met when any of its conditions is; PlayerActionMultiCondition needs all of them.
// 0x14 bytes, as far as is known
class PlayerActionMultiConditionOr : public PlayerActionCondition
{
public:
    PlayerActionMultiConditionOr(); // 00251FB8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001A7288 v08
    virtual void setup(); // 001A72E4 v0C
    void append(PlayerActionCondition* condition); // 00251F6C

    sead::ListNode mConditionList; // 4
    s32 mConditionNum; // C
    s32 mNodeOffset; // 10
};
