#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

// Checks its condition and keeps the answer for others that come later in the frame.
// 0xc bytes, as far as is known
class PlayerActionConditionStore : public PlayerActionCondition
{
public:
    PlayerActionConditionStore(PlayerActionCondition* condition); // 001B99BC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B998C v08
    virtual void setup(); // 001B99AC v0C

    PlayerActionCondition* mCondition; // 4
    bool mIsMet; // 8
    u8 unk9[0x3];
};
