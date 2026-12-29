#include "Player/PlayerActionSwimHipDrop.hpp"

#include "Math/Vector.hpp"
#include "Player/IUsePlayerHipDropLand.hpp"
#include "Player/PlayerActionStatue.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerActionSwimHipDropState.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSpeedConverge.hpp"
#include "Player/PlayerVerticalLimitSkipFlag.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionSwimHipDrop::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    bool v = collision->isOnGround();
    PlayerCollision* collision2 = mParts->mCollision;
    if (!v) {
        collision2->moveInAir();
        return;
    }
    collision2->moveOnGround();
}

void PlayerActionSwimHipDrop::setup()
{
    mState = cPlayerActionSwimHipDropState_Start;
    mStateFrame = 0;
    PlayerProperty* property = mParts->mProperty;
    property->mVelocity.x = 0.0f;
    property->mVelocity.y = 0.0f;
    property->mVelocity.z = 0.0f;
    PlayerVerticalLimitSkipFlag* activeFlag = mActiveFlag;
    activeFlag->on();
}

void PlayerActionSwimHipDrop::move()
{
    PlayerActionSwimHipDropState nextState = mNextState;
    if (nextState != cPlayerActionSwimHipDropState_None) {
        mState = nextState;
        mNextState = cPlayerActionSwimHipDropState_None;
        mStateFrame = 0;
    }
    PlayerActionSwimHipDropState state = mState;
    if (state == cPlayerActionSwimHipDropState_Start) {
        updateStart();
    } else if (state == cPlayerActionSwimHipDropState_Drop) {
        updateDrop();
    } else if (state == cPlayerActionSwimHipDropState_Land) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        if (animator->isAnimEnd()) {
            mState = cPlayerActionSwimHipDropState_End;
            mStateFrame = 0;
        }
    }
    mStateFrame = (s32)mStateFrame + 1;
}

void PlayerActionSwimHipDrop::updateDrop()
{
    s32 b38[7];
    if ((s32)mStateFrame == 0) mGroundFrame = 0;
    PlayerCollision* collision = mParts->mCollision;
    if (!collision->isOnGround()) {
        mGroundFrame = 0;
    } else {
        mGroundFrame = (s32)mGroundFrame + 1;
    }
    PlayerProperty* property = mParts->mProperty;
    f32 x5 = property->mVelocity.x * property->mGravity.x + property->mVelocity.y * property->mGravity.y + property->mVelocity.z * property->mGravity.z;
    ((sead::Vector3f*)((s32)b38 + 0xC))->setMul(property->mGravity, x5);
    copy<3>(b38, (void*)((s32)b38 + 0xC));
    property->mVelocity.setSub(property->mVelocity, *(sead::Vector3f*)b38);
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 newDropSpeed = rp::convergeSpeed(x5, 0.0f, playerConst->getSwimHipDropBrakeAccel());
    PlayerProperty* property2 = mParts->mProperty;
    ((sead::Vector3f*)((s32)b38 + 0xC))->setMul(property2->mGravity, newDropSpeed);
    copy<3>(b38, (void*)((s32)b38 + 0xC));
    property2->mVelocity.setAdd(property2->mVelocity, *(sead::Vector3f*)b38);
    if ((s32)mGroundFrame != 0) {
        IUsePlayerHipDropLand* hipDropListener = mHipDropListener;
        hipDropListener->onHipDropLand();
    }
    u32 swimHipDropLandFrame = playerConst->getSwimHipDropLandFrame();
    u32 groundFrame = mGroundFrame;
    if (swimHipDropLandFrame > groundFrame) {
        if ((s32)groundFrame == 0 && playerConst->getSwimHipDropEndSpeed() > newDropSpeed) {
            mState = cPlayerActionSwimHipDropState_End;
            mStateFrame = 0;
        }
    } else {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new ((void*)((s32)b38 + 16)) sead::SafeString("SwimHipDropLand");
        animator->startAnim(*(sead::SafeString*)((s32)b38 + 16));
        PlayerProperty* property3 = mParts->mProperty;
        property3->mVelocity.x = 0.0f;
        property3->mVelocity.y = 0.0f;
        property3->mVelocity.z = 0.0f;
        mState = cPlayerActionSwimHipDropState_Land;
        mStateFrame = 0;
    }
}

void PlayerActionSwimHipDrop::updateStart()
{
    s32 animName2[2];
    s32 animName[2];
    sead::Vector3f dropVelocity;
    if ((s32)mStateFrame == 0) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)animName)) sead::SafeString("SwimHipDropStart");
        animator->startAnim((*(sead::SafeString*)animName));
    }
    IUsePlayerAnimator* animator2 = mParts->mAnimator;
    if (animator2->isAnimEnd()) {
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        new (((sead::SafeString*)animName2)) sead::SafeString("SwimHipDrop");
        animator3->startAnim((*(sead::SafeString*)animName2));
        PlayerProperty* property = mParts->mProperty;
        PlayerConst* playerConst = rp::getPlayerConst();
        dropVelocity.setMul(property->mGravity, playerConst->getSwimHipDropSpeed());
        property->mVelocity = dropVelocity;
        mState = cPlayerActionSwimHipDropState_Drop;
        mStateFrame = 0;
    }
}

void PlayerActionSwimHipDrop::end()
{
    PlayerVerticalLimitSkipFlag* activeFlag = mActiveFlag;
    activeFlag->off();
}

PlayerActionSwimHipDrop::PlayerActionSwimHipDrop(PlayerActionParts* parts, PlayerVerticalLimitSkipFlag* activeFlag)
{
    mParts = parts;
    mState = cPlayerActionSwimHipDropState_None;
    mNextState = cPlayerActionSwimHipDropState_None;
    mActiveFlag = activeFlag;
    mStateFrame = 0;
    void* p = operator new(4);
    if (p) field<s32>(p, 0x0) = (s32)data_003D0FA8;
    mHipDropListener = (IUsePlayerHipDropLand*)p;
    mGroundFrame = 0;
}
