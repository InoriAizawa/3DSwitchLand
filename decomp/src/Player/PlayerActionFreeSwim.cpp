#include "Player/PlayerActionFreeSwim.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionFreeSwim::turnVelocityToUp()
{
    sead::Vector3f upVelocity;
    PlayerProperty* property = mParts->mProperty;
    f32 x = property->mVelocity.x;
    f32 y = property->mVelocity.y;
    f32 z = property->mVelocity.z;
    if (property->mUpVec.x * x + property->mUpVec.y * y + property->mUpVec.z * z != 0.0f) {
        upVelocity.setMul(property->mUpVec, __builtin_sqrtf(x * x + y * y + z * z));
        property->mVelocity = upVelocity;
    }
}

void PlayerActionFreeSwim::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveInAir();
}

void PlayerActionFreeSwim::setup()
{
    sead::Matrix34f offsetMtx;
    makeIdentity(&offsetMtx);
    offsetMtx.m[0][3] = 0.0f;
    offsetMtx.m[1][3] = -75.0f;
    offsetMtx.m[2][3] = 0.0f;
    copyMatrix(&mParts->mProperty->mModelLocalMtx, &offsetMtx);
}

void PlayerActionFreeSwim::move()
{
    s32 b74[17];
    f32 y;
    f32 z;
    s32 isEndPaddle;
    PlayerProperty* property9;
    f32 speed;
    f32 speedMax;
    f32 x121;
    f32 y5;
    f32 z5;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerInput* input = mParts->mInput;
    f32 stickXAbs = input->getStickX();
    if (!(stickXAbs > 0.0f)) stickXAbs = -stickXAbs;
    if (stickXAbs > 0.1f) {
        PlayerInput* input2 = mParts->mInput;
        f32 stickX_ = input2->getStickX();
        sead::Vector3f* yawAxis = &mParts->mProperty->mOppositeGravity;
        makeQuat((sead::Quatf*)((s32)b74 + 0x14), yawAxis, -(playerConst->getFreeSwimYawDegree() * ((stickX_ >= 0.0f ? stickX_ - 0.1f : stickX_ + 0.1f) * 1.1111112f) * 0.017453292f));
        rp::rotateVec(&mParts->mProperty->mFrontVec, *(sead::Quatf*)((s32)b74 + 0x14));
        al::normalize(&mParts->mProperty->mFrontVec);
        rp::rotateVec(&mParts->mProperty->mUpVec, *(sead::Quatf*)((s32)b74 + 0x14));
        al::normalize(&mParts->mProperty->mUpVec);
    }
    PlayerInput* input3 = mParts->mInput;
    f32 stickYAbs = input3->getStickY();
    if (!(stickYAbs > 0.0f)) stickYAbs = -stickYAbs;
    if (stickYAbs > 0.1f) {
        PlayerInput* input4 = mParts->mInput;
        f32 stickY_ = input4->getStickY();
        PlayerProperty* property = mParts->mProperty;
        crossProduct((sead::Vector3f*)((s32)b74 + 0x2C), &property->mUpVec, &property->mFrontVec);
        al::normalize((sead::Vector3f*)((s32)b74 + 0x2C));
        makeQuat((sead::Quatf*)((s32)b74 + 0x14), (sead::Vector3f*)((s32)b74 + 0x2C), playerConst->getFreeSwimPitchDegree() * ((stickY_ >= 0.0f ? stickY_ - 0.1f : stickY_ + 0.1f) * 1.1111112f) * 0.017453292f);
        rp::rotateVec(&mParts->mProperty->mFrontVec, *(sead::Quatf*)((s32)b74 + 0x14));
        al::normalize(&mParts->mProperty->mFrontVec);
        rp::rotateVec(&mParts->mProperty->mUpVec, *(sead::Quatf*)((s32)b74 + 0x14));
        al::normalize(&mParts->mProperty->mUpVec);
        PlayerProperty* property2 = mParts->mProperty;
        if (property2->mFrontVec.y >= 0.0f) {
            property2->mFrontVec.y = 0.0f;
            al::normalize(&mParts->mProperty->mFrontVec);
            PlayerProperty* property3 = mParts->mProperty;
            f32 upSign = property3->mUpVec.x * property3->mOppositeGravity.x + property3->mUpVec.y * property3->mOppositeGravity.y + property3->mUpVec.z * property3->mOppositeGravity.z >= 0.0f ? 1.0f : -1.0f;
            property3->mUpVec.x = 0.0f;
            property3->mUpVec.y = upSign;
            property3->mUpVec.z = 0.0f;
        }
    }
    PlayerInput* input5 = mParts->mInput;
    bool isPaddle = input5->isTriggerPaddle();
    if (isPaddle) {
        mPaddleFrame = playerConst->getFreeSwimPaddleFrame();
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new ((void*)((s32)b74 + 0x2C)) sead::SafeString("SwimPaddle");
        animator->isSubAnim(*(sead::SafeString*)((s32)b74 + 0x2C));
        PlayerProperty* property4 = mParts->mProperty;
        ((sead::Vector3f*)((s32)b74 + 0x34))->setMul(property4->mUpVec, playerConst->getFreeSwimPaddleSpeed());
        copy<3>((void*)((s32)b74 + 16), (void*)((s32)b74 + 0x34));
        property4->mVelocity.setAdd(property4->mVelocity, *(sead::Vector3f*)((s32)b74 + 16));
        PlayerProperty* property5 = mParts->mProperty;
        f32 x69 = property5->mVelocity.x;
        y = property5->mVelocity.y;
        z = property5->mVelocity.z;
        f32 paddleSpeedMax = playerConst->getFreeSwimPaddleSpeedMax();
        if (__builtin_sqrtf(x69 * x69 + y * y + z * z) > paddleSpeedMax) {
            PlayerProperty* property6 = mParts->mProperty;
            f32 freeSwimPaddleSpeedMax9 = playerConst->getFreeSwimPaddleSpeedMax();
            f32 x70 = property6->mVelocity.x;
            f32 y2 = property6->mVelocity.y;
            f32 z2 = property6->mVelocity.z;
            f32 paddleSpeed = __builtin_sqrtf(x70 * x70 + y2 * y2 + z2 * z2);
            if (paddleSpeed > 0.0f) {
                f32 paddleLimitRate = freeSwimPaddleSpeedMax9 / paddleSpeed;
                property6->mVelocity.x = x70 * paddleLimitRate;
                property6->mVelocity.y = y2 * paddleLimitRate;
                property6->mVelocity.z = z2 * paddleLimitRate;
            }
        }
    }
    IUsePlayerAnimator* animator2 = mParts->mAnimator;
    new ((void*)((s32)b74 + 0x24)) sead::SafeString("SwimPaddle");
    bool isPaddleAnim = animator2->isSubAnim(*(sead::SafeString*)((s32)b74 + 0x24));
    if (isPaddleAnim) {
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        bool isPaddleAnimEnd = animator3->isSubAnimEnd();
        if (isPaddleAnimEnd) {
            isEndPaddle = 1;
            goto L108;
        }
    }
    isEndPaddle = 0;
L108:;
    if (isEndPaddle != 0) {
        IUsePlayerAnimator* animator4 = mParts->mAnimator;
        animator4->endSubAnim();
    }
    s32 paddleFrame = mPaddleFrame;
    if (paddleFrame == 0) {
        PlayerInput* input6 = mParts->mInput;
        bool isSwimUp = input6->isHoldPaddle();
        PlayerActionParts* parts = mParts;
        if (!isSwimUp) {
            sead::Vector3f* vector3f2 = &parts->mProperty->mVelocity;
            vector3f2->setMul(*vector3f2, playerConst->getFreeSwimBrakeRate());
            IUsePlayerAnimator* animator5 = mParts->mAnimator;
            new ((void*)((s32)b74 + 0x14)) sead::SafeString("SwimWait");
            bool v18 = animator5->isAnim(*(sead::SafeString*)((s32)b74 + 0x14));
            s32 isStartWait = v18 ? 0 : 1;
            if (isStartWait != 0) {
                IUsePlayerAnimator* animator6 = mParts->mAnimator;
                new ((void*)((s32)b74 + 0x2C)) sead::SafeString("SwimWait");
                animator6->startAnim(*(sead::SafeString*)((s32)b74 + 0x2C));
            }
        } else {
            IUsePlayerAnimator* animator7 = parts->mAnimator;
            new ((void*)((s32)b74 + 0x2C)) sead::SafeString("Swim");
            bool v23 = animator7->isAnim(*(sead::SafeString*)((s32)b74 + 0x2C));
            s32 isStartSwim = !v23 ? 1 : 0;
            if (isStartSwim != 0) {
                IUsePlayerAnimator* animator8 = mParts->mAnimator;
                new ((void*)((s32)b74 + 0x14)) sead::SafeString("Swim");
                animator8->startAnim(*(sead::SafeString*)((s32)b74 + 0x14));
            }
            turnVelocityToUp();
            PlayerProperty* property7 = mParts->mProperty;
            f32 x112 = property7->mVelocity.x;
            f32 y3 = property7->mVelocity.y;
            f32 z3 = property7->mVelocity.z;
            f32 freeSwimSpeedMax3 = playerConst->getFreeSwimSpeedMax();
            PlayerProperty* property8 = mParts->mProperty;
            if (!(__builtin_sqrtf(x112 * x112 + y3 * y3 + z3 * z3) > freeSwimSpeedMax3)) {
                ((sead::Vector3f*)((s32)b74 + 0x34))->setMul(property8->mUpVec, playerConst->getFreeSwimAccel());
                copy<3>((void*)((s32)b74 + 0xC), (void*)((s32)b74 + 0x34));
                property8->mVelocity.setAdd(property8->mVelocity, *(sead::Vector3f*)((s32)b74 + 0xC));
                sead::Vector3f* vector3f3 = &mParts->mProperty->mVelocity;
                f32 x120 = vector3f3->x;
                f32 y4 = vector3f3->y;
                f32 z4 = vector3f3->z;
                f32 freeSwimSpeedMax9 = playerConst->getFreeSwimSpeedMax();
                if (!(freeSwimSpeedMax9 < __builtin_sqrtf(x120 * x120 + y4 * y4 + z4 * z4))) goto L1CA;
                property9 = mParts->mProperty;
                speedMax = playerConst->getFreeSwimSpeedMax();
                x121 = property9->mVelocity.x;
                y5 = property9->mVelocity.y;
                z5 = property9->mVelocity.z;
                speed = __builtin_sqrtf(x121 * x121 + y5 * y5 + z5 * z5);
                if (!(speed > 0.0f)) goto L1CA;
            } else {
                property8->mVelocity.setMul(property8->mVelocity, playerConst->getFreeSwimSlowDownRate());
                PlayerProperty* property10 = mParts->mProperty;
                f32 z6 = property10->mVelocity.z;
                f32 x126 = property10->mVelocity.x;
                f32 y6 = property10->mVelocity.y;
                f32 freeSwimSpeedMax21 = playerConst->getFreeSwimSpeedMax();
                if (!(__builtin_sqrtf(x126 * x126 + y6 * y6 + z6 * z6) < freeSwimSpeedMax21)) goto L1CA;
                property9 = mParts->mProperty;
                speedMax = playerConst->getFreeSwimSpeedMax();
                x121 = property9->mVelocity.x;
                y5 = property9->mVelocity.y;
                z5 = property9->mVelocity.z;
                speed = __builtin_sqrtf(x121 * x121 + y5 * y5 + z5 * z5);
                if (!(speed > 0.0f)) goto L1CA;
            }
            f32 limitRate = speedMax / speed;
            property9->mVelocity.x = x121 * limitRate;
            property9->mVelocity.y = y5 * limitRate;
            property9->mVelocity.z = z5 * limitRate;
        }
    } else {
        mPaddleFrame = paddleFrame - 1;
        turnVelocityToUp();
    }
L1CA:;
    PlayerProperty* property11 = mParts->mProperty;
    f32 upSpeed = property11->mUpVec.x * property11->mVelocity.x + property11->mUpVec.y * property11->mVelocity.y + property11->mUpVec.z * property11->mVelocity.z;
    ((sead::Vector3f*)((s32)b74 + 0x14))->setMul(property11->mUpVec, upSpeed);
    copy<3>(b74, (void*)((s32)b74 + 0x14));
    property11->mVelocity.setSub(property11->mVelocity, *(sead::Vector3f*)b74);
    sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
    velocity->setMul(*velocity, playerConst->getFreeSwimSideBrakeRate());
    PlayerProperty* property12 = mParts->mProperty;
    ((sead::Vector3f*)((s32)b74 + 0xC))->setMul(property12->mUpVec, upSpeed);
    copy<3>(b74, (void*)((s32)b74 + 0xC));
    property12->mVelocity.setAdd(property12->mVelocity, *(sead::Vector3f*)b74);
}

void PlayerActionFreeSwim::end()
{
    copyMatrix(&mParts->mProperty->mModelLocalMtx, &sIdentityMatrix34);
}

PlayerActionFreeSwim::PlayerActionFreeSwim(PlayerActionParts* parts)
{
    mParts = parts;
    mPaddleFrame = 0;
}

void rp::rotateVec(sead::Vector3f* vec, const sead::Quatf& quat)
{
    f32 quatY = quat.y;
    f32 vecZ = vec->z;
    f32 quatZ = quat.z;
    f32 vecY = vec->y;
    f32 vecX = vec->x;
    f32 quatX = quat.x;
    f32 quatW = quat.w;
    f32 rotX = quatY * vecZ - quatZ * vecY + quatW * vecX;
    f32 rotY = quatZ * vecX - quatX * vecZ + quatW * vecY;
    f32 rotZ = quatX * vecY - quatY * vecX + quatW * vecZ;
    f32 x6 = -(quatX * vecX) - quatY * vecY - quatZ * vecZ;
    vec->x = rotX * quatW - rotY * quatZ + rotZ * quatY - x6 * quatX;
    vec->y = rotY * quat.w + rotX * quat.z - rotZ * quat.x - x6 * quat.y;
    vec->z = rotY * quat.x - rotX * quat.y + rotZ * quat.w - x6 * quat.z;
}
