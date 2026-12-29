#include "Player/PlayerThrowAttackInfo.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Player/IPlayerThrower.hpp"
#include "Player/PlayerAnimatorTypes.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerStandUpChecker.hpp"
#include "Player/PlayerThrowAttack.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerThrowAttack::update()
{
    s32 string6[2];
    s32 string5[2];
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    s32 isStart;
    if (mIsAttacking) {
        PlayerAnimator* animator = mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString(mInfo->mAnimName);
        bool isInAttackAnim = animator->isSubAnim((*(sead::SafeString*)string2));
        if (!isInAttackAnim) {
            mIsAttacking = false;
        } else {
            if (!mIsThrown) {
                PlayerAnimator* animator2 = mAnimator;
                f32 subAnimFrame_ = animator2->getSubAnimFrame();
                if (subAnimFrame_ >= mInfo->mThrowFrame) {
                    mIsThrown = true;
                    IPlayerThrower* thrower = mThrower;
                    vcall<void>(thrower, 0x4);
                }
            }
            PlayerAnimator* animator3 = mAnimator;
            bool isAnimEnd = animator3->isSubAnimEnd();
            if (!isAnimEnd) {
                if (!mIsCancelEarly) goto L48;
                PlayerAnimator* animator4 = mAnimator;
                f32 subAnimFrame2_ = animator4->getSubAnimFrame();
                if (!(subAnimFrame2_ >= mInfo->mCancelFrame)) goto L48;
            }
            PlayerAnimator* animator5 = mAnimator;
            animator5->endSubAnim();
            mIsAttacking = false;
            const char* nextAnimName = mNextAnimName;
            if (nextAnimName) {
                PlayerAnimator* animator6 = mAnimator;
                new (((sead::SafeString*)string)) sead::SafeString(nextAnimName);
                animator6->startAnim((*(sead::SafeString*)string));
            }
        }
    }
L48:;
    PlayerAnimator* animator7 = mAnimator;
    new (((sead::SafeString*)string4)) sead::SafeString(mInfo->mAnimName);
    f32 attackFrameMax = animator7->getAnimFrameMaxByName((*(sead::SafeString*)string4));
    s32 frameSinceStart = mFrameSinceStart;
    s32 isInAttackTime = attackFrameMax > (f32)(u32)frameSinceStart ? 1 : 0;
    if (isInAttackTime != 0) {
        mFrameSinceStart = frameSinceStart + 1;
    } else if (mFigureStatus->mFigure == mInfo->mFigure && mIsValid) {
        PlayerInput* input = mInput;
        bool v12 = input->isTriggerThrow();
        if (v12) {
            IPlayerThrower* thrower2 = mThrower;
            s32 isEnableThrow = vcall<s32>(thrower2, 0x0);
            if (isEnableThrow != 0) {
                PlayerStandUpChecker* standUpChecker = mStandUpChecker;
                bool isEnableStandUp = standUpChecker->isEnableStandUp();
                if (!isEnableStandUp) {
                    PlayerAnimator* animator8 = mAnimator;
                    new (((sead::SafeString*)string6)) sead::SafeString("JumpBack");
                    bool isJumpBack = animator8->isAnim((*(sead::SafeString*)string6));
                    if (isJumpBack) goto L8B;
                    PlayerAnimator* animator9 = mAnimator;
                    new (((sead::SafeString*)string3)) sead::SafeString("JumpBackHigh");
                    bool isJumpBackHigh = animator9->isAnim((*(sead::SafeString*)string3));
                    if (isJumpBackHigh) goto L8B;
                }
                isStart = 1;
                goto L8C;
            }
        }
    L8B:;
        isStart = 0;
    L8C:;
        if (isStart != 0) {
            PlayerAnimator* animator10 = mAnimator;
            new (((sead::SafeString*)string5)) sead::SafeString(mInfo->mAnimName);
            animator10->startSubAnim((*(sead::SafeString*)string5));
            mIsThrown = false;
            mFrameSinceStart = 0;
            mIsAttacking = true;
        }
    }
}

PlayerThrowAttack::PlayerThrowAttack(PlayerThrowAttackInfo* info, PlayerAnimator* animator, PlayerInput* input, IPlayerThrower* thrower, PlayerFigureStatus* figureStatus, PlayerStandUpChecker* standUpChecker)
{
    mIsThrown = false;
    mFrameSinceStart = 0x100;
    mIsCancelEarly = false;
    mNextAnimName = NULL;
    mIsValid = false;
    mIsAttacking = false;
    mInfo = info;
    mAnimator = animator;
    mInput = input;
    mThrower = thrower;
    mFigureStatus = figureStatus;
    mStandUpChecker = standUpChecker;
}
