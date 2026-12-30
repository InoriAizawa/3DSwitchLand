#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;
class PlayerCollision;
class PlayerInput;

// Whether jump is pressed right after landing from a ground pound.
// 0x10 bytes, as far as is known
class PlayerActionConditionHipDropLandJump : public PlayerActionCondition
{
public:
    PlayerActionConditionHipDropLandJump(IUsePlayerAnimator* animator, PlayerCollision* collision, PlayerInput* input); // 002D30DC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 002D3038 v08
    virtual void setup() {} // 0019D7A8, v0C

    IUsePlayerAnimator* mAnimator; // 4
    PlayerCollision* mCollision; // 8
    PlayerInput* mInput; // C
};
