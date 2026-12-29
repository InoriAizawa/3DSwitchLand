#include "MapObj/BlockRailStraight.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Resource/ObjectDataByml.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BlockRail.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void BlockRailStraight::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f slopePart2;
    sead::Vector3f upPart;
    sead::Vector3f vector6;
    sead::Vector3f slopePart;
    sead::Vector3f frontPart;
    sead::Vector3f vector5;
    sead::Vector3f halfSlopeOffset;
    sead::Vector3f slopeOffset;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    f32 slope;
    const char* objectName;
    sead::Vector3f newFront;
    sead::Vector3f newUp;
    sead::Vector3f vector;
    slope = 0.0f;
    objectName = NULL;
    if (al::tryGetObjectName(&objectName, info)) {
        al::ByamlIter byamlIter(al::getObjectDataByml(objectName, "BlockRailParam"));
        byamlIter.tryGetFloatByKey(&mLength, "TotalLength");
        byamlIter.tryGetFloatByKey(&slope, "Slope");
    }
    al::initActor(this, info);
    al::calcFrontDirByQuat(&mFrontDir, this);
    al::calcUpDirByQuat(&mUpDir, this);
    f32 slope2 = slope;
    if (!(slope2 > 0.0f)) slope2 = -slope2;
    f32 startOffset = mLength * -0.5f;
    if (!(slope2 > 0.0f)) {
        mStartPos.setMulAdd(startOffset, mFrontDir, al::getTrans(this));
    } else {
        mStartPos.setMulAdd(startOffset, mFrontDir, al::getTrans(this));
        vector.setMul(mUpDir, -slope);
        f32 y = vector.y;
        f32 z = vector.z;
        slopeOffset.x = vector.x;
        slopeOffset.y = y;
        slopeOffset.z = z;
        vector3.setMul(slopeOffset, 0.5f);
        f32 y2 = vector3.y;
        f32 z2 = vector3.z;
        halfSlopeOffset.x = vector3.x;
        halfSlopeOffset.y = y2;
        halfSlopeOffset.z = z2;
        mStartPos.setAdd(mStartPos, halfSlopeOffset);
        vector2.setMul(mFrontDir, mLength);
        f32 y3 = vector2.y;
        f32 z3 = vector2.z;
        frontPart.x = vector2.x;
        frontPart.y = y3;
        frontPart.z = z3;
        vector5.setMul(mUpDir, slope);
        f32 y4 = vector5.y;
        f32 z4 = vector5.z;
        slopePart.x = vector5.x;
        slopePart.y = y4;
        slopePart.z = z4;
        vector6.setAdd(frontPart, slopePart);
        newFront = vector6;
        vector4.setMul(mUpDir, mLength);
        f32 y5 = vector4.y;
        f32 z5 = vector4.z;
        upPart.x = vector4.x;
        upPart.y = y5;
        upPart.z = z5;
        vector7.setMul(mFrontDir, slope);
        f32 y6 = vector7.y;
        f32 z6 = vector7.z;
        slopePart2.x = vector7.x;
        slopePart2.y = y6;
        slopePart2.z = z6;
        vector8.setSub(upPart, slopePart2);
        newUp = vector8;
        al::normalize(&mFrontDir, newFront);
        al::normalize(&mUpDir, newUp);
        f32 length = mLength;
        f32 slope3 = slope;
        mLength = __builtin_sqrtf(length * length + slope3 * slope3);
    }
    registerToHolder();
    BlockRail::init(info);
    makeActorAppeared();
}

BlockRailStraight::BlockRailStraight(const char* name)
    : BlockRail(name)
{
    mFrontDir = *&sead::Vector3f::ez;
    mUpDir = *&sead::Vector3f::ey;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mStartPos.x = sead::Vector3f::zero.x;
    mStartPos.y = y;
    mStartPos.z = z;
    mLength = 800.0f;
    rp::createBlockRailHolder();
}

f32 BlockRailStraight::getLength()
{
    return mLength;
}

bool BlockRailStraight::calcCrossRate(f32* outRate, const sead::Vector3f& start, const sead::Vector3f& end)
{
    sead::Vector3f toCross;
    sead::Vector3f toStart2;
    sead::Vector3f toEnd;
    sead::Vector3f railPos;
    sead::Vector3f toStart;
    sead::Vector3f startToEnd;
    sead::Vector3f crossPos;
    f32 crossRate;
    toStart.setSub(start, mStartPos);
    f32 startHeight = mUpDir.x * toStart.x + mUpDir.y * toStart.y + mUpDir.z * toStart.z;
    toEnd.setSub(end, mStartPos);
    f32 endHeight = mUpDir.x * toEnd.x + mUpDir.y * toEnd.y + mUpDir.z * toEnd.z;
    if (!(startHeight < 0.0f) && !(endHeight > 0.0f)) {
        if (al::isNearZero(startHeight - endHeight, 0.001f)) {
            crossRate = 0.0f;
        } else {
            crossRate = startHeight / (startHeight - endHeight);
        }
        toStart2.setSub(end, start);
        startToEnd = toStart2;
        crossPos.setMulAdd(crossRate, startToEnd, start);
        toCross.setSub(crossPos, mStartPos);
        f32 frontDistance = mFrontDir.x * toCross.x + mFrontDir.y * toCross.y + mFrontDir.z * toCross.z;
        if (!(frontDistance < 0.0f) && !(mLength < frontDistance)) {
            railPos.setMulAdd(frontDistance, mFrontDir, mStartPos);
            f32 x29 = railPos.x - crossPos.x;
            f32 x30 = railPos.y - crossPos.y;
            f32 x31 = railPos.z - crossPos.z;
            if (__builtin_sqrtf(x29 * x29 + x30 * x30 + x31 * x31) <= 10.0f) {
                *outRate = frontDistance / mLength;
                return true;
            }
        }
    }
    return false;
}

void BlockRailStraight::calcDir(sead::Vector3f* outDir, f32 rate)
{
    f32 x = mFrontDir.x;
    f32 y = mFrontDir.y;
    outDir->z = mFrontDir.z;
    outDir->x = x;
    outDir->y = y;
}

void BlockRailStraight::calcPos(sead::Vector3f* outPos, f32 rate)
{
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    outPos->setMulAdd(rate * mLength, mFrontDir, mStartPos);
}
