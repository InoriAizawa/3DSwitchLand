#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerDamageInvalidTimer;
class PlayerTrigger;

// 0xc bytes, as far as is known
class PlayerActionConditionDamage : public PlayerActionCondition
{
public:
    PlayerActionConditionDamage(PlayerTrigger* trigger, PlayerDamageInvalidTimer* damageInvalidTimer); // 001BAD70
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001BAD1C v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerTrigger* mTrigger; // 4
    PlayerDamageInvalidTimer* mDamageInvalidTimer; // 8
};
