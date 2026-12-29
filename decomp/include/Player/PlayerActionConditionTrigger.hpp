#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerTrigger;

// Is met when something of one kind happened to the player: a message from a sensor or a touch.
// 0xc bytes, as far as is known
class PlayerActionConditionTrigger : public PlayerActionCondition
{
public:
    PlayerActionConditionTrigger(PlayerTrigger* trigger, s32 collisionTrigger); // 001B9FD8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 0026EA10 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerTrigger* mTrigger; // 4
    bool mIsSensorTrigger; // 8
    u8 mSensorTrigger; // 9
    u8 mCollisionTrigger; // A
    u8 unkB[0x1];
};
