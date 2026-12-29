#include "Player/PlayerActionMove.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerSuperStarDashCounter.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

f32 rp::accelPlayerSpeed(f32 speed, f32 maxSpeed, f32 accel)
{
    rp::getPlayerConst();
    f32 newSpeed = speed + accel;
    if (newSpeed > maxSpeed) newSpeed = maxSpeed;
    return newSpeed;
}

f32 rp::cutPlayerSpeed(f32 speed, f32 minSpeed)
{
    if (speed < minSpeed) speed = 0.0f;
    return speed;
}

void PlayerActionMove::updateAnimRate(bool isBrake, f32 speed)
{
    f32 animRate = 3.0f;
    f32 dashAnimRate = 2.7272727f;
    PlayerConst* playerConst = rp::getPlayerConst();
    if (!isBrake) {
        f32 animLevel = mAnimLevel;
        if (animLevel <= 2.0f) {
            if (animLevel <= 1.0f) {
                animRate = playerConst->getMoveAnimRate() * speed * 0.1f;
            } else {
                f32 moveAnimRate_ = playerConst->getMoveAnimRate();
                f32 animLevel2 = mAnimLevel;
                animRate = moveAnimRate_ * speed * 0.1f * (2.0f - animLevel2) + (animLevel2 - 1.0f) * animRate;
            }
        } else {
            animRate = (animRate - animLevel) * animRate + (animLevel - 2.0f) * dashAnimRate;
        }
    }
    if (mFigureStatus->mFigure == cPlayerFigure_Mini) {
        animRate = playerConst->getMiniMoveAnimRate() * animRate;
        dashAnimRate = playerConst->getMiniMoveAnimRate() * dashAnimRate;
    }
    f32 dashStartRate = mDashStartRate;
    IUsePlayerAnimator* animator = mAnimator;
    animator->setAnimRate((1.0f - dashStartRate) * animRate + dashAnimRate * dashStartRate);
}

void PlayerActionMove::updateAnimBlend(bool isBrake, f32 speed)
{
    PlayerSuperStarDashCounter* superStarDashCounter;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerInput* input = mInput;
    if (input->isHoldDash()) {
        PlayerConst* playerConst2 = rp::getPlayerConst();
        if (speed > playerConst2->getWalkSpeedMax()) {
            u32 dashStartAnimFrame = playerConst->getDashStartAnimFrame();
            u32 dashStartFrame = mDashStartFrame;
            if (dashStartAnimFrame > dashStartFrame) {
                mDashStartFrame = (s32)dashStartFrame + 1;
                u32 dashStartBlendFrame = playerConst->getDashStartBlendFrame();
                f32 dashStartRate = (f32)(u32)mDashStartFrame / (f32)(u32)dashStartBlendFrame;
                if (dashStartRate < 0.0f) {
                    dashStartRate = 0.0f;
                } else if (dashStartRate > 1.0f) {
                    dashStartRate = 1.0f;
                }
                mDashStartRate = dashStartRate;
                goto L6D;
            }
        }
    }
    mDashStartRate *= 0.8f;
    superStarDashCounter = mSuperStarDashCounter;
    if (!superStarDashCounter->isDashFrameMax()) {
        PlayerInput* input2 = mInput;
        if (input2->isHoldDash()) {
            PlayerConst* playerConst3 = rp::getPlayerConst();
            if (speed > playerConst3->getWalkSpeedMax()) {
                f32 animLevel2 = mAnimLevel;
                mAnimLevel = animLevel2 + (2.0f - animLevel2) * 0.2f;
                goto L6D;
            }
        }
        mDashStartFrame = 0;
        f32 walkRate = speed / playerConst->getWalkSpeedMax();
        if (walkRate < 0.0f) {
            walkRate = 0.0f;
        } else if (walkRate > 1.0f) {
            walkRate = 1.0f;
        }
        f32 animLevel = mAnimLevel;
        mAnimLevel = animLevel + (walkRate - animLevel) * 0.2f;
    } else {
        f32 animLevel3 = mAnimLevel;
        mAnimLevel = animLevel3 + (3.0f - animLevel3) * 0.2f;
    }
L6D:;
    f32 moveWeight = 1.0f - mDashStartRate;
    if (isBrake) {
        IUsePlayerAnimator* animator4 = mAnimator;
        animator4->setBlendWeight(0.0f, moveWeight, 0.0f, 0.0f, mDashStartRate);
        return;
    }
    f32 animLevel4 = mAnimLevel;
    if (animLevel4 > 2.0f) {
        IUsePlayerAnimator* animator3 = mAnimator;
        animator3->setBlendWeight(0.0f, 0.0f, (3.0f - animLevel4) * moveWeight, (animLevel4 - 2.0f) * moveWeight, mDashStartRate);
        return;
    }
    if (animLevel4 > 1.0f) {
        IUsePlayerAnimator* animator2 = mAnimator;
        animator2->setBlendWeight(0.0f, (2.0f - animLevel4) * moveWeight, (animLevel4 - 1.0f) * moveWeight, 0.0f, mDashStartRate);
        return;
    }
    f32 blendRate = (animLevel4 - 0.6f) * 2.5f;
    if (blendRate < 0.0f) {
        blendRate = 0.0f;
    } else if (blendRate > 1.0f) {
        blendRate = 1.0f;
    }
    IUsePlayerAnimator* animator = mAnimator;
    animator->setBlendWeight((1.0f - blendRate) * moveWeight, blendRate * moveWeight, 0.0f, 0.0f, mDashStartRate);
}

void PlayerActionMove::moveCollision()
{
    PlayerCollision* collision = mCollision;
    collision->moveOnGround();
}

void PlayerActionMove::setup()
{
    s32 animName[3];
    sead::Vector3f velocityH;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerProperty* property = mProperty;
    al::verticalizeVec(&velocityH, property->mUpVec, property->mVelocity);
    f32 x5 = velocityH.x;
    f32 y = velocityH.y;
    f32 z = velocityH.z;
    IUsePlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)animName)) sead::SafeString("Move");
    f32 speed = __builtin_sqrtf(x5 * x5 + y * y + z * z);
    animator->startAnim((*(sead::SafeString*)animName));
    PlayerSuperStarDashCounter* superStarDashCounter = mSuperStarDashCounter;
    if (!superStarDashCounter->isDashFrameMax()) {
        PlayerInput* input = mInput;
        if (input->isHoldDash()) {
            PlayerConst* playerConst2 = rp::getPlayerConst();
            if (speed > playerConst2->getWalkSpeedMax()) {
                mAnimLevel = 2.0f;
                mDashStartFrame = playerConst->getDashStartAnimFrame();
                goto L52;
            }
        }
        PlayerConst* playerConst3 = rp::getPlayerConst();
        f32 walkRate = speed / playerConst3->getWalkSpeedMax();
        if (walkRate < 0.0f) {
            walkRate = 0.0f;
        } else if (walkRate > 1.0f) {
            walkRate = 1.0f;
        }
        mAnimLevel = walkRate;
        mDashStartFrame = 0;
    } else {
        mAnimLevel = 3.0f;
        mDashStartFrame = playerConst->getDashStartAnimFrame();
    }
L52:;
    PlayerAttack* attack = mAttack;
    mDashStartRate = 0.0f;
    if (attack) attack->validate();
    mFrame = 0;
    PlayerConst* playerConst4 = rp::getPlayerConst();
    if (playerConst4->getWalkSpeedMax() * 0.95f < speed) {
        mFullSpeedFrame = 0xA;
    } else {
        mFullSpeedFrame = 0;
    }
}

void PlayerActionMove::move()
{
    s32 bf0[44];
    f32 speedMax;
    f32 accel;
    u32 brakeFrame_;
    s32 nextFullSpeedFrame;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerInput* input = mInput;
    sead::Vector3f* moveInput_ = &input->getMoveInput();
    PlayerCollision* collision = mCollision;
    bool isOnGround = collision->isOnGround();
    if (isOnGround) mProperty->removeVerticalVelocity();
    PlayerProperty* property = mProperty;
    s32 y = bits(property->mFrontVec.y);
    s32 z = bits(property->mFrontVec.z);
    field<s32>(bf0, 0x0) = bits(property->mFrontVec.x);
    field<s32>(bf0, 0x4) = y;
    field<s32>(bf0, 0x8) = z;
    al::normalize((sead::Vector3f*)bf0);
    field<f32>(bf0, 0x18) = 0.0f;
    field<f32>(bf0, 0x1C) = 1.0f;
    field<f32>(bf0, 0x20) = 0.0f;
    crossProduct((sead::Vector3f*)((s32)bf0 + 0x28), (sead::Vector3f*)((s32)bf0 + 0x18), (sead::Vector3f*)bf0);
    al::normalize((sead::Vector3f*)((s32)bf0 + 0x28));
    crossProduct((sead::Vector3f*)((s32)bf0 + 0x18), (sead::Vector3f*)bf0, (sead::Vector3f*)((s32)bf0 + 0x28));
    al::normalize((sead::Vector3f*)((s32)bf0 + 0x18));
    PlayerProperty* property2 = mProperty;
    f32 x29 = property2->mVelocity.x;
    f32 y2 = property2->mVelocity.y;
    f32 z2 = property2->mVelocity.z;
    f32 frontSpeed = field<f32>(bf0, 0x0) * x29 + field<f32>(bf0, 0x4) * y2 + field<f32>(bf0, 0x8) * z2;
    f32 upSpeed = field<f32>(bf0, 0x18) * x29 + field<f32>(bf0, 0x1C) * y2 + field<f32>(bf0, 0x20) * z2;
    PlayerInput* input2 = mInput;
    f32 sideSpeed = field<f32>(bf0, 0x28) * x29 + field<f32>(bf0, 0x2C) * y2 + field<f32>(bf0, 0x30) * z2;
    bool isHoldDash = input2->isHoldDash();
    if (!isHoldDash) {
        brakeFrame_ = playerConst->getBrakeFrame();
    } else {
        brakeFrame_ = playerConst->getDashBrakeFrame();
    }
    f32 walkSpeedMax_ = playerConst->getWalkSpeedMax();
    u32 fullSpeedFrame = mFullSpeedFrame;
    if (frontSpeed > walkSpeedMax_ * 0.95f) {
        nextFullSpeedFrame = (s32)fullSpeedFrame + 1;
    } else {
        if (fullSpeedFrame >= 0xA) goto L5D;
        nextFullSpeedFrame = 0;
    }
    mFullSpeedFrame = nextFullSpeedFrame;
L5D:;
    f32 newSideSpeed = rp::brakePlayerSpeed(brakeFrame_, sideSpeed);
    s32 isBrake = 0;
    if (frontSpeed >= -0.1f) {
        PlayerInput* input3 = mInput;
        bool isMove = input3->isMove();
        if (!isMove) {
            if (mFullSpeedFrame < 0xA) {
                frontSpeed = rp::brakePlayerSpeed(1, frontSpeed);
            } else {
                frontSpeed = rp::brakePlayerSpeed(brakeFrame_, frontSpeed);
            }
            isBrake = 1;
        } else {
            f32 x51 = moveInput_->x;
            f32 y3 = moveInput_->y;
            f32 z3 = moveInput_->z;
            field<f32>(bf0, 0xC) = x51;
            field<f32>(bf0, 0x10) = y3;
            field<f32>(bf0, 0x14) = z3;
            al::normalize((sead::Vector3f*)((s32)bf0 + 0xC));
            if (field<f32>(bf0, 0xC) * field<f32>(bf0, 0x0) + field<f32>(bf0, 0x10) * field<f32>(bf0, 0x4) + field<f32>(bf0, 0x14) * field<f32>(bf0, 0x8) >= -0.17364818f) {
                field<f32>(bf0, 0x88) = x51;
                field<f32>(bf0, 0x8C) = y3;
                field<f32>(bf0, 0x90) = z3;
                al::verticalizeVec((sead::Vector3f*)((s32)bf0 + 0x88), *(sead::Vector3f*)((s32)bf0 + 0x18), *(sead::Vector3f*)((s32)bf0 + 0x88));
                al::normalize((sead::Vector3f*)((s32)bf0 + 0x88));
                PlayerSuperStarDashCounter* superStarDashCounter = mSuperStarDashCounter;
                f32 superStarRate = superStarDashCounter->getDashRate();
                if (!(superStarRate > 0.0f)) {
                    PlayerInput* input4 = mInput;
                    bool v18 = input4->isHoldDash();
                    if (!v18) {
                        speedMax = playerConst->getWalkSpeedMax();
                    } else {
                        speedMax = playerConst->getDashSpeedMax();
                    }
                } else {
                    PlayerSuperStarDashCounter* superStarDashCounter2 = mSuperStarDashCounter;
                    f32 starDashRate = superStarDashCounter2->getDashRate();
                    f32 x70 = playerConst->getSuperStarDashSpeed() * starDashRate;
                    speedMax = x70 + playerConst->getDashSpeedMax() * (1.0f - starDashRate);
                }
                f32 x71 = playerConst->getMoveInputRateMin();
                f32 targetSpeed = (x71 + (1.0f - playerConst->getMoveInputRateMin()) * __builtin_sqrtf(x51 * x51 + y3 * y3 + z3 * z3)) * speedMax;
                if (targetSpeed > frontSpeed) {
                    f32 walkSpeedMax14 = playerConst->getWalkSpeedMax();
                    if (!(walkSpeedMax14 > frontSpeed)) {
                        f32 x73 = playerConst->getDashSpeedMax();
                        accel = x73 / (f32)(u32)playerConst->getDashAccelFrame();
                    } else {
                        f32 x75 = playerConst->getWalkSpeedMax();
                        accel = x75 / (f32)(u32)playerConst->getWalkAccelFrame();
                    }
                    frontSpeed = rp::accelPlayerSpeed(frontSpeed, speedMax, accel);
                }
                if (frontSpeed < 0.0f) {
                    frontSpeed = 0.0f;
                } else if (frontSpeed > targetSpeed) {
                    PlayerInput* input5 = mInput;
                    bool v21 = input5->isHoldDash();
                    if (!v21) {
                        frontSpeed = rp::brakePlayerSpeed(playerConst->getSlowDownFrame(), frontSpeed);
                    } else {
                        frontSpeed = rp::brakePlayerSpeed(brakeFrame_, frontSpeed);
                    }
                    if (frontSpeed < targetSpeed) frontSpeed = targetSpeed;
                }
                f32 x86 = frontSpeed - playerConst->getWalkSpeedMax();
                f32 x87 = playerConst->getDashSpeedMax();
                f32 dashRate_ = x86 / (x87 - playerConst->getWalkSpeedMax());
                if (dashRate_ < 0.0f) {
                    dashRate_ = 0.0f;
                } else if (dashRate_ > 1.0f) {
                    dashRate_ = 1.0f;
                }
                f32 x89 = playerConst->getDashTurnDegree() * dashRate_;
                al::makeQuatRotationLimit((sead::Quatf*)((s32)bf0 + 0xA0), *(sead::Vector3f*)bf0, *(sead::Vector3f*)((s32)bf0 + 0x88), (x89 + playerConst->getWalkTurnDegree() * (1.0f - dashRate_)) * 0.017453292f);
                f32 x94 = field<f32>(bf0, 0xA8);
                f32 x95 = field<f32>(bf0, 0x0);
                f32 x96 = field<f32>(bf0, 0xA4);
                f32 x97 = field<f32>(bf0, 0x8);
                f32 x98 = field<f32>(bf0, 0xA0);
                f32 x99 = field<f32>(bf0, 0x4);
                f32 x100 = field<f32>(bf0, 0xAC);
                f32 x101 = x94 * x95 - x98 * x97 + x100 * x99;
                f32 x102 = x96 * x97 - x94 * x99 + x100 * x95;
                f32 x103 = -(x98 * x95) - x96 * x99 - x94 * x97;
                f32 x104 = x98 * x99 - x96 * x95 + x100 * x97;
                field<f32>(bf0, 0x0) = x102 * x100 - x101 * x94 + x104 * x96 - x103 * x98;
                field<f32>(bf0, 0x4) = x101 * x100 + x102 * x94 - x104 * x98 - x103 * x96;
                field<f32>(bf0, 0x8) = x101 * x98 - x102 * x96 + x104 * x100 - x103 * x94;
                al::normalize((sead::Vector3f*)bf0);
                copy<3>(&mProperty->mFrontVec, bf0);
            } else {
                frontSpeed = rp::cutPlayerSpeed(rp::brakePlayerSpeed(brakeFrame_, frontSpeed), 0.1f);
                isBrake = 1;
            }
        }
    } else {
        frontSpeed = rp::brakePlayerSpeed(brakeFrame_, frontSpeed);
        isBrake = 1;
    }
    f32 newUpSpeed = upSpeed - playerConst->getGravityAccel() * 1.0f;
    f32 fallSpeedMax_ = playerConst->getFallSpeedMax();
    if (-fallSpeedMax_ > newUpSpeed) newUpSpeed = -playerConst->getFallSpeedMax();
    PlayerProperty* property3 = mProperty;
    ((sead::Vector3f*)((s32)bf0 + 0x3C))->setMul(*(sead::Vector3f*)bf0, frontSpeed);
    copy<3>((void*)((s32)bf0 + 0x58), (void*)((s32)bf0 + 0x3C));
    ((sead::Vector3f*)((s32)bf0 + 0x34))->setMul(*(sead::Vector3f*)((s32)bf0 + 0x18), newUpSpeed);
    copy<3>((void*)((s32)bf0 + 0x64), (void*)((s32)bf0 + 0x34));
    ((sead::Vector3f*)((s32)bf0 + 0x34))->setAdd(*(sead::Vector3f*)((s32)bf0 + 0x58), *(sead::Vector3f*)((s32)bf0 + 0x64));
    copy<3>((void*)((s32)bf0 + 0x70), (void*)((s32)bf0 + 0x34));
    ((sead::Vector3f*)((s32)bf0 + 0x34))->setMul(*(sead::Vector3f*)((s32)bf0 + 0x28), newSideSpeed);
    copy<3>((void*)((s32)bf0 + 0x7C), (void*)((s32)bf0 + 0x34));
    ((sead::Vector3f*)((s32)bf0 + 0x34))->setAdd(*(sead::Vector3f*)((s32)bf0 + 0x70), *(sead::Vector3f*)((s32)bf0 + 0x7C));
    copy<3>(&property3->mVelocity, (void*)((s32)bf0 + 0x34));
    PlayerProperty* property4 = mProperty;
    s32 x133 = bits(property4->mVelocity.x);
    s32 y4 = bits(property4->mVelocity.y);
    field<s32>(bf0, 0x9C) = bits(property4->mVelocity.z);
    field<s32>(bf0, 0x94) = x133;
    field<s32>(bf0, 0x98) = y4;
    al::verticalizeVec((sead::Vector3f*)((s32)bf0 + 0x94), *(sead::Vector3f*)((s32)bf0 + 0x18), *(sead::Vector3f*)((s32)bf0 + 0x94));
    f32 x138 = field<f32>(bf0, 0x94);
    f32 x139 = field<f32>(bf0, 0x98);
    f32 x140 = field<f32>(bf0, 0x9C);
    PlayerAttack* attack = mAttack;
    f32 speedH = __builtin_sqrtf(x138 * x138 + x139 * x139 + x140 * x140);
    if (attack) attack->setCancelThrowEarly(speedH == 0.0f ? 0 : 1);
    updateAnimBlend(isBrake, speedH);
    updateAnimRate(isBrake, speedH);
    mFrame++;
}

void PlayerActionMove::end()
{
    PlayerAttack* attack = mAttack;
    if (!attack) return;
    attack->invalidate();
    PlayerAttack* attack2 = mAttack;
    attack2->setCancelThrowEarly(false);
}

PlayerActionMove::PlayerActionMove(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerInput* input, PlayerCollision* collision, PlayerSound* sound, PlayerAttack* attack, PlayerSuperStarDashCounter* superStarDashCounter, PlayerFigureStatus* figureStatus)
{
    mProperty = property;
    mInput = input;
    mAnimator = animator;
    mCollision = collision;
    mSound = sound;
    mAttack = attack;
    void* p = operator new(0xC);
    if (p) func_001B99F0((S_001B99F0*)p, animator);
    unk24 = (S_001B99F0*)p;
    mAnimLevel = 0.0f;
    mDashStartRate = 0.0f;
    mDashStartFrame = 0;
    mSuperStarDashCounter = superStarDashCounter;
    mFullSpeedFrame = 0;
    mFigureStatus = figureStatus;
}

void func_001B99F0(S_001B99F0* a0, IUsePlayerAnimator* a1)
{
    a0->unk0 = a1;
    a0->unk4 = 0;
    a0->unk8 = 0;
}

// Brings the speed closer to 0, by as much as stops a walking player within the frames.
f32 rp::brakePlayerSpeed(u32 brakeFrame, f32 speed)
{
    f32 newSpeed;
    if (speed == 0.0f) {
        newSpeed = speed;
    } else {
        PlayerConst* playerConst = rp::getPlayerConst();
        if (!(0.0f > speed)) {
            f32 slowedSpeed = speed - playerConst->getWalkSpeedMax() / (f32)(u32)brakeFrame;
            if (!(0.0f > slowedSpeed)) return slowedSpeed;
        } else {
            newSpeed = playerConst->getWalkSpeedMax() / (f32)(u32)brakeFrame + speed;
            if (!(newSpeed > 0.0f)) return newSpeed;
        }
        newSpeed = 0.0f;
    }
    return newSpeed;
}
