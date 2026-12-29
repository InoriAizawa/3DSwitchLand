#pragma once

#include "Types.hpp"

class IPlayerThrower;
class PlayerAnimator;
class PlayerFigureStatus;
class PlayerInput;
class PlayerStandUpChecker;
class PlayerThrowAttackInfo;

// Plays the animation of a throw and lets go of the thing at the frame that belongs to it.
// 0x30 bytes, as far as is known
class PlayerThrowAttack
{
public:
    PlayerThrowAttack(PlayerThrowAttackInfo* info, PlayerAnimator* animator, PlayerInput* input, IPlayerThrower* thrower, PlayerFigureStatus* figureStatus, PlayerStandUpChecker* standUpChecker); // 00162D8C
    virtual void update(); // 00162A60 v00
    void cancel(); // 00162CF8
    bool isAttackAnimPlaying(); // 00328E54

    PlayerThrowAttackInfo* mInfo; // 4
    PlayerAnimator* mAnimator; // 8
    PlayerInput* mInput; // C
    IPlayerThrower* mThrower; // 10
    PlayerFigureStatus* mFigureStatus; // 14
    PlayerStandUpChecker* mStandUpChecker; // 18
    bool mIsThrown; // 1C
    u8 unk1D[0x3];
    s32 mFrameSinceStart; // 20
    bool mIsCancelEarly; // 24
    u8 unk25[0x3];
    const char* mNextAnimName; // 28
    bool mIsValid; // 2C
    bool mIsAttacking; // 2D
    u8 unk2E[0x2];
};
