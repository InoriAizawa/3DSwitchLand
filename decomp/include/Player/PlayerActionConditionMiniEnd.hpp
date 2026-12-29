#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerMiniEndTrigger;

// 0x8 bytes, as far as is known
class PlayerActionConditionMiniEnd : public PlayerActionCondition
{
public:
    PlayerActionConditionMiniEnd(PlayerMiniEndTrigger* miniEndTrigger); // 001B9EC0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B9EB0 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerMiniEndTrigger* mMiniEndTrigger; // 4
};
