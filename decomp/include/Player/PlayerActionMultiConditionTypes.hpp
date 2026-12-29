#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

// 0x14 bytes, as far as is known
class PlayerActionMultiCondition : public PlayerActionCondition
{
public:
    PlayerActionMultiCondition(); // 0025204C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B8B74 v08
    virtual void setup(); // 001B8BD0 v0C
    void append(PlayerActionCondition* condition); // 00252000

    sead::ListNode mConditionList; // 4
    s32 mConditionNum; // C
    s32 mNodeOffset; // 10
};
