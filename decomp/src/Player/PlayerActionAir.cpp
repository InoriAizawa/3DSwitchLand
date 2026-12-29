#include "Player/PlayerActionAir.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Collision/TriangleCode.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/IUsePlayerInputFrame.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerEffect.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Turns toward the pad's direction; if that is behind the player, all at once with "TurnAir".
void PlayerActionAir::updateFront()
{
    s32 b80[26];
    if (!mIsInvalidTurn) {
        PlayerConst* playerConst = rp::getPlayerConst();
        PlayerActionParts* parts = mParts;
        PlayerInput* input = parts->mInput;
        sead::Vector3f* vector3f = &parts->mProperty->mOppositeGravity;
        sead::Vector3f* inputVec = &input->getMoveInput();
        s32 x = bits(inputVec->x);
        s32 y = bits(inputVec->y);
        field<s32>(b80, 0x24) = bits(inputVec->z);
        field<s32>(b80, 0x1C) = x;
        field<s32>(b80, 0x20) = y;
        al::normalize((sead::Vector3f*)((s32)b80 + 0x1C));
        PlayerProperty* property = mParts->mProperty;
        s32 x6 = bits(property->mFrontVec.x);
        s32 y2 = bits(property->mFrontVec.y);
        field<s32>(b80, 0x18) = bits(property->mFrontVec.z);
        field<s32>(b80, 0x10) = x6;
        field<s32>(b80, 0x14) = y2;
        al::verticalizeDir((sead::Vector3f*)((s32)b80 + 16), *vector3f, *(sead::Vector3f*)((s32)b80 + 0x1C));
        PlayerProperty* property2 = mParts->mProperty;
        property2->mFrontVec.x = field<f32>(b80, 0x1C);
        property2->mFrontVec.y = field<f32>(b80, 0x20);
        property2->mFrontVec.z = field<f32>(b80, 0x24);
        if (!mIsTurned) {
            PlayerAttack* attack = mParts->mAttack;
            if (!attack || !attack->isAttacking()) {
                PlayerActionParts* parts2 = mParts;
                sead::Vector3f* vector3f2 = &parts2->mProperty->mFrontVec;
                if (field<f32>(b80, 0x10) * vector3f2->x + field<f32>(b80, 0x14) * vector3f2->y + field<f32>(b80, 0x18) * vector3f2->z < -0.70710677f) {
                    mIsTurned = true;
                    crossProduct((sead::Vector3f*)((s32)b80 + 4), (sead::Vector3f*)((s32)b80 + 16), &parts2->mProperty->mFrontVec);
                    makeIdentity((sead::Matrix34f*)((s32)b80 + 0x28));
                    if (!al::normalizeOrZero((sead::Vector3f*)((s32)b80 + 4)) && !(vector3f->x * field<f32>(b80, 0x4) + vector3f->y * field<f32>(b80, 0x8) + vector3f->z * field<f32>(b80, 0xC) > 0.0f)) {
                        makeQuat((sead::Quatf*)((s32)b80 + 0x58), vector3f, -1.5707964f);
                        makeRotation((sead::Matrix34f*)((s32)b80 + 0x28), (sead::Quatf*)((s32)b80 + 0x58));
                    } else {
                        makeQuat((sead::Quatf*)((s32)b80 + 0x58), vector3f, 1.5707964f);
                        makeRotation((sead::Matrix34f*)((s32)b80 + 0x28), (sead::Quatf*)((s32)b80 + 0x58));
                    }
                    copyMatrix(&mParts->mProperty->mModelLocalMtx, (sead::Matrix34f*)((s32)b80 + 0x28));
                    PlayerEffect* effect = mParts->mEffect;
                    effect->emit("TurnAir");
                    return;
                }
            }
        }
        f32 turnRate = playerConst->getAirFrontLerpRate();
        sead::Vector3f* vector3f3 = &mParts->mProperty->mFrontVec;
        ((sead::Vector3f*)((s32)b80 + 0x3C))->setMul(*vector3f3, turnRate);
        copy<3>(b80, (void*)((s32)b80 + 0x3C));
        ((sead::Vector3f*)((s32)b80 + 0x38))->setMul(*(sead::Vector3f*)((s32)b80 + 16), 1.0f - turnRate);
        copy<3>((void*)((s32)b80 + 0x28), (void*)((s32)b80 + 0x38));
        ((sead::Vector3f*)((s32)b80 + 0x38))->setAdd(*(sead::Vector3f*)b80, *(sead::Vector3f*)((s32)b80 + 0x28));
        copy<3>(vector3f3, (void*)((s32)b80 + 0x38));
        al::normalize(&mParts->mProperty->mFrontVec);
    }
}

void PlayerActionAir::createJumpHoldTimer(s32 maxFrame)
{
    mJumpHoldTimer = new PlayerJumpHoldTimer(maxFrame);
}

void PlayerActionAir::applyGravity(f32* verticalSpeed, const sead::Vector3f& upDir)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 isHold;
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 x = 1.0f;
    if (mJumpHoldTimer) {
        PlayerInput* input = mParts->mInput;
        if (input->isHoldJump()) {
            PlayerCollision* collision = mParts->mCollision;
            if (!collision->isTouchCeiling()) {
                isHold = 1;
                goto L1C;
            }
        }
        isHold = 0;
    L1C:;
        mJumpHoldTimer->update(isHold);
        if (mJumpHoldTimer->isExtending()) x = playerConst->getJumpExtendGravityRate();
        if (mJumpHoldTimer->mIsReleased && *verticalSpeed > 20.0f) {
            f32 releaseRate = playerConst->getJumpReleaseSpeedRate();
            *verticalSpeed = releaseRate * *verticalSpeed;
        }
    }
    f32 gravityAccel3 = getGravityAccel();
    *verticalSpeed = *verticalSpeed - gravityAccel3 * x;
    f32 maxFallSpeed3 = getMaxFallSpeed();
    if (-maxFallSpeed3 > *verticalSpeed) {
        *verticalSpeed = -getMaxFallSpeed();
        if (mIsBrakeAtMaxFallSpeed) {
            sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
            vector3f->setMul(*vector3f, 0.99f);
        }
    }
    sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
    vector.setMul(upDir, *verticalSpeed);
    vector2 = vector;
    vector3f2->setAdd(*vector3f2, vector2);
}

void PlayerActionAir::accelerate(const sead::Vector3f& inputDir, const sead::Vector3f& horizontalVelocity, f32 inputRate)
{
    s32 bbc[31];
    f32 y;
    f32 z;
    f32 x3;
    f32 frontRate;
    PlayerConst* playerConst = rp::getPlayerConst();
    u32 accelFrameMax = playerConst->getAirAccelFrame();
    f32 accelRate = mAccelRate;
    f32 x = (1.0f - accelRate) * (f32)(u32)mAccelFrame / (f32)(u32)accelFrameMax + accelRate;
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > 1.0f) {
        x = 1.0f;
    }
    mAccelRate = x;
    f32 frontInput = mStartFront.x * inputDir.x + mStartFront.y * inputDir.y + mStartFront.z * inputDir.z;
    if (!(frontInput > 0.0f)) {
        if (frontInput >= -0.087155744f) goto L3C;
        x3 = frontInput + -0.087155744f;
    } else {
        if (frontInput <= 0.087155744f) goto L3C;
        x3 = frontInput - 0.087155744f;
    }
    frontRate = x3 * 1.0954771f;
    goto L3D;
L3C:;
    frontRate = 0.0f;
L3D:;
    f32 maxSpeed = playerConst->getWalkSpeedMax();
    f32 frontSpeed = maxSpeed * mAccelRate * (frontRate * inputRate);
    f32 frontAccel = frontSpeed / (f32)(u32)playerConst->getAirFullSpeedFrame();
    f32 maxSpeed2 = playerConst->getWalkSpeedMax();
    f32 sideRate = playerConst->getAirSideSpeedRate();
    f32 sideSpeed = maxSpeed2 * sideRate * (mStartSide.x * inputDir.x + mStartSide.y * inputDir.y + mStartSide.z * inputDir.z) * inputRate;
    u32 airFullSpeedFrame6 = playerConst->getAirFullSpeedFrame();
    sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
    f32 sideAccel = mIsInvalidSideMove ? 0.0f : sideSpeed / (f32)(u32)airFullSpeedFrame6;
    ((sead::Vector3f*)((s32)bbc + 0xC))->setMul(mStartFront, frontAccel);
    copy<3>((void*)((s32)bbc + 0x44), (void*)((s32)bbc + 0xC));
    ((sead::Vector3f*)((s32)bbc + 0xC))->setAdd(*vector3f, *(sead::Vector3f*)((s32)bbc + 0x44));
    copy<3>(bbc, (void*)((s32)bbc + 0xC));
    ((sead::Vector3f*)((s32)bbc + 0x70))->setMul(mStartSide, sideAccel);
    copy<3>((void*)((s32)bbc + 0x24), (void*)((s32)bbc + 0x70));
    ((sead::Vector3f*)((s32)bbc + 0x70))->setAdd(*(sead::Vector3f*)bbc, *(sead::Vector3f*)((s32)bbc + 0x24));
    copy<3>((void*)((s32)bbc + 0x58), (void*)((s32)bbc + 0x70));
    al::parallelizeVec((sead::Vector3f*)((s32)bbc + 0x18), mStartFront, *(sead::Vector3f*)((s32)bbc + 0x58));
    al::parallelizeVec((sead::Vector3f*)((s32)bbc + 0x30), mStartSide, *(sead::Vector3f*)((s32)bbc + 0x58));
    ((sead::Vector3f*)((s32)bbc + 0x70))->setSub(*(sead::Vector3f*)((s32)bbc + 0x58), *(sead::Vector3f*)((s32)bbc + 0x18));
    copy<3>((void*)((s32)bbc + 0xC), (void*)((s32)bbc + 0x70));
    ((sead::Vector3f*)((s32)bbc + 0x70))->setSub(*(sead::Vector3f*)((s32)bbc + 0xC), *(sead::Vector3f*)((s32)bbc + 0x30));
    copy<3>((void*)((s32)bbc + 0x64), (void*)((s32)bbc + 0x70));
    PlayerInput* input = mParts->mInput;
    f32 speedLimit = mStartFront.x * horizontalVelocity.x + mStartFront.y * horizontalVelocity.y + mStartFront.z * horizontalVelocity.z;
    if (!(speedLimit > 0.0f)) speedLimit = -speedLimit;
    sead::Vector3f* inputVec = &input->getMoveInput();
    f32 x41 = inputVec->x;
    y = inputVec->y;
    z = inputVec->z;
    PlayerConst* playerConst2 = rp::getPlayerConst();
    f32 inputSpeed = playerConst2->getWalkSpeedMax() * ((__builtin_sqrtf(x41 * x41 + y * y + z * z) - 0.1f) * 1.1111112f);
    f32 x43 = field<f32>(bbc, 0x18);
    f32 x44 = field<f32>(bbc, 0x1C);
    f32 x45 = field<f32>(bbc, 0x20);
    if (!(speedLimit > inputSpeed)) speedLimit = inputSpeed;
    f32 frontLength = __builtin_sqrtf(x43 * x43 + x44 * x44 + x45 * x45);
    if (frontLength > speedLimit && frontLength > 0.0f) {
        f32 x47 = speedLimit / frontLength;
        field<f32>(bbc, 0x18) = x43 * x47;
        field<f32>(bbc, 0x1C) = x44 * x47;
        field<f32>(bbc, 0x20) = x45 * x47;
    }
    if (frontRate == 0.0f) ((sead::Vector3f*)((s32)bbc + 0x18))->setMul(*(sead::Vector3f*)((s32)bbc + 0x18), 1.0f - playerConst->getAirSideInputBrakeRate() * inputRate);
    if (mIsInvalidBackMove && 0.0f > field<f32>(bbc, 0x18) * mStartFront.x + field<f32>(bbc, 0x1C) * mStartFront.y + field<f32>(bbc, 0x20) * mStartFront.z) {
        field<f32>(bbc, 0x18) = 0.0f;
        field<f32>(bbc, 0x1C) = 0.0f;
        field<f32>(bbc, 0x20) = 0.0f;
    }
    ((sead::Vector3f*)((s32)bbc + 0x30))->setMul(*(sead::Vector3f*)((s32)bbc + 0x30), mSideSpeedRate);
    f32 x54 = field<f32>(bbc, 0x30);
    f32 x55 = field<f32>(bbc, 0x34);
    f32 x56 = field<f32>(bbc, 0x38);
    f32 walkSpeedMax19 = playerConst->getWalkSpeedMax();
    if (__builtin_sqrtf(x54 * x54 + x55 * x55 + x56 * x56) > walkSpeedMax19) {
        f32 walkSpeedMax25 = playerConst->getWalkSpeedMax();
        f32 x57 = field<f32>(bbc, 0x30);
        f32 x58 = field<f32>(bbc, 0x34);
        f32 x59 = field<f32>(bbc, 0x38);
        f32 sideLength = __builtin_sqrtf(x57 * x57 + x58 * x58 + x59 * x59);
        if (sideLength > 0.0f) {
            f32 x61 = walkSpeedMax25 / sideLength;
            field<f32>(bbc, 0x30) = x57 * x61;
            field<f32>(bbc, 0x34) = x58 * x61;
            field<f32>(bbc, 0x38) = x59 * x61;
        }
    }
    sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
    ((sead::Vector3f*)((s32)bbc + 0xC))->setAdd(*(sead::Vector3f*)((s32)bbc + 0x18), *(sead::Vector3f*)((s32)bbc + 0x30));
    copy<3>(bbc, (void*)((s32)bbc + 0xC));
    ((sead::Vector3f*)((s32)bbc + 0xC))->setAdd(*(sead::Vector3f*)bbc, *(sead::Vector3f*)((s32)bbc + 0x64));
    s32 v = field<s32>(bbc, 0xC);
    s32 v2 = field<s32>(bbc, 0x10);
    s32 v3 = field<s32>(bbc, 0x14);
    field<s32>(bbc, 0x24) = v;
    field<s32>(bbc, 0x28) = v2;
    field<s32>(bbc, 0x2C) = v3;
    vector3f2->x = flt(v);
    vector3f2->y = flt(v2);
    vector3f2->z = flt(v3);
}

void PlayerJumpHoldTimer::update(bool isHold)
{
    s32 frame = mFrame;
    s32 endFrame = mMaxFrame + 1;
    if (!isHold) {
        if ((u32)frame < (u32)endFrame) {
            mFrame = endFrame;
            mIsReleased = true;
        }
    } else if ((u32)frame < (u32)endFrame) {
        mFrame = frame + 1;
    }
}

void PlayerActionAir::resetJumpHoldTimer()
{
    PlayerJumpHoldTimer* jumpHoldTimer = mJumpHoldTimer;
    jumpHoldTimer->mFrame = 0;
    jumpHoldTimer->mIsReleased = false;
}

PlayerJumpHoldTimer::PlayerJumpHoldTimer(s32 maxFrame)
{
    mMaxFrame = maxFrame;
    mFrame = 0;
    mIsReleased = false;
}

void PlayerActionAir::end()
{
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    bool isTurning;
    PlayerActionFlag_4* flag = mFlag;
    flag->off();
    copyMatrix(&mParts->mProperty->mModelLocalMtx, &sIdentityMatrix34);
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string3)) sead::SafeString("TurnAirL");
    if (!animator->isAnim((*(sead::SafeString*)string3))) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString("TurnAirR");
        isTurning = animator2->isAnim((*(sead::SafeString*)string2));
        if (!isTurning) goto L24;
    }
    isTurning = true;
L24:;
    if (isTurning) {
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("TurnAirEnd");
        animator3->startAnim((*(sead::SafeString*)string));
    }
    PlayerAttack* attack = mParts->mAttack;
    if (attack) {
        attack->invalidate();
        PlayerAttack* attack2 = mParts->mAttack;
        attack2->setThrowNextAnim(NULL);
        PlayerAttack* attack3 = mParts->mAttack;
        attack3->setTailAttackNextAnim(NULL);
    }
}

PlayerActionAir::PlayerActionAir(PlayerActionParts* parts, PlayerActionFlag_4* a2)
{
    mParts = parts;
    mJumpHoldTimer = NULL;
    mIsIgnoreInput = false;
    mAccelFrame = 0;
    mIsTurned = false;
    mIgnoreInputFrame = 0;
    mStartFront.x = 0.0f;
    mStartFront.y = 0.0f;
    mStartFront.z = 0.0f;
    mStartSide.x = 0.0f;
    mStartSide.y = 0.0f;
    mStartSide.z = 0.0f;
    mIsInvalidTurn = false;
    mIsBrakeAtMaxFallSpeed = true;
    mFlag = a2;
    mAccelRate = 0.0f;
    mIsInvalidSideMove = false;
    mSideSpeedRate = 1.0f;
    mWallTouchNum = 0;
    mIsTouchWall = false;
    mIsBrakeWithoutInput = false;
    mIsInvalidBackMove = false;
}

void PlayerActionAir::move()
{
    s32 b90[27];
    s32 nextAccelFrame;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerCollision* collision = mParts->mCollision;
    if (collision->isTouchFrontWall() && !mIsTouchWall) mWallTouchNum++;
    PlayerCollision* collision2 = mParts->mCollision;
    mIsTouchWall = collision2->isTouchFrontWall();
    PlayerCollision* collision3 = mParts->mCollision;
    if (!collision3->isTouchCeiling()) {
        if (mWallTouchNum == 1) {
            PlayerCollision* collision4 = mParts->mCollision;
            if (collision4->isTouchFrontWall()) {
                PlayerProperty* property = mParts->mProperty;
                if (property->mVelocity.x * property->mGravity.x + property->mVelocity.y * property->mGravity.y + property->mVelocity.z * property->mGravity.z > 0.0f) {
                    mAccelFrame = 0;
                    mAccelRate = 0.0f;
                    goto L55;
                }
            }
        }
        PlayerInput* input = mParts->mInput;
        if (!input->isMove()) {
            nextAccelFrame = (u32)mAccelFrame >> 1;
        } else {
            u32 accelFrameMax = playerConst->getAirAccelFrame();
            s32 accelFrame = mAccelFrame;
            if (accelFrameMax <= (u32)accelFrame) goto L55;
            nextAccelFrame = accelFrame + 1;
        }
        mAccelFrame = nextAccelFrame;
    } else {
        mAccelFrame = playerConst->getAirAccelFrame();
    }
L55:;
    if (mIsTurned) {
        mIsTurned = false;
        copyMatrix(&mParts->mProperty->mModelLocalMtx, &sIdentityMatrix34);
    }
    PlayerProperty* property2 = mParts->mProperty;
    al::verticalizeVec((sead::Vector3f*)((s32)b90 + 16), property2->mOppositeGravity, property2->mVelocity);
    sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
    field<f32>(b90, 0x38) = property2->mOppositeGravity.x * vector3f->x + property2->mOppositeGravity.y * vector3f->y + property2->mOppositeGravity.z * vector3f->z;
    copy<3>(&mParts->mProperty->mVelocity, (void*)((s32)b90 + 16));
    PlayerInput* input2 = mParts->mInput;
    sead::Vector3f* inputVec = &input2->getMoveInput();
    f32 inputX = inputVec->x;
    f32 inputY = inputVec->y;
    f32 inputZ = inputVec->z;
    s32 ignoreInputFrame = mIgnoreInputFrame;
    f32 inputRate = (__builtin_sqrtf(inputX * inputX + inputY * inputY + inputZ * inputZ) - 0.1f) * 1.1111112f;
    if (ignoreInputFrame == 0) {
        if (mIsIgnoreInput) {
            inputRate = 0.0f;
        } else if (inputRate > 1.0f) {
            inputRate = 1.0f;
        }
    } else {
        inputRate = 0.0f;
        mIgnoreInputFrame = ignoreInputFrame - 1;
    }
    if (!(inputRate > 0.0f)) {
        if (mIsBrakeWithoutInput) {
            PlayerProperty* property3 = mParts->mProperty;
            crossProduct((sead::Vector3f*)((s32)b90 + 0x48), &property3->mUpVec, &property3->mFrontVec);
            al::normalize((sead::Vector3f*)((s32)b90 + 0x48));
            PlayerProperty* property4 = mParts->mProperty;
            al::parallelizeVec((sead::Vector3f*)((s32)b90 + 0x54), property4->mFrontVec, property4->mVelocity);
            al::parallelizeVec((sead::Vector3f*)((s32)b90 + 0x60), *(sead::Vector3f*)((s32)b90 + 0x48), property4->mVelocity);
            ((sead::Vector3f*)b90)->setSub(property4->mVelocity, *(sead::Vector3f*)((s32)b90 + 0x54));
            copy<3>((void*)((s32)b90 + 0x28), b90);
            ((sead::Vector3f*)b90)->setSub(*(sead::Vector3f*)((s32)b90 + 0x28), *(sead::Vector3f*)((s32)b90 + 0x60));
            copy<3>((void*)((s32)b90 + 0x3C), b90);
            ((sead::Vector3f*)((s32)b90 + 0x54))->setMul(*(sead::Vector3f*)((s32)b90 + 0x54), getBrakeRate());
            ((sead::Vector3f*)((s32)b90 + 0x60))->setMul(*(sead::Vector3f*)((s32)b90 + 0x60), getBrakeRate());
            sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
            ((sead::Vector3f*)((s32)b90 + 4))->setAdd(*(sead::Vector3f*)((s32)b90 + 0x54), *(sead::Vector3f*)((s32)b90 + 0x60));
            copy<3>((void*)((s32)b90 + 0x1C), (void*)((s32)b90 + 4));
            ((sead::Vector3f*)((s32)b90 + 4))->setAdd(*(sead::Vector3f*)((s32)b90 + 0x1C), *(sead::Vector3f*)((s32)b90 + 0x3C));
            copy<3>(vector3f2, (void*)((s32)b90 + 4));
        }
    } else {
        PlayerInput* input3 = mParts->mInput;
        sead::Vector3f* inputVec2 = &input3->getMoveInput();
        s32 x69 = bits(inputVec2->x);
        s32 y2 = bits(inputVec2->y);
        field<s32>(b90, 0xC) = bits(inputVec2->z);
        field<s32>(b90, 0x4) = x69;
        field<s32>(b90, 0x8) = y2;
        al::normalize((sead::Vector3f*)((s32)b90 + 4));
        updateFront();
        accelerate(*(sead::Vector3f*)((s32)b90 + 4), *(sead::Vector3f*)((s32)b90 + 16), inputRate);
    }
    applyGravity((f32*)((s32)b90 + 0x38), property2->mOppositeGravity);
    PlayerActionParts* parts = mParts;
    PlayerAttack* attack = parts->mAttack;
    if (attack) {
        PlayerProperty* property5 = parts->mProperty;
        if (!(property5->mOppositeGravity.x * property5->mVelocity.x + property5->mOppositeGravity.y * property5->mVelocity.y + property5->mOppositeGravity.z * property5->mVelocity.z >= 0.0f)) {
            const char* fallAnimName = getFallAnimName();
            attack->setTailAttackNextAnim(fallAnimName);
            return;
        }
        attack->setTailAttackNextAnim(NULL);
    }
}

void PlayerActionAir::setup()
{
    PlayerProperty* property = mParts->mProperty;
    al::verticalizeVec(&mStartFront, property->mUpVec, property->mVelocity);
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 x5 = mStartFront.x;
    f32 y = mStartFront.y;
    f32 z = mStartFront.z;
    f32 speedRate = __builtin_sqrtf(x5 * x5 + y * y + z * z) / (playerConst->getWalkSpeedMax() * 0.9f);
    if (speedRate < 0.0f) {
        speedRate = 0.0f;
    } else if (speedRate > 1.0f) {
        speedRate = 1.0f;
    }
    mAccelRate = speedRate;
    if (al::normalizeOrZero(&mStartFront)) {
        PlayerProperty* property2 = mParts->mProperty;
        mStartFront = property2->mFrontVec;
    }
    crossProduct(&mStartSide, &mParts->mProperty->mUpVec, &mStartFront);
    al::normalize(&mStartSide);
    IUsePlayerInputFrame* inputTriggerResetter = mParts->mInputTriggerResetter;
    inputTriggerResetter->resetTriggerFrames();
    mAccelFrame = 0;
    mIsTurned = false;
    PlayerActionFlag_4* flag = mFlag;
    flag->off();
    mWallTouchNum = 0;
    mIsTouchWall = false;
    PlayerAttack* attack = mParts->mAttack;
    if (!attack) return;
    attack->validate();
    PlayerAttack* attack2 = mParts->mAttack;
    attack2->setThrowNextAnim("Fall");
}

void PlayerActionAir::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveInAir();
}

f32 PlayerActionAir::getGravityAccel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getGravityAccel();
}

f32 PlayerActionAir::getMaxFallSpeed()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getFallSpeedMax();
}

f32 PlayerActionAir::getBrakeRate()
{
    return 1.0f;
}

// What an attack in the air goes over into while the player falls.
const char* PlayerActionAir::getFallAnimName()
{
    return "Fall";
}

bool PlayerJumpHoldTimer::isExtending()
{
    return (u32)mFrame < (u32)(mMaxFrame + 1) ? 1 : 0;
}
