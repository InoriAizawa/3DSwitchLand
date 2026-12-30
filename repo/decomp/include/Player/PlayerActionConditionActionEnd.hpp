#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerActionEnd;
class PlayerActionConditionActionEnd;
struct S_00251F24;

// 0x4 bytes, as far as is known
struct S_00251F24
{
    s32* unk0; // 0
};

// Asks the action whether it is over.
// 0x8 bytes, as far as is known
class PlayerActionConditionActionEnd : public PlayerActionCondition
{
public:
    PlayerActionConditionActionEnd(IUsePlayerActionEnd* action); // 00251F24
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001BABB0 v08
    virtual void setup() {} // 0019D7A8, v0C

    IUsePlayerActionEnd* mAction; // 4
};
