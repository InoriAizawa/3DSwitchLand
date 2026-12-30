#include "Player/PlayerActionJump.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionMove_8.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerGroundSpeedAverage.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerJumpSpeed.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerMoveDistance.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void rp::startPlayerJump(PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, f32 speed)
{
    sead::Vector3f velocityH2;
    sead::Vector3f jumpVelocity;
    sead::Vector3f velocityH;
    rp::getPlayerConst();
    al::verticalizeVec(&velocityH, property->mUpVec, property->mVelocity);
    if (!al::isNearZero(velocityH, 0.001f)) {
        al::normalize(&velocityH);
        property->mFrontVec = velocityH;
    }
    if (!input->isMove()) {
        property->mVelocity.x = 0.0f;
        property->mVelocity.y = 0.0f;
        property->mVelocity.z = 0.0f;
    } else if (collision->isOnGround()) {
        property->mVelocity.y = 0.0f;
    }
    velocityH2.setMul(property->mOppositeGravity, speed);
    jumpVelocity = velocityH2;
    property->mVelocity.setAdd(property->mVelocity, jumpVelocity);
    collision->takeOverGroundVelocity();
}

void PlayerActionJump::moveCollision()
{
    PlayerActionAir::moveCollision();
}

void PlayerActionJump::setup()
{
    s32 b58[16];
    PlayerConst* playerConst = rp::getPlayerConst();
    resetJumpHoldTimer();
    s32 count = mJumpCounter->mCount;
    if (count == 1) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (b58) sead::SafeString("Jump2");
        animator->startAnim(*(sead::SafeString*)b58);
    } else {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        field<s32>(b58, 0x0) = (s32)data_003D9C3C;
        if (count == 2) {
            field<s32>(b58, 0x4) = (s32)"Jump3";
            animator2->startAnim(*(sead::SafeString*)b58);
        } else {
            field<s32>(b58, 0x4) = (s32)"Jump";
            animator2->startAnim(*(sead::SafeString*)b58);
        }
    }
    mIsHoldJumpFromStart = true;
    mSoundFrame = 0xA;
    mHoldFrame = 0;
    PlayerMoveDistance* moveDistance = mMoveDistance;
    f32 jumpSpeed = rp::calcJumpSpeed(moveDistance->getMoveDistance(), mParts->mProperty->mUpVec, 1.0f);
    PlayerProperty* property = mParts->mProperty;
    al::verticalizeVec((sead::Vector3f*)((s32)b58 + 0x24), property->mOppositeGravity, property->mVelocity);
    sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
    velocity->setSub(*velocity, *(sead::Vector3f*)((s32)b58 + 0x24));
    f32 dashSpeedMax3 = playerConst->getDashSpeedMax();
    PlayerGroundSpeedAverage* groundSpeedAverage = mGroundSpeedAverage;
    f32 speedMax = dashSpeedMax3;
    f32 averageSpeed = groundSpeedAverage->getAverage();
    f32 x26 = field<f32>(b58, 0x24);
    if (speedMax < averageSpeed) averageSpeed = speedMax;
    f32 x27 = field<f32>(b58, 0x28);
    f32 x28 = field<f32>(b58, 0x2C);
    f32 speedH = __builtin_sqrtf(x26 * x26 + x27 * x27 + x28 * x28);
    if (speedH > 0.0f) {
        f32 speedScale = averageSpeed / speedH;
        field<f32>(b58, 0x24) = x26 * speedScale;
        field<f32>(b58, 0x28) = x27 * speedScale;
        field<f32>(b58, 0x2C) = x28 * speedScale;
    }
    PlayerInput* input = mParts->mInput;
    if (input->isMove()) {
        PlayerInput* input2 = mParts->mInput;
        sead::Vector3f* moveInput = &input2->getMoveInput();
        al::verticalizeVec((sead::Vector3f*)((s32)b58 + 0x18), mParts->mProperty->mOppositeGravity, *moveInput);
        copy<3>((void*)((s32)b58 + 4), (void*)((s32)b58 + 0x24));
        if (!al::normalizeOrZero((sead::Vector3f*)((s32)b58 + 0x18)) && !al::normalizeOrZero((sead::Vector3f*)((s32)b58 + 4))) {
            f32 snapDegree = playerConst->getJumpFrontSnapDegree();
            f32 cosAngle = field<f32>(b58, 0x18) * field<f32>(b58, 0x4) + field<f32>(b58, 0x1C) * field<f32>(b58, 0x8) + field<f32>(b58, 0x20) * field<f32>(b58, 0xC);
            if (cosAngle >= cosF(snapDegree * 0.017453292f)) {
                f32 x51 = field<f32>(b58, 0x24);
                f32 x52 = field<f32>(b58, 0x28);
                f32 x53 = field<f32>(b58, 0x2C);
                ((sead::Vector3f*)((s32)b58 + 0x30))->setMul(*(sead::Vector3f*)((s32)b58 + 0x18), __builtin_sqrtf(x51 * x51 + x52 * x52 + x53 * x53));
                copy<3>((void*)((s32)b58 + 0x24), (void*)((s32)b58 + 0x30));
            }
        }
    }
    sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
    vector3f2->setAdd(*vector3f2, *(sead::Vector3f*)((s32)b58 + 0x24));
    PlayerActionParts* parts = mParts;
    rp::startPlayerJump(parts->mProperty, parts->mInput, parts->mCollision, jumpSpeed);
    PlayerActionAir::setup();
}

void PlayerActionJump::move()
{
    s32 seName[2];
    s32 soundFrame;
    PlayerActionAir::move();
    if (mIsHoldJumpFromStart) {
        PlayerInput* input = mParts->mInput;
        if (!input->isHoldJump()) {
            mIsHoldJumpFromStart = false;
            mHoldFrame = 0;
            soundFrame = mSoundFrame;
        } else {
            s32 soundFrame2 = mSoundFrame;
            mHoldFrame++;
            if (soundFrame2 > 0) goto L1D;
            soundFrame = soundFrame2 + 1;
            mSoundFrame = soundFrame;
        }
        if (soundFrame <= 0) return;
    L1D:;
        PlayerSound* sound = mParts->mSound;
        new (((sead::SafeString*)seName)) sead::SafeString("SePmLvJumpS");
        sound->holdSe((*(sead::SafeString*)seName), 2);
        mSoundFrame--;
    }
}

PlayerActionJump::PlayerActionJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerJumpCounter* jumpCounter, PlayerGroundSpeedAverage* groundSpeedAverage, PlayerActionMove_8* moveFrameResetter, PlayerMoveDistance* moveDistance)
    : PlayerActionAir(parts, flag)
{
    mIsHoldJumpFromStart = false;
    mHoldFrame = 0;
    mSoundFrame = 0;
    mJumpCounter = jumpCounter;
    mGroundSpeedAverage = groundSpeedAverage;
    mMoveFrameResetter = moveFrameResetter;
    mMoveDistance = moveDistance;
    PlayerConst* playerConst = rp::getPlayerConst();
    createJumpHoldTimer(playerConst->getJumpHoldFrame());
}

void PlayerJumpCounter::countUp()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    u32 jumpCountMax = playerConst->getJumpCountMax();
    s32 count = mCount;
    if (jumpCountMax > (u32)count) {
        mFrame = 0;
        mCount = count + 1;
    } else {
        mCount = 0;
    }
}

void PlayerActionJump::end()
{
    PlayerJumpCounter* jumpCounter = mJumpCounter;
    if (jumpCounter) jumpCounter->countUp();
    void* moveFrameResetter = mMoveFrameResetter;
    vcall<void>(moveFrameResetter, 0x4);
    PlayerActionAir::end();
}
