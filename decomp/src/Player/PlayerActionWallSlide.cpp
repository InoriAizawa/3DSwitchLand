#include "Player/PlayerActionWallSlide.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionConditionWallSlide.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerGroundFollower.hpp"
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

void PlayerProperty::setFrontAndFixUp(const sead::Vector3f& front)
{
    s32 b40[14];
    f32 z;
    s32 x = bits(front.x);
    s32 y = bits(front.y);
    field<s32>(b40, 0x28) = bits(front.z);
    field<s32>(b40, 0x20) = x;
    field<s32>(b40, 0x24) = y;
    al::normalize((sead::Vector3f*)((s32)b40 + 32));
    setFrontVec(*(sead::Vector3f*)((s32)b40 + 32));
    if (field<f32>(b40, 0x20) * mOppositeGravity.x + field<f32>(b40, 0x24) * mOppositeGravity.y + field<f32>(b40, 0x28) * mOppositeGravity.z <= 0.999f) {
        setUpVec(mOppositeGravity);
    } else {
        makeVectorRotation((sead::Quatf*)((s32)b40 + 16), &mFrontVec, (sead::Vector3f*)((s32)b40 + 32));
        f32 x10 = field<f32>(b40, 0x14);
        z = mUpVec.z;
        f32 x11 = field<f32>(b40, 0x18);
        f32 y2 = mUpVec.y;
        f32 x12 = mUpVec.x;
        f32 x13 = field<f32>(b40, 0x10);
        f32 x14 = field<f32>(b40, 0x1C);
        f32 x15 = x10 * z - x11 * y2 + x14 * x12;
        f32 x16 = x11 * x12 - x13 * z + x14 * y2;
        f32 x17 = x13 * y2 - x10 * x12 + x14 * z;
        f32 x18 = -(x13 * x12) - x10 * y2 - x11 * z;
        mUpVec.x = x15 * x14 - x16 * x11 + x17 * x10 - x18 * x13;
        mUpVec.y = x16 * field<f32>(b40, 0x1C) + x15 * field<f32>(b40, 0x18) - x17 * x13 - x18 * field<f32>(b40, 0x14);
        mUpVec.z = x16 * x13 - x15 * field<f32>(b40, 0x14) + x17 * field<f32>(b40, 0x1C) - x18 * field<f32>(b40, 0x18);
        al::normalize(&mUpVec);
    }
    crossProduct((sead::Vector3f*)b40, &mUpVec, &mFrontVec);
    f32 x27 = field<f32>(b40, 0x0);
    f32 x28 = field<f32>(b40, 0x4);
    f32 x29 = field<f32>(b40, 0x8);
    f32 sideLength = __builtin_sqrtf(x27 * x27 + x28 * x28 + x29 * x29);
    if (sideLength > 0.0f) {
        f32 sideScale = 1.0f / sideLength;
        field<f32>(b40, 0x0) = x27 * sideScale;
        field<f32>(b40, 0x4) = x28 * sideScale;
        field<f32>(b40, 0x8) = x29 * sideScale;
    }
    crossProduct((sead::Vector3f*)((s32)b40 + 0x2C), &mFrontVec, (sead::Vector3f*)b40);
    al::normalize((sead::Vector3f*)((s32)b40 + 0x2C));
    setUpVec(*(sead::Vector3f*)((s32)b40 + 0x2C));
}

void PlayerActionWallSlide::moveSide()
{
    s32 b30[7];
    al::verticalizeVec((sead::Vector3f*)b30, mWallNormal, mParts->mProperty->mVelocity);
    al::verticalizeVec((sead::Vector3f*)b30, mParts->mProperty->mUpVec, *(sead::Vector3f*)b30);
    sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
    velocity->setSub(*velocity, *(sead::Vector3f*)b30);
    PlayerInput* input = mParts->mInput;
    al::verticalizeVec((sead::Vector3f*)((s32)b30 + 0xC), mWallNormal, input->getMoveInput());
    al::verticalizeVec((sead::Vector3f*)((s32)b30 + 0xC), mParts->mProperty->mUpVec, *(sead::Vector3f*)((s32)b30 + 0xC));
    f32 x21 = field<f32>(b30, 0xC);
    f32 x22 = field<f32>(b30, 0x10);
    f32 x23 = field<f32>(b30, 0x14);
    f32 inputPower = __builtin_sqrtf(x21 * x21 + x22 * x22 + x23 * x23);
    if (inputPower <= 0.1f) {
        field<f32>(b30, 0x0) = 0.0f;
        field<f32>(b30, 0x4) = 0.0f;
        field<f32>(b30, 0x8) = 0.0f;
    } else {
        f32 inputRate = (inputPower - 0.1f) * 1.1111112f;
        if (inputRate < 0.0f) {
            inputRate = 0.0f;
        } else if (inputRate > 1.0f) {
            inputRate = 1.0f;
        }
        al::normalize((sead::Vector3f*)((s32)b30 + 0xC));
        PlayerConst* playerConst = rp::getPlayerConst();
        ((sead::Vector3f*)((s32)b30 + 0xC))->setMul(*(sead::Vector3f*)((s32)b30 + 0xC), playerConst->getWallSlideSideAccel());
        ((sead::Vector3f*)b30)->setAdd(*(sead::Vector3f*)b30, *(sead::Vector3f*)((s32)b30 + 0xC));
        PlayerConst* playerConst2 = rp::getPlayerConst();
        f32 sideSpeedMax = playerConst2->getWallSlideSideSpeedMax();
        f32 x37 = field<f32>(b30, 0x0);
        f32 speedLimit = sideSpeedMax * inputRate;
        f32 x39 = field<f32>(b30, 0x4);
        f32 x40 = field<f32>(b30, 0x8);
        f32 sideSpeed = __builtin_sqrtf(x37 * x37 + x39 * x39 + x40 * x40);
        if (sideSpeed > speedLimit && sideSpeed > 0.0f) {
            f32 limitRate = speedLimit / sideSpeed;
            field<f32>(b30, 0x0) = x37 * limitRate;
            field<f32>(b30, 0x4) = x39 * limitRate;
            field<f32>(b30, 0x8) = x40 * limitRate;
        }
    }
    sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
    vector3f2->setAdd(*vector3f2, *(sead::Vector3f*)b30);
}

void PlayerActionWallSlide::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveAlongBackWall();
}

void PlayerActionWallSlide::setup()
{
    sead::Quatf turnQuat;
    sead::Vector3f reflectedFront;
    sead::Vector3f vector2;
    sead::Vector3f turnAxis;
    s32 animName[2];
    sead::Matrix34f turnMtx;
    sead::Vector3f vector;
    f32 z;
    IUsePlayerFrontWall* frontWall = mFrontWall;
    sead::Vector3f* wallNormal = &frontWall->getFrontWallNormal();
    f32 x = wallNormal->x;
    f32 y = wallNormal->y;
    mWallNormal.z = wallNormal->z;
    mWallNormal.x = x;
    mWallNormal.y = y;
    PlayerProperty* property = mParts->mProperty;
    vector.setMul(mWallNormal, (mWallNormal.x * property->mFrontVec.x + mWallNormal.y * property->mFrontVec.y + mWallNormal.z * property->mFrontVec.z) * -2.0f);
    vector2 = vector;
    reflectedFront.setAdd(property->mFrontVec, vector2);
    mReflectedFront = reflectedFront;
    sead::Vector3f* frontVec = &mParts->mProperty->mFrontVec;
    if (mWallNormal.x * frontVec->x + mWallNormal.y * frontVec->y + mWallNormal.z * frontVec->z >= 0.0f) mReflectedFront.setMul(mReflectedFront, -1.0f);
    al::verticalizeVec(&mReflectedFront, mParts->mProperty->mOppositeGravity, mReflectedFront);
    if (al::normalizeOrZero(&mReflectedFront)) {
        f32 y2 = mWallNormal.y;
        z = mWallNormal.z;
        mReflectedFront.x = mWallNormal.x;
        mReflectedFront.y = y2;
        mReflectedFront.z = z;
    }
    mFrame = 0;
    mParts->mProperty->setFrontAndFixUp(mWallNormal);
    PlayerProperty* property2 = mParts->mProperty;
    property2->mVelocity = sead::Vector3f::zero;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)animName)) sead::SafeString("WallKeep");
    animator->startAnim((*(sead::SafeString*)animName));
    mIsWallKeep = true;
    turnAxis.x = 0.0f;
    turnAxis.y = 1.0f;
    turnAxis.z = 0.0f;
    makeQuat(&turnQuat, &turnAxis, 3.1415927f);
    makeRotation(&turnMtx, &turnQuat);
    copyMatrix(&mParts->mProperty->mModelLocalMtx, &turnMtx);
}

void PlayerActionWallSlide::move()
{
    PlayerCollisionHit wallHit;
    s32 string2[2];
    s32 string[2];
    sead::Vector3f slideAccel;
    sead::Vector3f downDir;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    if (mIsWallKeep) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        if (animator->isAnimEnd()) {
            mIsWallKeep = false;
            IUsePlayerAnimator* animator2 = mParts->mAnimator;
            new (((sead::SafeString*)string2)) sead::SafeString("WallKeepReverse");
            s32 isKeepReverse = animator2->isAnim((*(sead::SafeString*)string2));
            IUsePlayerAnimator* animator3 = mParts->mAnimator;
            field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_003D9C3C;
            if (isKeepReverse == 0) {
                ((sead::SafeString*)string)->mStringTop = "WallSlideR";
                animator3->startAnim((*(sead::SafeString*)string));
            } else {
                ((sead::SafeString*)string)->mStringTop = "WallSlideL";
                animator3->startAnim((*(sead::SafeString*)string));
            }
        }
    }
    PlayerCollision* collision = mParts->mCollision;
    if (collision->isTouchBackWall()) {
        wallHit.mNormal.x = 0.0f;
        wallHit.mNormal.y = 0.0f;
        wallHit.mNormal.z = 0.0f;
        wallHit.mFloorCode = 0;
        wallHit.mWallCode = 0;
        wallHit.mSoundCode = 0;
        wallHit.mCollisionParts = NULL;
        PlayerCollision* collision2 = mParts->mCollision;
        collision2->getBackWallHit(&wallHit);
        y = wallHit.mNormal.y;
        z = wallHit.mNormal.z;
        mWallNormal.x = wallHit.mNormal.x;
        mWallNormal.y = y;
        mWallNormal.z = z;
    }
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerProperty* property = mParts->mProperty;
    f32 x21 = -property->mUpVec.x;
    f32 x22 = -property->mUpVec.y;
    downDir.z = -property->mUpVec.z;
    downDir.x = x21;
    downDir.y = x22;
    vector.setMul(downDir, playerConst->getWallSlideAccel());
    slideAccel = vector;
    property->mVelocity.setAdd(property->mVelocity, slideAccel);
    sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
    f32 x30 = velocity->x;
    f32 y2 = velocity->y;
    f32 z2 = velocity->z;
    f32 x31 = playerConst->getWallSlideSpeedMax();
    if (x30 * x30 + y2 * y2 + z2 * z2 > x31 * playerConst->getWallSlideSpeedMax()) {
        PlayerProperty* property2 = mParts->mProperty;
        f32 speedMax = playerConst->getWallSlideSpeedMax();
        f32 x32 = property2->mVelocity.x;
        f32 y3 = property2->mVelocity.y;
        f32 z3 = property2->mVelocity.z;
        f32 speed = __builtin_sqrtf(x32 * x32 + y3 * y3 + z3 * z3);
        if (speed > 0.0f) {
            f32 limitRate = speedMax / speed;
            property2->mVelocity.x = x32 * limitRate;
            property2->mVelocity.y = y3 * limitRate;
            property2->mVelocity.z = z3 * limitRate;
        }
    }
    moveSide();
    mFrame = (s32)mFrame + 1;
}

void PlayerActionWallSlide::end()
{
    copyMatrix(&mParts->mProperty->mModelLocalMtx, &sIdentityMatrix34);
    sead::Vector3f* upVec = &mParts->mProperty->mUpVec;
    upVec->x = 0.0f;
    upVec->y = 1.0f;
    upVec->z = 0.0f;
    PlayerProperty* property = mParts->mProperty;
    al::verticalizeVec(&property->mFrontVec, property->mUpVec, property->mFrontVec);
    if (al::normalizeOrZero(&mParts->mProperty->mFrontVec)) {
        sead::Vector3f* frontVec = &mParts->mProperty->mFrontVec;
        frontVec->x = 0.0f;
        frontVec->y = 0.0f;
        frontVec->z = 1.0f;
    }
}

PlayerActionWallSlide::PlayerActionWallSlide(PlayerActionParts* parts, IUsePlayerFrontWall* frontWall)
{
    f32 y;
    f32 z;
    mParts = parts;
    mWallNormal.x = 0.0f;
    mWallNormal.y = 0.0f;
    mWallNormal.z = 0.0f;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mReflectedFront.x = sead::Vector3f::zero.x;
    mReflectedFront.y = y;
    mReflectedFront.z = z;
    mFrame = 0;
    mFrontWall = frontWall;
}

// Where a wall jump goes: at first the way the player came from, mirrored by the wall, later straight away from the wall.
void PlayerActionWallSlide::calcJumpDir(sead::Vector3f* outDir)
{
    s32 b44[11];
    PlayerConst* playerConst = rp::getPlayerConst();
    u32 frameMax = playerConst->getWallJumpReflectFrame();
    f32 rate = (f32)(u32)mFrame / (f32)(u32)frameMax;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    ((sead::Vector3f*)((s32)b44 + 32))->setMul(mWallNormal, rate);
    copy<3>((void*)((s32)b44 + 0xC), (void*)((s32)b44 + 32));
    ((sead::Vector3f*)((s32)b44 + 0x1C))->setMul(mReflectedFront, 1.0f - rate);
    copy<3>(b44, (void*)((s32)b44 + 0x1C));
    ((sead::Vector3f*)((s32)b44 + 0x1C))->setAdd(*(sead::Vector3f*)((s32)b44 + 0xC), *(sead::Vector3f*)b44);
    copy<3>(outDir, (void*)((s32)b44 + 0x1C));
    if (al::normalizeOrZero(outDir)) *outDir = mWallNormal;
}
