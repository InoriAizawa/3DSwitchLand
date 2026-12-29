#include "Player/PlayerActionWait.hpp"

#include "Library/Sead/TextStreamFormat.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGroundSpeedAverage.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerProperty.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionWait::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveOnGround();
}

void PlayerActionWait::setup()
{
    s32 animName[2];
    PlayerProperty* property = mParts->mProperty;
    property->mVelocity.x = 0.0f;
    property->mVelocity.y = 0.0f;
    property->mVelocity.z = 0.0f;
    PlayerInput* input = mParts->mInput;
    s32 isTriggerDash = input->isTriggerDash();
    IUsePlayerAnimator* animator = mParts->mAnimator;
    field<s32>(((sead::SafeString*)animName), 0x0) = (s32)data_003D9C3C;
    if (isTriggerDash == 0) {
        ((sead::SafeString*)animName)->mStringTop = "Wait";
        animator->startAnim((*(sead::SafeString*)animName));
    } else {
        ((sead::SafeString*)animName)->mStringTop = "DashSign";
        animator->startAnim((*(sead::SafeString*)animName));
    }
    PlayerAttack* attack = mParts->mAttack;
    if (!attack) return;
    attack->validate();
}

void PlayerActionWait::move()
{
    s32 checkAnimName2[2];
    s32 startAnimName2[2];
    s32 checkAnimName[2];
    s32 startAnimName[2];
    s32 isStartWait;
    s32 isStartDashSign;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)checkAnimName)) sead::SafeString("Wait");
    if (!animator->isAnim((*(sead::SafeString*)checkAnimName))) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        if (animator2->isAnimEnd()) {
            isStartWait = 1;
            goto L18;
        }
    }
    isStartWait = 0;
L18:;
    if (isStartWait != 0) {
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        new (((sead::SafeString*)startAnimName)) sead::SafeString("Wait");
        animator3->startAnim((*(sead::SafeString*)startAnimName));
    }
    PlayerInput* input = mParts->mInput;
    if (input->isTriggerDash()) {
        IUsePlayerAnimator* animator4 = mParts->mAnimator;
        new (((sead::SafeString*)checkAnimName2)) sead::SafeString("DashSign");
        if (!animator4->isAnim((*(sead::SafeString*)checkAnimName2))) {
            isStartDashSign = 1;
            goto L37;
        }
    }
    isStartDashSign = 0;
L37:;
    if (isStartDashSign != 0) {
        IUsePlayerAnimator* animator5 = mParts->mAnimator;
        new (((sead::SafeString*)startAnimName2)) sead::SafeString("DashSign");
        animator5->startAnim((*(sead::SafeString*)startAnimName2));
    }
}

void PlayerActionWait::end()
{
    PlayerAttack* attack = mParts->mAttack;
    if (attack) attack->invalidate();
    PlayerGroundSpeedAverage* groundSpeedAverage = mGroundSpeedAverage;
    groundSpeedAverage->reset();
}

PlayerActionWait::PlayerActionWait(PlayerActionParts* parts, PlayerGroundSpeedAverage* groundSpeedAverage)
{
    mParts = parts;
    mGroundSpeedAverage = groundSpeedAverage;
}
