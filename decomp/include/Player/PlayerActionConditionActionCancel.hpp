#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerActionCancel;

// Asks the action whether it may be left for another one that the player asks for.
// 0x8 bytes, as far as is known
class PlayerActionConditionActionCancel : public PlayerActionCondition
{
public:
    PlayerActionConditionActionCancel(IUsePlayerActionCancel* action); // 00251F38
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B997C v08
    virtual void setup() {} // 0019D7A8, v0C

    IUsePlayerActionCancel* mAction; // 4
};
