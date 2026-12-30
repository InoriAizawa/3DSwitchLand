#include "Player/PlayerTailAttack.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Player/IPlayerThrower.hpp"
#include "Player/IUsePlayerTailAttack.hpp"
#include "Player/PlayerAnimatorTypes.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerBoomerangAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerEffect.hpp"
#include "Player/PlayerFireBallAttack.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerStandUpChecker.hpp"
#include "Player/PlayerThrowAttack.hpp"
#include "Player/PlayerThrowAttackInfo.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerAttack::invalidate()
{
    mIsValid = false;
}

void PlayerAttack::setCancelThrowEarly(bool isCancelEarly)
{
    mFireBallAttack->mIsCancelEarly = isCancelEarly;
    mBoomerangAttack->mIsCancelEarly = isCancelEarly;
}

void PlayerAttack::update()
{
    s32 string[2];
    s32 v12;
    PlayerWearBox* wearBox = mWearBox;
    if (wearBox->isWear()) {
        mIsNotWearBox = false;
    } else {
        mIsNotWearBox = true;
    }
    bool isValid = mIsValid;
    if (!mIsValidThrow) {
        if (isValid && mIsNotWearBox) {
            mIsValidThrow = true;
            mFireBallAttack->mIsValid = true;
            mBoomerangAttack->mIsValid = true;
        }
    } else if (!isValid || !mIsNotWearBox) {
        mIsValidThrow = false;
        mFireBallAttack->mIsValid = false;
        mBoomerangAttack->mIsValid = false;
    }
    if (!mIsValidTailAttack) {
        if (mIsValid) {
            mIsValidTailAttack = true;
            mTailAttack->validate();
        }
    } else if (!mIsValid) {
        mIsValidTailAttack = false;
        mTailAttack->invalidate();
    }
    PlayerFireBallAttack* fireBallAttack = mFireBallAttack;
    fireBallAttack->update();
    PlayerBoomerangAttack* boomerangAttack = mBoomerangAttack;
    boomerangAttack->update();
    mTailAttack->update();
    PlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("Kick");
    if (animator->isSubAnim((*(sead::SafeString*)string))) {
        PlayerAnimator* animator2 = mAnimator;
        if (animator2->isSubAnimEnd()) {
            v12 = 1;
            goto L53;
        }
    }
    v12 = 0;
L53:;
    if (v12 != 0) {
        PlayerAnimator* animator3 = mAnimator;
        animator3->endSubAnim();
    }
}

void PlayerAttack::validate()
{
    mIsValid = true;
}

PlayerAttack::PlayerAttack(PlayerInput* input, PlayerAnimator* animator, PlayerEffect* effect, PlayerFigureStatus* figureStatus, IPlayerThrower* fireBallThrower, IPlayerThrower* boomerangThrower, IUsePlayerTailAttack* tailAttackSensor, PlayerStandUpChecker* standUpChecker, PlayerWearBox* wearBox, PlayerCollision* collision)
{
    mFireBallAttack = NULL;
    mBoomerangAttack = NULL;
    mTailAttack = NULL;
    mAnimator = animator;
    mIsValid = false;
    mIsNotWearBox = false;
    mIsValidThrow = false;
    mIsValidTailAttack = false;
    mWearBox = wearBox;
    mFireBallAttack = new PlayerFireBallAttack(animator, input, fireBallThrower, figureStatus, standUpChecker);
    mBoomerangAttack = new PlayerBoomerangAttack(animator, input, boomerangThrower, figureStatus, standUpChecker, effect);
    mTailAttack = new PlayerTailAttack(animator, tailAttackSensor, input, figureStatus, standUpChecker, collision);
}

void PlayerAttack::setThrowNextAnim(const char* animName)
{
    mFireBallAttack->mNextAnimName = animName;
    mBoomerangAttack->mNextAnimName = animName;
}

void PlayerThrowAttack::cancel()
{
    s32 string2[2];
    s32 string[2];
    if (mIsAttacking) {
        PlayerAnimator* animator = mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString(mInfo->mAnimName);
        if (animator->isSubAnim((*(sead::SafeString*)string2))) {
            PlayerAnimator* animator2 = mAnimator;
            animator2->endSubAnim();
            mIsAttacking = false;
            const char* nextAnimName = mNextAnimName;
            if (nextAnimName) {
                PlayerAnimator* animator3 = mAnimator;
                new (((sead::SafeString*)string)) sead::SafeString(nextAnimName);
                animator3->startAnim((*(sead::SafeString*)string));
            }
        }
    }
}

void PlayerTailAttack::invalidate()
{
    mIsValid = false;
}

void PlayerAttack::setTailAttackNextAnim(const char* animName)
{
    mTailAttack->mNextAnimName = animName;
}

void PlayerTailAttack::update()
{
    s32 string6[2];
    s32 string5[2];
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    s32 v4;
    s32 v15;
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 tailAttackInterval = playerConst->getTailAttackInterval();
    u32 frameSinceAttack = mFrameSinceAttack;
    if ((u32)tailAttackInterval <= frameSinceAttack) {
        mIsReserved = false;
    } else {
        mFrameSinceAttack = (s32)frameSinceAttack + 1;
        PlayerInput* input = mInput;
        if (input->isTriggerTailAttack()) mIsReserved = true;
    }
    PlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)string5)) sead::SafeString("TailAttack");
    if (!animator->isSubAnim((*(sead::SafeString*)string5))) {
        PlayerAnimator* animator2 = mAnimator;
        new (((sead::SafeString*)string4)) sead::SafeString("TailAttackAir");
        if (!animator2->isSubAnim((*(sead::SafeString*)string4))) {
            v4 = 1;
            goto L2D;
        }
    }
    v4 = 0;
L2D:;
    if (v4 == 0) {
        PlayerAnimator* animator3 = mAnimator;
        if (animator3->isSubAnimEnd()) {
            PlayerAnimator* animator4 = mAnimator;
            animator4->endSubAnim();
            mFrameSinceAttack = 0;
            const char* nextAnimName = mNextAnimName;
            if (nextAnimName) {
                PlayerAnimator* animator5 = mAnimator;
                new (((sead::SafeString*)string3)) sead::SafeString(nextAnimName);
                animator5->startAnim((*(sead::SafeString*)string3));
            }
        }
    } else {
        if (mFigureStatus->isRaccoonDog() && mIsValid == 1) {
            PlayerInput* input2 = mInput;
            if (input2->isTriggerTailAttack() || mIsReserved) {
                PlayerStandUpChecker* standUpChecker = mStandUpChecker;
                if (!standUpChecker->isEnableStandUp()) {
                    PlayerAnimator* animator6 = mAnimator;
                    new (((sead::SafeString*)string6)) sead::SafeString("JumpBack");
                    if (animator6->isAnim((*(sead::SafeString*)string6))) goto L62;
                    PlayerAnimator* animator7 = mAnimator;
                    new (((sead::SafeString*)string2)) sead::SafeString("JumpBackHigh");
                    if (animator7->isAnim((*(sead::SafeString*)string2))) goto L62;
                }
                PlayerConst* playerConst2 = rp::getPlayerConst();
                s32 tailAttackInterval7 = playerConst2->getTailAttackInterval();
                if ((u32)tailAttackInterval7 <= mFrameSinceAttack) {
                    v15 = 1;
                    goto L63;
                }
            }
        }
    L62:;
        v15 = 0;
    L63:;
        if (v15 != 0) {
            PlayerCollision* collision = mCollision;
            s32 v17 = collision->isOnGround();
            PlayerAnimator* animator8 = mAnimator;
            field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_003D9C3C;
            if (v17 == 0) {
                ((sead::SafeString*)string)->mStringTop = "TailAttackAir";
                animator8->startSubAnim((*(sead::SafeString*)string));
            } else {
                ((sead::SafeString*)string)->mStringTop = "TailAttack";
                animator8->startSubAnim((*(sead::SafeString*)string));
            }
            IUsePlayerTailAttack* sensor = mSensor;
            sensor->startTailAttack();
            mIsReserved = false;
        }
    }
}

void PlayerAttack::cancel()
{
    mFireBallAttack->cancel();
    mBoomerangAttack->cancel();
    mTailAttack->cancel();
}

void PlayerTailAttack::cancel()
{
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    bool v2;
    PlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)string3)) sead::SafeString("TailAttack");
    if (!animator->isSubAnim((*(sead::SafeString*)string3))) {
        PlayerAnimator* animator2 = mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString("TailAttackAir");
        v2 = animator2->isSubAnim((*(sead::SafeString*)string2));
        if (!v2) goto L19;
    }
    v2 = true;
L19:;
    if (v2) {
        PlayerAnimator* animator3 = mAnimator;
        animator3->endSubAnim();
        mFrameSinceAttack = 0;
        const char* nextAnimName = mNextAnimName;
        if (nextAnimName) {
            PlayerAnimator* animator4 = mAnimator;
            new (((sead::SafeString*)string)) sead::SafeString(nextAnimName);
            animator4->startAnim((*(sead::SafeString*)string));
        }
    }
}

void PlayerTailAttack::validate()
{
    mIsValid = true;
}

PlayerTailAttack::PlayerTailAttack(PlayerAnimator* animator, IUsePlayerTailAttack* sensor, PlayerInput* input, PlayerFigureStatus* figureStatus, PlayerStandUpChecker* standUpChecker, PlayerCollision* collision)
{
    mAnimator = animator;
    mSensor = sensor;
    mInput = input;
    mFigureStatus = figureStatus;
    mStandUpChecker = standUpChecker;
    mCollision = collision;
    mIsValid = false;
    mNextAnimName = NULL;
    mFrameSinceAttack = 0;
    mIsReserved = false;
    PlayerConst* playerConst = rp::getPlayerConst();
    mFrameSinceAttack = playerConst->getTailAttackInterval();
}

bool PlayerAttack::isAttacking()
{
    bool v3;
    if (!mFireBallAttack->isAttackAnimPlaying() && !mBoomerangAttack->isAttackAnimPlaying()) {
        v3 = mTailAttack->isAttacking();
        if (!v3) return v3;
    }
    v3 = true;
    return v3;
}

bool PlayerThrowAttack::isAttackAnimPlaying()
{
    s32 string[3];
    bool v;
    if (!mIsAttacking) {
        v = false;
    } else {
        PlayerAnimator* animator = mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString(mInfo->mAnimName);
        v = animator->isSubAnim((*(sead::SafeString*)string));
        if (v) v = true;
    }
    return v;
}

bool PlayerTailAttack::isAttacking()
{
    s32 string2[2];
    s32 string[2];
    bool v2;
    PlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)string2)) sead::SafeString("TailAttack");
    if (!animator->isSubAnim((*(sead::SafeString*)string2))) {
        PlayerAnimator* animator2 = mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("TailAttackAir");
        v2 = animator2->isSubAnim((*(sead::SafeString*)string));
        if (!v2) return v2;
    }
    PlayerAnimator* animator3 = mAnimator;
    if (!animator3->isSubAnimEnd()) {
        v2 = true;
    } else {
        v2 = false;
    }
    return v2;
}
