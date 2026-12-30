#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;
class PlayerDamageInvalidTimer;

// The player stands on a floor of one kind; with a timer, not while damage can't touch the player.
// 0x10 bytes, as far as is known
class PlayerActionConditionFloorCode : public PlayerActionCondition
{
public:
    PlayerActionConditionFloorCode(PlayerCollision* collision, s32 floorCode, PlayerDamageInvalidTimer* damageInvalidTimer); // 00251F0C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D1F30 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
    s32 mFloorCode; // 8
    PlayerDamageInvalidTimer* mDamageInvalidTimer; // C
};
