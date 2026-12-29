#include "Player/PlayerActionRolling.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/IUsePlayerInputFrame.hpp"
#include "Player/IUsePlayerTailAttack.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerRollingParam.hpp"
#include "Player/PlayerSensorTrigger.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

f32 rp::applyStickDeadZone(f32 value)
{
    f32 sign = !(value < 0.0f) ? 1.0f : -1.0f;
    f32 rate = (value * sign - 0.1f) * 1.1111112f;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    return rate * sign;
}

void PlayerActionRolling::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveOnGround();
}

void PlayerActionRolling::setup()
{
    sead::Vector3f vector;
    PlayerProperty* property = mParts->mProperty;
    PlayerRollingParam* param = mParam;
    vector.setMul(property->mFrontVec, param->getStartSpeed());
    property->mVelocity = vector;
    if (!mFigureStatus->isRaccoonDog()) {
        PlayerWearBox* wearBox = mWearBox;
        bool isWearBox = wearBox->isWear();
        IUsePlayerAnimator* animator = mParts->mAnimator;
        PlayerRollingParam* param2 = mParam;
        if (!isWearBox) {
            sead::SafeString actionName(param2->getActionName());
            animator->startAnim(actionName);
        } else {
            sead::SafeString wearBoxActionName(param2->getWearBoxActionName());
            animator->startAnim(wearBoxActionName);
        }
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        PlayerRollingParam* param3 = mParam;
        sead::SafeString rollingName(param3->getActionName());
        mSideAccelFrame = toUInt(animator2->getAnimFrameMaxByName(rollingName) + 1.0f);
        mIsTailAttack = false;
    } else {
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        PlayerRollingParam* param4 = mParam;
        sead::SafeString tailAttackName(param4->getActionName());
        mTailAttackEndFrame = toUInt(animator3->getAnimFrameMaxByName(tailAttackName));
        IUsePlayerAnimator* animator4 = mParts->mAnimator;
        sead::SafeString groundName("TailAttackSquatGround");
        animator4->startAnim(groundName);
        IUsePlayerTailAttack* tailAttack = mTailAttack;
        tailAttack->validateTailAttackSensor();
        mIsTailAttack = true;
        mTailAttackFrame = 0;
    }
    IUsePlayerInputFrame* inputTriggerResetter = mParts->mInputTriggerResetter;
    inputTriggerResetter->resetTriggerFrames();
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->startSquat();
    mFrame = 0;
}

void PlayerActionRolling::move()
{
    s32 splitVelocity[13];
    PlayerConst* playerConst = rp::getPlayerConst();
    mFrame = (s32)mFrame + 1;
    new (splitVelocity) PlayerSplitVelocity(mParts->mProperty);
    PlayerCollision* collision = mParts->mCollision;
    if (collision->isOnGround()) {
        PlayerRollingParam* param = mParam;
        f32 slowDownFrame = param->getBrakeStartFrame();
        if (slowDownFrame <= (f32)(u32)mFrame) {
            PlayerRollingParam* param2 = mParam;
            ((PlayerSplitVelocity*)splitVelocity)->scaleFront(param2->getFrontBrakeRate());
        }
    }
    PlayerRollingParam* param3 = mParam;
    if (mSideAccelFrame == 0) {
        ((PlayerSplitVelocity*)splitVelocity)->scaleSide(param3->getSideBrakeRate());
    } else {
        f32 sideSpeedMax3 = param3->getSideSpeedMax();
        PlayerRollingParam* param4 = mParam;
        f32 sideSpeedMax_ = sideSpeedMax3;
        f32 sideBrakeRate8 = param4->getSideBrakeRate();
        PlayerRollingParam* param5 = mParam;
        f32 sideBrakeRate_ = sideBrakeRate8;
        f32 sideAccel_ = param5->getSideAccel();
        ((PlayerSplitVelocity*)splitVelocity)->accelerateSide(mParts->mInput, sideAccel_, sideBrakeRate_, sideSpeedMax_);
        mSideAccelFrame--;
    }
    if (mTrigger->isOn(cPlayerSensorTrigger_Trample)) ((PlayerSplitVelocity*)splitVelocity)->setFallSpeed(playerConst->getRollingTrampleFallSpeed());
    ((PlayerSplitVelocity*)splitVelocity)->addGravity(playerConst->getGravityAccel());
    ((PlayerSplitVelocity*)splitVelocity)->apply();
    if (mIsTailAttack) {
        if (!mFigureStatus->isRaccoonDog()) {
            IUsePlayerTailAttack* tailAttack = mTailAttack;
            tailAttack->invalidateTailAttackSensor();
        }
        mTailAttackFrame++;
    }
}

void PlayerActionRolling::end()
{
    if (mIsTailAttack) {
        IUsePlayerTailAttack* tailAttack = mTailAttack;
        tailAttack->invalidateTailAttackSensor();
    }
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->endSquat();
}

PlayerActionRolling::PlayerActionRolling(PlayerRollingParam* param, PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger, PlayerTrigger* trigger, PlayerFigureStatus* figureStatus, IUsePlayerTailAttack* tailAttack, PlayerWearBox* wearBox)
{
    mFrame = 0;
    mIsTailAttack = false;
    mTailAttackFrame = 0;
    mTailAttackEndFrame = 0;
    mParam = param;
    mSideAccelFrame = 0;
    mParts = parts;
    mCollisionSizeChanger = collisionSizeChanger;
    mTrigger = trigger;
    mFigureStatus = figureStatus;
    mTailAttack = tailAttack;
    mWearBox = wearBox;
}

void PlayerSplitVelocity::addGravity(f32 accel)
{
    sead::Vector3f gravityVelocity;
    sead::Vector3f vector;
    vector.setMul(mProperty->mGravity, accel);
    gravityVelocity = vector;
    mVerticalVelocity.setAdd(mVerticalVelocity, gravityVelocity);
}

void PlayerSplitVelocity::setFallSpeed(f32 speed)
{
    sead::Vector3f fallVelocity;
    sead::Vector3f vector;
    al::verticalizeVec(&mVerticalVelocity, mProperty->mGravity, mVerticalVelocity);
    vector.setMul(mProperty->mGravity, speed);
    fallVelocity = vector;
    mVerticalVelocity.setAdd(mVerticalVelocity, fallVelocity);
}

void PlayerSplitVelocity::scaleSide(f32 rate)
{
    mSideVelocity.setMul(mSideVelocity, rate);
}

void PlayerSplitVelocity::scaleFront(f32 rate)
{
    mFrontVelocity.setMul(mFrontVelocity, rate);
}

void PlayerSplitVelocity::accelerateSide(PlayerInput* input, f32 accel, f32 brakeRate, f32 maxSpeed)
{
    sead::Vector3f addVelocity;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    sead::Vector3f* moveInput = &input->getMoveInput();
    f32 inputRate = rp::applyStickDeadZone(moveInput->x * mSideDir.x + moveInput->y * mSideDir.y + moveInput->z * mSideDir.z);
    if (inputRate == 0.0f) {
        mSideVelocity.setMul(mSideVelocity, brakeRate);
        return;
    }
    vector.setMul(mSideDir, accel * inputRate);
    addVelocity = vector;
    mSideVelocity.setAdd(mSideVelocity, addVelocity);
    f32 x12 = mSideVelocity.x;
    y = mSideVelocity.y;
    z = mSideVelocity.z;
    f32 speedSq = x12 * x12 + y * y + z * z;
    if (speedSq > maxSpeed * maxSpeed && __builtin_sqrtf(speedSq) > 0.0f) {
        f32 limitRate = maxSpeed / __builtin_sqrtf(speedSq);
        mSideVelocity.x = x12 * limitRate;
        mSideVelocity.y = y * limitRate;
        mSideVelocity.z = z * limitRate;
    }
}

void PlayerSplitVelocity::apply()
{
    sead::Vector3f newVelocity;
    sead::Vector3f horizontalVelocity;
    sead::Vector3f vector;
    sead::Vector3f* velocity = &mProperty->mVelocity;
    vector.setAdd(mFrontVelocity, mSideVelocity);
    horizontalVelocity = vector;
    newVelocity.setAdd(horizontalVelocity, mVerticalVelocity);
    *velocity = newVelocity;
}

PlayerSplitVelocity::PlayerSplitVelocity(PlayerProperty* property)
{
    sead::Vector3f verticalVelocity;
    sead::Vector3f restVelocity;
    sead::Vector3f vector;
    mProperty = property;
    crossProduct(&mSideDir, &property->mUpVec, &property->mFrontVec);
    al::normalize(&mSideDir);
    PlayerProperty* property2 = mProperty;
    al::parallelizeVec(&mFrontVelocity, property2->mFrontVec, property2->mVelocity);
    al::parallelizeVec(&mSideVelocity, mSideDir, mProperty->mVelocity);
    vector.setSub(mProperty->mVelocity, mFrontVelocity);
    restVelocity = vector;
    verticalVelocity.setSub(restVelocity, mSideVelocity);
    f32 y = verticalVelocity.y;
    f32 z = verticalVelocity.z;
    mVerticalVelocity.x = verticalVelocity.x;
    mVerticalVelocity.y = y;
    mVerticalVelocity.z = z;
}
