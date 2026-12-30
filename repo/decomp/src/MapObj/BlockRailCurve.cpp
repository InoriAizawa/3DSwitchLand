#include "MapObj/BlockRailCurve.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/ObjectDataByml.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BlockRail.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void BlockRailCurve::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector2;
    sead::Vector3f frontOffset;
    sead::Vector3f vector;
    sead::Vector3f sideOffset;
    sead::Vector2f centerOffset;
    const char* objectName;
    f32 y;
    f32 z;
    objectName = NULL;
    centerOffset = *&sead::Vector2f::zero;
    if (al::tryGetObjectName(&objectName, info)) {
        al::ByamlIter byamlIter(al::getObjectDataByml(objectName, "BlockRailParam"));
        byamlIter.tryGetFloatByKey(&mRadius, "Radius");
        al::tryGetByamlV2f(&centerOffset, byamlIter, "CenterOffset");
    }
    al::initActor(this, info);
    al::calcQuatAxes(al::getQuat(this), &mSideDir, &mUpDir, &mFrontDir);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mCenter.x = vector3f->x;
    mCenter.y = vector3f->y;
    mCenter.z = vector3f->z;
    vector.setMul(mSideDir, centerOffset.x);
    y = vector.y;
    z = vector.z;
    sideOffset.x = vector.x;
    sideOffset.y = y;
    sideOffset.z = z;
    mCenter.setAdd(mCenter, sideOffset);
    vector2.setMul(mFrontDir, centerOffset.y);
    f32 y2 = vector2.y;
    f32 z2 = vector2.z;
    frontOffset.x = vector2.x;
    frontOffset.y = y2;
    frontOffset.z = z2;
    mCenter.setAdd(mCenter, frontOffset);
    mLength = mRadius * 1.5707964f;
    registerToHolder();
    BlockRail::init(info);
    makeActorAppeared();
}

BlockRailCurve::BlockRailCurve(const char* name)
    : BlockRail(name)
{
    mCenter = *&sead::Vector3f::zero;
    mSideDir = *&sead::Vector3f::ex;
    mUpDir = *&sead::Vector3f::ey;
    f32 y = sead::Vector3f::ez.y;
    f32 z = sead::Vector3f::ez.z;
    mFrontDir.x = sead::Vector3f::ez.x;
    mFrontDir.y = y;
    mFrontDir.z = z;
    mRadius = 600.0f;
    mLength = 942.47784f;
    rp::createBlockRailHolder();
}

f32 BlockRailCurve::getLength()
{
    return mLength;
}

bool BlockRailCurve::calcCrossRate(f32* outRate, const sead::Vector3f& start, const sead::Vector3f& end)
{
    s32 b58[12];
    f32 crossRate;
    ((sead::Vector3f*)((s32)b58 + 0xC))->setSub(start, mCenter);
    f32 x5 = field<f32>(b58, 0xC);
    f32 x6 = field<f32>(b58, 0x10);
    f32 x7 = field<f32>(b58, 0x14);
    field<f32>(b58, 0x0) = x5;
    field<f32>(b58, 0x4) = x6;
    field<f32>(b58, 0x8) = x7;
    f32 startHeight = mUpDir.x * x5 + mUpDir.y * x6 + mUpDir.z * x7;
    ((sead::Vector3f*)((s32)b58 + 16))->setSub(end, mCenter);
    f32 x13 = field<f32>(b58, 0x10);
    f32 x14 = field<f32>(b58, 0x14);
    f32 x15 = field<f32>(b58, 0x18);
    field<f32>(b58, 0x0) = x13;
    field<f32>(b58, 0x4) = x14;
    field<f32>(b58, 0x8) = x15;
    f32 endHeight = mUpDir.x * x13 + mUpDir.y * x14 + mUpDir.z * x15;
    if (!(startHeight <= 0.0f) && !(endHeight >= 0.0f)) {
        if (al::isNearZero(startHeight - endHeight, 0.001f)) {
            crossRate = 0.0f;
        } else {
            crossRate = startHeight / (startHeight - endHeight);
        }
        ((sead::Vector3f*)((s32)b58 + 0x14))->setSub(end, start);
        copy<3>(b58, (void*)((s32)b58 + 0x14));
        ((sead::Vector3f*)((s32)b58 + 32))->setMulAdd(crossRate, *(sead::Vector3f*)b58, start);
        ((sead::Vector3f*)((s32)b58 + 0xC))->setSub(*(sead::Vector3f*)((s32)b58 + 32), mCenter);
        f32 x31 = field<f32>(b58, 0xC);
        f32 x32 = field<f32>(b58, 0x10);
        f32 x33 = field<f32>(b58, 0x14);
        f32 side = mSideDir.x * x31 + mSideDir.y * x32 + mSideDir.z * x33;
        if (!(side < 0.0f)) {
            f32 front = mFrontDir.x * x31 + mFrontDir.y * x32 + mFrontDir.z * x33;
            if (!(front < 0.0f)) {
                f32 radiusDiff = __builtin_sqrtf(x31 * x31 + x32 * x32 + x33 * x33) - mRadius;
                if (!(radiusDiff > 0.0f)) radiusDiff = -radiusDiff;
                if (radiusDiff <= 10.0f) {
                    *outRate = atan2F(front, side) * 0.63661975f;
                    return true;
                }
            }
        }
    }
    return false;
}

void BlockRailCurve::calcDir(sead::Vector3f* outDir, f32 rate)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    if (rate <= 0.0f) {
        f32 y2 = mFrontDir.y;
        f32 z2 = mFrontDir.z;
        outDir->x = mFrontDir.x;
        outDir->y = y2;
        outDir->z = z2;
        return;
    }
    if (rate >= 1.0f) {
        outDir->x = -mSideDir.x;
        outDir->y = -mSideDir.y;
        outDir->z = -mSideDir.z;
        return;
    }
    f32 angle = rate * 1.5707964f;
    vector.setMul(mFrontDir, cosF(angle));
    f32 x8 = vector.x;
    y = vector.y;
    z = vector.z;
    vector2.x = x8;
    vector2.y = y;
    vector2.z = z;
    outDir->x = x8;
    outDir->y = y;
    outDir->z = z;
    vector3.setMul(mSideDir, -sinF(angle));
    vector2 = vector3;
    outDir->setAdd(*outDir, vector2);
}

void BlockRailCurve::calcPos(sead::Vector3f* outPos, f32 rate)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    *outPos = mCenter;
    if (rate <= 0.0f) {
        vector4.setMul(mSideDir, mRadius);
        vector8 = vector4;
        outPos->setAdd(*outPos, vector8);
        return;
    }
    if (rate >= 1.0f) {
        vector.setMul(mFrontDir, mRadius);
        vector7 = vector;
        outPos->setAdd(*outPos, vector7);
        return;
    }
    f32 angle = rate * 1.5707964f;
    f32 cosine = cosF(angle);
    vector2.setMul(mSideDir, cosine * mRadius);
    vector3 = vector2;
    outPos->setAdd(*outPos, vector3);
    f32 sine = sinF(angle);
    vector5.setMul(mFrontDir, sine * mRadius);
    vector6 = vector5;
    outPos->setAdd(*outPos, vector6);
}
