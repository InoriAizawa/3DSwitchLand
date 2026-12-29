#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionOnGround;
class PlayerCollision;
struct S_C_003D1348_4;
struct S_C_003D1348_4_0;

// 0x28 bytes, as far as is known
struct S_C_003D1348_4_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_C_003D1348_4
{
    S_C_003D1348_4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class PlayerActionConditionOnGround : public PlayerActionCondition
{
public:
    PlayerActionConditionOnGround(PlayerCollision* collision) : mCollision(collision) {}
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B9F74 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
};
