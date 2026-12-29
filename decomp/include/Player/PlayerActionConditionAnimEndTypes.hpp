#pragma once

#include "Player/PlayerActionCondition.hpp"
#include "Types.hpp"

class IUsePlayerAnimator;

// Is met when an animation is over or has come to a frame, and also when another one runs than the one it was made for.
// 0x10 bytes, as far as is known
class PlayerActionConditionAnimEnd : public PlayerActionCondition
{
public:
    PlayerActionConditionAnimEnd(IUsePlayerAnimator* animator, const char* animName, s32 frame); // 00251E98
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool isMet(); // 001B9DC4 v08
    virtual void setup() {} // 0019D7A8, v0C

    const char* mAnimName; // 4
    IUsePlayerAnimator* mAnimator; // 8
    s32 mFrame; // C
};
