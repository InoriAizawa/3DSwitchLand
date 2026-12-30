#include "Player/PlayerActionSwimStand.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSquat.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerBodyTilt.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSensorTrigger.hpp"
#include "Player/PlayerSwimVelocity.hpp"
#include "Player/PlayerVerticalLimitSkipFlag.hpp"
#include "Player/PlayerWaterFlow.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionSwimStand::updateAnim()
{
    s32 string10[2];
    s32 string9[2];
    s32 string2[2];
    s32 string8[2];
    s32 string7[2];
    s32 string[2];
    s32 string6[2];
    s32 string5[2];
    sead::Vector3f relativeVelocity;
    s32 string4[2];
    s32 string3[2];
    s32 relativeVelocity2[2];
    s32 isStartAnimPlaying;
    s32 isLandAnimPlaying;
    s32 isStartWalk;
    s32 isStartMove;
    s32 isStartWait;
    s32 isStrokeAnim;
    s32 isStrokeAnimPlaying;
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 moveAnimFrame = mMoveAnimFrame;
    if (moveAnimFrame != 0) mMoveAnimFrame = moveAnimFrame - 1;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string3)) sead::SafeString("SwimStand");
    if (animator->isAnim((*(sead::SafeString*)string3))) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        f32 animFrame_ = animator2->getAnimFrame();
        if ((f32)(u32)playerConst->getSwimStandAnimFrame() > animFrame_) {
            isStrokeAnim = 1;
            goto L27;
        }
    }
    isStrokeAnim = 0;
L27:;
    if (isStrokeAnim == 0) {
        PlayerInput* input = mParts->mInput;
        bool isStroke = input->isJumpTriggeredRecently();
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        if (!isStroke) {
            new (((sead::SafeString*)relativeVelocity2)) sead::SafeString("SwimStand");
            if (animator3->isAnim((*(sead::SafeString*)relativeVelocity2))) {
                IUsePlayerAnimator* animator4 = mParts->mAnimator;
                if (!animator4->isAnimEnd()) {
                    isStrokeAnimPlaying = 1;
                    goto L4E;
                }
            }
            isStrokeAnimPlaying = 0;
        L4E:;
            if (isStrokeAnimPlaying == 0) {
                const char* startAnimName = mStartAnimName;
                if (startAnimName) {
                    IUsePlayerAnimator* animator5 = mParts->mAnimator;
                    new (((sead::SafeString*)string5)) sead::SafeString(startAnimName);
                    if (animator5->isAnim((*(sead::SafeString*)string5))) {
                        IUsePlayerAnimator* animator6 = mParts->mAnimator;
                        if (!animator6->isAnimEnd()) {
                            isStartAnimPlaying = 1;
                            goto L67;
                        }
                    }
                }
                isStartAnimPlaying = 0;
            L67:;
                if (isStartAnimPlaying == 0) {
                    PlayerCollision* collision = mParts->mCollision;
                    if (collision->isOnGround()) {
                        IUsePlayerAnimator* animator7 = mParts->mAnimator;
                        new (((sead::SafeString*)string7)) sead::SafeString("SwimLand");
                        if (animator7->isAnim((*(sead::SafeString*)string7))) {
                            IUsePlayerAnimator* animator8 = mParts->mAnimator;
                            if (!animator8->isAnimEnd()) {
                                PlayerInput* input2 = mParts->mInput;
                                if (!input2->isMove()) {
                                    isLandAnimPlaying = 1;
                                    goto L8B;
                                }
                            }
                        }
                    }
                    isLandAnimPlaying = 0;
                L8B:;
                    if (isLandAnimPlaying == 0) {
                        sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
                        PlayerWaterFlow* waterFlow = mWaterFlow;
                        relativeVelocity.setSub(*velocity, waterFlow->getWaterFlow());
                        PlayerActionParts* parts = mParts;
                        sead::Vector3f* frontVec = &parts->mProperty->mFrontVec;
                        PlayerCollision* collision2 = parts->mCollision;
                        f32 frontSpeed = frontVec->x * relativeVelocity.x + frontVec->y * relativeVelocity.y + frontVec->z * relativeVelocity.z;
                        if (collision2->isOnGround() && frontSpeed > 4.0f) {
                            IUsePlayerAnimator* animator14 = mParts->mAnimator;
                            new (((sead::SafeString*)string2)) sead::SafeString("SwimWalk");
                            if (!animator14->isAnim((*(sead::SafeString*)string2))) {
                                isStartWalk = 1;
                            } else {
                                isStartWalk = 0;
                            }
                            if (isStartWalk != 0) {
                                IUsePlayerAnimator* animator15 = mParts->mAnimator;
                                animator15->startAnim("SwimWalk");
                            }
                            f32 walkRate = (frontSpeed - 4.0f) / (playerConst->getSwimWalkAnimSpeedMax() - 4.0f);
                            if (walkRate < 0.0f) {
                                walkRate = 0.0f;
                            } else if (walkRate > 1.0f) {
                                walkRate = 1.0f;
                            }
                            f32 fastPart = playerConst->getSwimWalkAnimRateMax() * walkRate;
                            f32 slowRate = playerConst->getSwimWalkAnimRateMin();
                            IUsePlayerAnimator* animator16 = mParts->mAnimator;
                            animator16->setAnimRate(fastPart + slowRate * (1.0f - walkRate));
                            return;
                        }
                        PlayerCollision* collision3 = mParts->mCollision;
                        if (collision3->isOnGround() && !mIsOnGround) {
                            PlayerInput* input3 = mParts->mInput;
                            if (!input3->isMove()) {
                                IUsePlayerAnimator* animator9 = mParts->mAnimator;
                                new (((sead::SafeString*)string4)) sead::SafeString("SwimLand");
                                animator9->startAnim((*(sead::SafeString*)string4));
                                return;
                            }
                        }
                        PlayerInput* input4 = mParts->mInput;
                        if (!input4->isMove()) {
                            if (mMoveAnimFrame == 0) {
                                IUsePlayerAnimator* animator10 = mParts->mAnimator;
                                new (((sead::SafeString*)string9)) sead::SafeString("SwimStandWait");
                                if (animator10->isAnim((*(sead::SafeString*)string9))) {
                                    isStartWait = 0;
                                } else {
                                    isStartWait = 1;
                                }
                                if (isStartWait != 0) {
                                    IUsePlayerAnimator* animator11 = mParts->mAnimator;
                                    new (((sead::SafeString*)string6)) sead::SafeString("SwimStandWait");
                                    animator11->startAnim((*(sead::SafeString*)string6));
                                }
                            }
                        } else {
                            mMoveAnimFrame = 0xF;
                            IUsePlayerAnimator* animator12 = mParts->mAnimator;
                            new (((sead::SafeString*)string8)) sead::SafeString("SwimStandMove");
                            if (!animator12->isAnim((*(sead::SafeString*)string8))) {
                                isStartMove = 1;
                            } else {
                                isStartMove = 0;
                            }
                            if (isStartMove != 0) {
                                IUsePlayerAnimator* animator13 = mParts->mAnimator;
                                new (((sead::SafeString*)string)) sead::SafeString("SwimStandMove");
                                animator13->startAnim((*(sead::SafeString*)string));
                            }
                        }
                    }
                }
            }
        } else {
            new (((sead::SafeString*)string10)) sead::SafeString("SwimStand");
            animator3->startAnim((*(sead::SafeString*)string10));
        }
    }
}

void PlayerActionSwimStand::updateVelocity()
{
    s32 b54[15];
    f32 newSpeedV;
    PlayerConst* playerConst = rp::getPlayerConst();
    sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
    PlayerWaterFlow* waterFlow = mWaterFlow;
    ((sead::Vector3f*)((s32)b54 + 0x28))->setSub(*velocity, waterFlow->getWaterFlow());
    copy<3>((void*)((s32)b54 + 0x18), (void*)((s32)b54 + 0x28));
    f32 speedV = rp::removeVelocityDir((sead::Vector3f*)((s32)b54 + 0x18), mParts->mProperty->mOppositeGravity);
    if (!mTrigger->isOn(cPlayerSensorTrigger_Trample)) {
        newSpeedV = rp::calcPlayerSwimSpeedV(mParts->mInput, speedV, playerConst->getSwimGravityAccel());
        PlayerInput* input = mParts->mInput;
        if (input->isJumpTriggeredRecently()) mStrokeFrame = playerConst->getSwimStrokeFrame();
    } else {
        newSpeedV = playerConst->getSwimStandTrampleSpeed();
    }
    if (!mTrigger->isOn(cPlayerSensorTrigger_UpperPunch) && !mTrigger->isOn(cPlayerCollisionTrigger_UpperPunch)) {
        s32 upperPunchFrame = mUpperPunchFrame;
        if (upperPunchFrame != 0) {
            mUpperPunchFrame = upperPunchFrame - 1;
            if (upperPunchFrame == 1) {
                PlayerVerticalLimitSkipFlag* upperPunchFlag = mUpperPunchFlag;
                upperPunchFlag->off();
            }
        }
    } else {
        PlayerVerticalLimitSkipFlag* upperPunchFlag2 = mUpperPunchFlag;
        upperPunchFlag2->on();
        mUpperPunchFrame = 5;
    }
    s32 strokeFrame = mStrokeFrame;
    if (strokeFrame != 0) strokeFrame = 1;
    PlayerActionParts* parts = mParts;
    rp::updatePlayerSwimVelocityH((sead::Vector3f*)((s32)b54 + 0x18), parts->mInput, parts->mProperty, parts->mCollision, strokeFrame);
    PlayerProperty* property = mParts->mProperty;
    ((sead::Vector3f*)((s32)b54 + 0x2C))->setMul(property->mOppositeGravity, newSpeedV);
    copy<3>((void*)((s32)b54 + 0xC), (void*)((s32)b54 + 0x2C));
    ((sead::Vector3f*)((s32)b54 + 0x2C))->setAdd(*(sead::Vector3f*)((s32)b54 + 0x18), *(sead::Vector3f*)((s32)b54 + 0xC));
    copy<3>(b54, (void*)((s32)b54 + 0x2C));
    PlayerWaterFlow* waterFlow7 = mWaterFlow;
    ((sead::Vector3f*)((s32)b54 + 0x2C))->setAdd(*(sead::Vector3f*)b54, waterFlow7->getWaterFlow());
    copy<3>(&property->mVelocity, (void*)((s32)b54 + 0x2C));
}

void PlayerActionSwimStand::moveCollision()
{
    PlayerActionParts* parts = mParts;
    rp::movePlayerCollision(parts->mCollision, parts->mProperty);
}

void PlayerActionSwimStand::setup()
{
    s32 string2[2];
    s32 string[2];
    s32 isStartWait;
    const char* startAnimName = mStartAnimName;
    if (startAnimName) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString(startAnimName);
        if (animator->isAnim((*(sead::SafeString*)string2))) {
            isStartWait = 0;
            goto L13;
        }
    }
    isStartWait = 1;
L13:;
    if (isStartWait != 0) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("SwimStandWait");
        animator2->startAnim((*(sead::SafeString*)string));
    }
    unk1C = 0.0f;
    PlayerAttack* attack = mAttack;
    attack->validate();
    PlayerCollision* collision = mParts->mCollision;
    mIsOnGround = collision->isOnGround();
    PlayerBodyTilt* bodyTilt = mBodyTilt;
    bodyTilt->start();
    mUpperPunchFrame = 0;
}

void PlayerActionSwimStand::move()
{
    s32 string[2];
    updateVelocity();
    PlayerActionParts* parts = mParts;
    rp::turnPlayerFrontToInput(parts->mProperty, parts->mInput);
    s32 strokeFrame = mStrokeFrame;
    if (strokeFrame != 0) mStrokeFrame = strokeFrame - 1;
    updateAnim();
    PlayerCollision* collision = mParts->mCollision;
    mIsOnGround = collision->isOnGround();
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("SwimWalk");
    if (animator->isAnim((*(sead::SafeString*)string))) {
        PlayerBodyTilt* bodyTilt = mBodyTilt;
        bodyTilt->keepUpright();
    }
    PlayerAttack* attack = mAttack;
    if (attack->isAttacking()) {
        PlayerBodyTilt* bodyTilt2 = mBodyTilt;
        bodyTilt2->reset();
    }
}

void PlayerActionSwimStand::end()
{
    PlayerAttack* attack = mAttack;
    attack->invalidate();
    PlayerBodyTilt* bodyTilt = mBodyTilt;
    bodyTilt->end();
    PlayerVerticalLimitSkipFlag* upperPunchFlag = mUpperPunchFlag;
    upperPunchFlag->off();
}

PlayerActionSwimStand::PlayerActionSwimStand(PlayerActionParts* parts, PlayerAttack* attack, PlayerTrigger* trigger, PlayerWaterFlow* waterFlow, PlayerBodyTilt* bodyTilt, PlayerVerticalLimitSkipFlag* upperPunchFlag)
{
    mStrokeFrame = 0;
    unk1C = 0.0f;
    mIsOnGround = false;
    mMoveAnimFrame = 0;
    mStartAnimName = NULL;
    mParts = parts;
    mAttack = attack;
    mTrigger = trigger;
    mUpperPunchFlag = upperPunchFlag;
    mWaterFlow = waterFlow;
    mBodyTilt = bodyTilt;
}
