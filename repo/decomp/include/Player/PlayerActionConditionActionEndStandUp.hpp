#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerActionEnd;
class PlayerCollision;
class PlayerStandUpChecker;

// The action, a roll, is over on the ground and there is room to stand up.
// 0x10 bytes, as far as is known
class PlayerActionConditionActionEndStandUp : public PlayerActionCondition
{
public:
    PlayerActionConditionActionEndStandUp(IUsePlayerActionEnd* action, PlayerCollision* collision, PlayerStandUpChecker* standUpChecker); // 00251EDC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D5100 v08
    virtual void setup() {} // 0019D7A8, v0C

    IUsePlayerActionEnd* mAction; // 4
    PlayerCollision* mCollision; // 8
    PlayerStandUpChecker* mStandUpChecker; // C
};
