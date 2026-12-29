#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionSquatJumpCharged;
class PlayerActionSquat_4;
struct S_002D3790;

// 0x4 bytes, as far as is known
struct S_002D3790
{
    s32* unk0; // 0
};

// Whether the jump out of the squat is fully charged.
// 0x8 bytes, as far as is known
class PlayerActionConditionSquatJumpCharged : public PlayerActionCondition
{
public:
    PlayerActionConditionSquatJumpCharged(PlayerActionSquat_4* squat); // 002D3790
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3768 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerActionSquat_4* mSquat; // 4
};
