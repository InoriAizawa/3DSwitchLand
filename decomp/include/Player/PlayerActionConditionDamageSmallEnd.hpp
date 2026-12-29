#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerActionEnd;
class PlayerActionConditionDamageSmallEnd;
struct S_002D2C24;

// 0x4 bytes, as far as is known
struct S_002D2C24
{
    s32* unk0; // 0
};

// 0x8 bytes, as far as is known
class PlayerActionConditionDamageSmallEnd : public PlayerActionCondition
{
public:
    PlayerActionConditionDamageSmallEnd(IUsePlayerActionEnd* damageSmall); // 002D2C24
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D2C14 v08
    virtual void setup() {} // 0019D7A8, v0C

    IUsePlayerActionEnd* mDamageSmall; // 4
};
