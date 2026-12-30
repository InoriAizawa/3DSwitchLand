#include "Player/PlayerActionSwimSurface.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSquat.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerBodyTilt.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSwimVelocity.hpp"
#include "Player/PlayerWaterFlow.hpp"
#include "Player/PlayerWaterHeightChecker.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionSwimSurface::updateAnim()
{
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    s32 v3;
    PlayerInput* input = mParts->mInput;
    if (input->isTriggerPaddle()) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString("SwimStand");
        if (animator->isAnim((*(sead::SafeString*)string2))) {
            IUsePlayerAnimator* animator2 = mParts->mAnimator;
            f32 x9 = animator2->getAnimFrame();
            PlayerConst* playerConst = rp::getPlayerConst();
            if (!((f32)(u32)playerConst->getSwimStandAnimFrame() <= x9)) {
                v3 = 0;
                goto L28;
            }
        }
        v3 = 1;
    L28:;
        if (v3 != 0) {
            IUsePlayerAnimator* animator3 = mParts->mAnimator;
            new (((sead::SafeString*)string)) sead::SafeString("SwimStand");
            animator3->startAnim((*(sead::SafeString*)string));
        }
    }
    IUsePlayerAnimator* animator4 = mParts->mAnimator;
    if (animator4->isAnimEnd()) {
        IUsePlayerAnimator* animator5 = mParts->mAnimator;
        new (((sead::SafeString*)string3)) sead::SafeString("SwimStandSurface");
        animator5->startAnim((*(sead::SafeString*)string3));
    }
}

void PlayerActionSwimSurface::moveCollision()
{
    PlayerActionParts* parts = mParts;
    rp::movePlayerCollision(parts->mCollision, parts->mProperty);
}

void PlayerActionSwimSurface::setup()
{
    s32 string2[2];
    s32 string[2];
    bool v2;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string2)) sead::SafeString("SwimStand");
    if (animator->isAnim((*(sead::SafeString*)string2))) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        v2 = animator2->isAnimEnd();
        if (!v2) goto L17;
    }
    v2 = true;
L17:;
    if (v2) {
        PlayerActionParts* parts = mParts;
        PlayerProperty* property = parts->mProperty;
        f32 y = property->mVelocity.y;
        f32 z = property->mVelocity.z;
        f32 x9 = property->mVelocity.x * property->mOppositeGravity.x;
        f32 y2 = property->mOppositeGravity.y;
        f32 z2 = property->mOppositeGravity.z;
        IUsePlayerAnimator* animator3 = parts->mAnimator;
        field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_003D9C3C;
        if (!(x9 + y * y2 + z * z2 > 0.0f)) {
            ((sead::SafeString*)string)->mStringTop = "SwimStandSurface";
            animator3->startAnim((*(sead::SafeString*)string));
        } else {
            ((sead::SafeString*)string)->mStringTop = "SwimStand";
            animator3->startAnim((*(sead::SafeString*)string));
        }
    }
    PlayerAttack* attack = mParts->mAttack;
    attack->validate();
    PlayerBodyTilt* bodyTilt = mBodyTilt;
    bodyTilt->start();
    mNoPaddleFrame = 0;
}

void PlayerActionSwimSurface::move()
{
    s32 b58[14];
    PlayerConst* playerConst2;
    s32 v7;
    PlayerConst* playerConst = rp::getPlayerConst();
    sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
    PlayerWaterFlow* waterFlow = mWaterFlow;
    ((sead::Vector3f*)((s32)b58 + 0x24))->setSub(*vector3f, waterFlow->getWaterFlow());
    copy<3>((void*)((s32)b58 + 0xC), (void*)((s32)b58 + 0x24));
    f32 speedV = rp::removeVelocityDir((sead::Vector3f*)((s32)b58 + 0xC), mParts->mProperty->mOppositeGravity);
    u32 swimSurfaceWaitFrame = playerConst->getSwimSurfaceWaitFrame();
    f32 x9 = (f32)(u32)mNoPaddleFrame - (f32)(u32)swimSurfaceWaitFrame;
    f32 sinkRate = x9 / (f32)(u32)playerConst->getSwimSurfaceSinkFrame();
    if (sinkRate < 0.0f) {
        sinkRate = 0.0f;
    } else if (sinkRate > 1.0f) {
        sinkRate = 1.0f;
    }
    PlayerInput* input = mParts->mInput;
    if (input->isTriggerPaddle()) {
        mNoPaddleFrame = 0;
    } else {
        mNoPaddleFrame++;
    }
    f32 swimSurfaceGravityAccel3 = playerConst->getSwimSurfaceGravityAccel();
    f32 x15 = rp::calcPlayerSwimSpeedV(mParts->mInput, speedV, swimSurfaceGravityAccel3);
    PlayerWaterHeightChecker* waterHeightChecker = mWaterHeightChecker;
    f32 nextSpeedV = x15;
    if (waterHeightChecker->isFoundSurface()) {
        f32 swimSurfaceSpeedRate3 = playerConst->getSwimSurfaceSpeedRate();
        f32 surfaceRate = 1.0f - sinkRate;
        PlayerWaterHeightChecker* waterHeightChecker2 = mWaterHeightChecker;
        f32 x25 = (sinkRate + swimSurfaceSpeedRate3 * surfaceRate) * nextSpeedV;
        f32 height_ = waterHeightChecker2->getHeight();
        if (mFigureStatus->mFigure == cPlayerFigure_Mini) {
            playerConst2 = rp::getPlayerConst();
            v7 = field<s32>(field<s32>(playerConst2, 0x0), 0x3CC);
        } else {
            playerConst2 = rp::getPlayerConst();
            v7 = field<s32>(field<s32>(playerConst2, 0x0), 0x3C8);
        }
        f32 heightDiff = height_ - ((f32 (*)(s32))v7)((s32)playerConst2);
        nextSpeedV = x25 + heightDiff * playerConst->getSwimSurfacePullRate() * surfaceRate;
    }
    PlayerActionParts* parts = mParts;
    rp::updatePlayerSwimVelocityH((sead::Vector3f*)((s32)b58 + 0xC), parts->mInput, parts->mProperty, parts->mCollision, false);
    PlayerProperty* property = mParts->mProperty;
    ((sead::Vector3f*)((s32)b58 + 0x28))->setMul(property->mOppositeGravity, nextSpeedV);
    copy<3>((void*)((s32)b58 + 0x18), (void*)((s32)b58 + 0x28));
    ((sead::Vector3f*)((s32)b58 + 0x28))->setAdd(*(sead::Vector3f*)((s32)b58 + 0xC), *(sead::Vector3f*)((s32)b58 + 0x18));
    copy<3>(b58, (void*)((s32)b58 + 0x28));
    PlayerWaterFlow* waterFlow7 = mWaterFlow;
    ((sead::Vector3f*)((s32)b58 + 0x28))->setAdd(*(sead::Vector3f*)b58, waterFlow7->getWaterFlow());
    copy<3>(&property->mVelocity, (void*)((s32)b58 + 0x28));
    PlayerActionParts* parts2 = mParts;
    rp::turnPlayerFrontToInput(parts2->mProperty, parts2->mInput);
    updateAnim();
}

void PlayerActionSwimSurface::end()
{
    PlayerBodyTilt* bodyTilt = mBodyTilt;
    bodyTilt->end();
    PlayerAttack* attack = mParts->mAttack;
    attack->invalidate();
}

PlayerActionSwimSurface::PlayerActionSwimSurface(PlayerActionParts* parts, PlayerFigureStatus* figureStatus, PlayerWaterFlow* waterFlow, PlayerWaterHeightChecker* waterHeightChecker, PlayerBodyTilt* bodyTilt)
{
    mParts = parts;
    mNoPaddleFrame = 0;
    mFigureStatus = figureStatus;
    mWaterFlow = waterFlow;
    mWaterHeightChecker = waterHeightChecker;
    mBodyTilt = bodyTilt;
}
