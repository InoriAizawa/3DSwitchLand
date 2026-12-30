#include "Player/PlayerActionFallSlowly.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerFallSlowlyState.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionFallSlowly::updateFront()
{
    s32 b64[19];
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerActionParts* parts = mParts;
    PlayerInput* input = parts->mInput;
    sead::Vector3f* vector3f = &parts->mProperty->mOppositeGravity;
    sead::Vector3f* moveInput = &input->getMoveInput();
    s32 x = bits(moveInput->x);
    s32 y = bits(moveInput->y);
    field<s32>(b64, 0x8) = bits(moveInput->z);
    field<s32>(b64, 0x0) = x;
    field<s32>(b64, 0x4) = y;
    al::normalize((sead::Vector3f*)b64);
    PlayerProperty* property = mParts->mProperty;
    s32 x6 = bits(property->mFrontVec.x);
    s32 y2 = bits(property->mFrontVec.y);
    field<s32>(b64, 0x44) = bits(property->mFrontVec.z);
    field<s32>(b64, 0x3C) = x6;
    field<s32>(b64, 0x40) = y2;
    al::verticalizeDir((sead::Vector3f*)((s32)b64 + 0x3C), *vector3f, *(sead::Vector3f*)b64);
    PlayerProperty* property2 = mParts->mProperty;
    property2->mFrontVec.x = field<f32>(b64, 0x0);
    property2->mFrontVec.y = field<f32>(b64, 0x4);
    property2->mFrontVec.z = field<f32>(b64, 0x8);
    sead::Vector3f* vector3f2 = &mParts->mProperty->mFrontVec;
    if (field<f32>(b64, 0x3C) * vector3f2->x + field<f32>(b64, 0x40) * vector3f2->y + field<f32>(b64, 0x44) * vector3f2->z < 6.123032e-17f) {
        crossProduct((sead::Vector3f*)((s32)b64 + 0x14), vector3f, (sead::Vector3f*)((s32)b64 + 0x3C));
        al::verticalizeDir((sead::Vector3f*)((s32)b64 + 0x14), *vector3f, *(sead::Vector3f*)((s32)b64 + 0x14));
        if (field<f32>(b64, 0x14) * field<f32>(b64, 0x0) + field<f32>(b64, 0x18) * field<f32>(b64, 0x4) + field<f32>(b64, 0x1C) * field<f32>(b64, 0x8) < 0.0f) ((sead::Vector3f*)((s32)b64 + 0x14))->setMul(*(sead::Vector3f*)((s32)b64 + 0x14), -1.0f);
        copy<3>(&mParts->mProperty->mFrontVec, (void*)((s32)b64 + 0x14));
    }
    f32 airTurnRate3 = playerConst->getAirTurnRate();
    sead::Vector3f* vector3f3 = &mParts->mProperty->mFrontVec;
    ((sead::Vector3f*)((s32)b64 + 16))->setMul(*vector3f3, airTurnRate3);
    copy<3>((void*)((s32)b64 + 0x2C), (void*)((s32)b64 + 16));
    ((sead::Vector3f*)((s32)b64 + 0xC))->setMul(*(sead::Vector3f*)((s32)b64 + 0x3C), 1.0f - airTurnRate3);
    copy<3>((void*)((s32)b64 + 32), (void*)((s32)b64 + 0xC));
    ((sead::Vector3f*)((s32)b64 + 0xC))->setAdd(*(sead::Vector3f*)((s32)b64 + 0x2C), *(sead::Vector3f*)((s32)b64 + 32));
    copy<3>(vector3f3, (void*)((s32)b64 + 0xC));
    al::normalize(&mParts->mProperty->mFrontVec);
    PlayerActionParts* parts2 = mParts;
    PlayerProperty* property3 = parts2->mProperty;
    mStartFront = property3->mFrontVec;
    crossProduct(&mStartSide, &parts2->mProperty->mUpVec, &mStartFront);
    al::normalize(&mStartSide);
}

void PlayerActionFallSlowly::setup()
{
    s32 string[2];
    PlayerActionAir::setup();
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("FallSlowly");
    animator->startAnim((*(sead::SafeString*)string));
    PlayerConst* playerConst = rp::getPlayerConst();
    mSideSpeedRate = playerConst->getFallSlowlySideSpeedRate();
    PlayerFallSlowlyState* state = mState;
    if (state->isFirst()) mGravityAccel = 0.0f;
    PlayerFallSlowlyState* state2 = mState;
    state2->start();
}

void PlayerActionFallSlowly::move()
{
    sead::Vector3f vector;
    PlayerFallSlowlyState* state = mState;
    if (state->isBrake()) {
        PlayerProperty* property = mParts->mProperty;
        al::parallelizeVec(&vector, property->mOppositeGravity, property->mVelocity);
        sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
        vector3f->setSub(*vector3f, vector);
        PlayerConst* playerConst = rp::getPlayerConst();
        vector.setMul(vector, playerConst->getFallSlowlyBrakeRate());
        sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
        vector3f2->setAdd(*vector3f2, vector);
        f32 x20 = vector.x;
        f32 y = vector.y;
        f32 z = vector.z;
        if (x20 * x20 + y * y + z * z < 1.0f) {
            PlayerFallSlowlyState* state2 = mState;
            state2->endBrake();
        }
    }
    PlayerActionAir::move();
    PlayerConst* playerConst2 = rp::getPlayerConst();
    PlayerConst* playerConst3 = rp::getPlayerConst();
    f32 x29 = playerConst2->getGravityAccel();
    f32 x30 = x29 * playerConst3->getFallSlowlyGravityRate();
    if (mGravityAccel < x30) {
        PlayerConst* playerConst4 = rp::getPlayerConst();
        f32 fallSlowlyGravityAddition3 = playerConst4->getFallSlowlyGravityAddition();
        f32 x31 = fallSlowlyGravityAddition3 + mGravityAccel;
        mGravityAccel = x31;
        if (!(x31 > x30)) x30 = x31;
        mGravityAccel = x30;
    }
}

PlayerActionFallSlowly::PlayerActionFallSlowly(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerFallSlowlyState* state)
    : PlayerActionAir(parts, flag)
{
    mState = state;
    mGravityAccel = 0.0f;
    mIsTurned = false;
    mIsBrakeAtMaxFallSpeed = false;
}

f32 PlayerActionFallSlowly::getGravityAccel()
{
    return mGravityAccel;
}

f32 PlayerActionFallSlowly::getMaxFallSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getFallSlowlySpeedMax();
}

const char* PlayerActionFallSlowly::getFallAnimName()
{
    return NULL;
}
