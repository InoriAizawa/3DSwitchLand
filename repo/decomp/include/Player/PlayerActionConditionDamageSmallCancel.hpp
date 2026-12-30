#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerActionEnd;
class PlayerActionConditionDamageSmallCancel;
class PlayerCollision;
class PlayerInput;
struct S_C_003D1C9C_4;

// 0x4 bytes, as far as is known
struct S_C_003D1C9C_4
{
    u8 unk0[0x4];
};

// The stick is moved on the ground some frames after the damage. Leads from DamageSmall to Move.
// 0x14 bytes, as far as is known
class PlayerActionConditionDamageSmallCancel : public PlayerActionCondition
{
public:
    PlayerActionConditionDamageSmallCancel(PlayerCollision* collision, PlayerInput* input, IUsePlayerActionEnd* action); // 002D40DC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D4040 v08
    virtual void setup(); // 002D40D0 v0C

    u32 mFrame; // 4
    PlayerCollision* mCollision; // 8
    PlayerInput* mInput; // C
    IUsePlayerActionEnd* mAction; // 10
};
