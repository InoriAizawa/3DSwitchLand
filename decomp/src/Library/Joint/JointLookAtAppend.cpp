#include "Library/Joint/JointLookAtAppend.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::JointLookAtController::appendJoint(s32 jointIndex, sead::Vector2f* rangeYaw, sead::Vector2f* rangePitch, f32 rate, sead::Vector3f* jointFront, sead::Vector3f* jointUp)
{
    sead::Vector3f baseFront;
    sead::Vector3f baseUp;
    baseUp.x = 0.0f;
    baseUp.y = 1.0f;
    baseUp.z = 0.0f;
    baseFront.x = 0.0f;
    baseFront.y = 0.0f;
    baseFront.z = 1.0f;
    appendJoint(jointIndex, rangeYaw, rangePitch, rate, jointFront, jointUp, NULL, &baseFront, &baseUp);
}

al::JointLookAtInfo::JointLookAtInfo()
{
    mJointIndex = -1;
    mYawMin = 0.0f;
    mYawMax = 0.0f;
    mPitchMin = 0.0f;
    mPitchMax = 0.0f;
    mJointUp.x = 0.0f;
    mJointUp.y = 1.0f;
    mJointUp.z = 0.0f;
    mJointSide.x = 1.0f;
    mJointSide.y = 0.0f;
    mJointSide.z = 0.0f;
    mJointFront.x = 0.0f;
    mJointFront.y = 0.0f;
    mJointFront.z = 1.0f;
    mQuat.w = 0.0f;
    mQuat.x = 0.0f;
    mQuat.y = 0.0f;
    mQuat.z = 1.0f;
    mIsLooking = false;
    mInterpoleRate = 0.15f;
    mBaseJointMtx = NULL;
    mBaseFront.x = 0.0f;
    mBaseFront.y = 0.0f;
    mBaseFront.z = 1.0f;
    mBaseUp.x = 0.0f;
    mBaseUp.y = 1.0f;
    mBaseUp.z = 0.0f;
    mBaseSide.x = 1.0f;
    mBaseSide.y = 0.0f;
    mBaseSide.z = 0.0f;
}

void al::JointLookAtController::appendJoint(s32 jointIndex, sead::Vector2f* rangeYaw, sead::Vector2f* rangePitch, f32 rate, sead::Vector3f* jointFront, sead::Vector3f* jointUp, sead::Matrix34f* baseJointMtx, sead::Vector3f* baseFront, sead::Vector3f* baseUp)
{
    al::JointLookAtInfo newInfo;
    newInfo.mJointIndex = jointIndex;
    newInfo.mInterpoleRate = rate;
    f32 x4 = rangeYaw->y * 0.017453292f;
    newInfo.mYawMin = rangeYaw->x * 0.017453292f;
    newInfo.mYawMax = x4;
    f32 x5 = rangePitch->y * 0.017453292f;
    newInfo.mPitchMin = rangePitch->x * 0.017453292f;
    newInfo.mPitchMax = x5;
    newInfo.mJointFront = *jointFront;
    newInfo.mJointUp = *jointUp;
    crossProduct(&newInfo.mJointSide, jointUp, jointFront);
    al::normalizeOrZero(&newInfo.mJointSide);
    newInfo.mQuat = *&sead::Quatf::unit;
    newInfo.mBaseJointMtx = baseJointMtx;
    newInfo.mBaseFront = *baseFront;
    newInfo.mBaseUp = *baseUp;
    crossProduct(&newInfo.mBaseSide, baseUp, baseFront);
    al::normalizeOrZero(&newInfo.mBaseSide);
    s32 infoNum = mInfoNum;
    s32 maxInfoNum = mMaxInfoNum;
    if (infoNum < maxInfoNum) {
        mInfoNum = infoNum + 1;
        s32 infoIndex = infoNum + mFirstIndex;
        if (infoIndex >= maxInfoNum) infoIndex -= maxInfoNum;
        al::JointLookAtInfo* info = &mInfos[infoIndex];
        info->mJointIndex = newInfo.mJointIndex;
        info->mYawMin = newInfo.mYawMin;
        info->mYawMax = newInfo.mYawMax;
        info->mPitchMin = newInfo.mPitchMin;
        info->mPitchMax = newInfo.mPitchMax;
        info->mJointUp = newInfo.mJointUp;
        info->mJointSide = newInfo.mJointSide;
        info->mJointFront = newInfo.mJointFront;
        info->mQuat = newInfo.mQuat;
        info->mQuat.w = newInfo.mQuat.w;
        info->mTargetQuat = newInfo.mTargetQuat;
        info->mTargetQuat.w = newInfo.mTargetQuat.w;
        info->mIsLooking = newInfo.mIsLooking;
        info->mInterpoleRate = newInfo.mInterpoleRate;
        info->mBaseJointMtx = newInfo.mBaseJointMtx;
        info->mBaseFront = newInfo.mBaseFront;
        info->mBaseUp = newInfo.mBaseUp;
        info->mBaseSide = newInfo.mBaseSide;
    }
}
