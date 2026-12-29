#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionLeaveBackWall;
class PlayerCollision;
class PlayerInput;
struct S_C_003D187C_10;
struct S_C_003D187C_C;

// 0x4 bytes, as far as is known
struct S_C_003D187C_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003D187C_10
{
    u8 unk0[0x4];
};

// Whether the player sliding down a wall lets go: the wall is gone for 4 frames or the stick points away long enough.
// 0x14 bytes, as far as is known
class PlayerActionConditionLeaveBackWall : public PlayerActionCondition
{
public:
    PlayerActionConditionLeaveBackWall(PlayerInput* input, PlayerCollision* collision); // 002D2A18
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D28A0 v08
    virtual void setup(); // 002D2A08 v0C

    PlayerInput* mInput; // 4
    PlayerCollision* mCollision; // 8
    s32 mInputAwayFrame; // C
    s32 mNoWallFrame; // 10
};
