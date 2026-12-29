#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerActionConditionStore;

// 0x8 bytes, as far as is known
class PlayerActionConditionStored : public PlayerActionCondition
{
public:
    PlayerActionConditionStored(PlayerActionConditionStore* store); // 001A9558
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001A954C v08
    virtual void setup(); // 0019D7A8 v0C

    PlayerActionConditionStore* mStore; // 4
};
