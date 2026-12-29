#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerActionEnd;
class PlayerCollision;
class PlayerInput;
class PlayerStandUpChecker;

// The action, a roll, is over on the ground, and the player stays down: squat is held or there is no room to stand up.
// 0x14 bytes, as far as is known
class PlayerActionConditionActionEndSquat : public PlayerActionCondition
{
public:
    PlayerActionConditionActionEndSquat(IUsePlayerActionEnd* action, PlayerCollision* collision, PlayerInput* input, PlayerStandUpChecker* standUpChecker); // 00251EB4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D35CC v08
    virtual void setup() {} // 0019D7A8, v0C

    IUsePlayerActionEnd* mAction; // 4
    PlayerCollision* mCollision; // 8
    PlayerInput* mInput; // C
    PlayerStandUpChecker* mStandUpChecker; // 10
};
