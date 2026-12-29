#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class PlayerCollision;
class PlayerInput;
class PlayerProperty;
class PlayerStandUpChecker;

// The player landed while the squat is held or where there is no room to stand up.
// 0x14 bytes, as far as is known
class PlayerActionConditionLandSquat : public PlayerActionCondition
{
public:
    PlayerActionConditionLandSquat(PlayerCollision* collision, PlayerProperty* property, PlayerInput* input, PlayerStandUpChecker* standUpChecker); // 002D5218
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D51A8 v08
    virtual void setup() {} // 0019D7A8, v0C

    PlayerCollision* mCollision; // 4
    PlayerProperty* mProperty; // 8
    PlayerInput* mInput; // C
    PlayerStandUpChecker* mStandUpChecker; // 10
};
