#include "Enemy/HitSensor.hpp"
#include "Library/HitSensor/HitSensorDirector.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 al::HitSensor::validate()
{
    if (!mIsValid) {
        u16 maxSensorNum = mMaxSensorNum;
        mIsValid = true;
        if (maxSensorNum != 0 && mIsValidBySystem) mHitGroup->add(this);
    }
    mSensorNum = 0;
    return 0;
}

al::HitSensor::HitSensor(al::LiveActor* actor, const char* name, HitSensorType type, f32 radius, u16 maxSensorNum, sead::Vector3f* followPos, sead::Matrix34f* followMtx, const sead::Vector3f& offset)
{
    mName = name;
    mType = type;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mRadius = radius;
    mMaxSensorNum = maxSensorNum;
    mSensorNum = 0;
    mSensors = NULL;
    mHitGroup = NULL;
    mIsValidBySystem = false;
    mIsValid = true;
    mParentActor = actor;
    mFollowPos = followPos;
    mFollowMtx = followMtx;
    mFollowPosOffset = offset;
    if (maxSensorNum != 0) {
        void* buffer = operator new[](maxSensorNum << 2);
        mSensors = (al::HitSensor**)buffer;
        u16 maxSensorNum2 = mMaxSensorNum;
        if (maxSensorNum2 != 0) {
            s32 clearedNum = maxSensorNum2 & 1;
            s32 oddNum = clearedNum;
            if (oddNum == 1) field<s32>(buffer, 0x0) = 0;
            u16 maxSensorNum3 = mMaxSensorNum;
            s32 index = oddNum == 1 ? 1 : 0;
            if (maxSensorNum3 > clearedNum) {
                do {
                    clearedNum += 2;
                    mSensors[index] = NULL;
                    mSensors[index + 1] = NULL;
                    index += 2;
                } while (mMaxSensorNum > clearedNum);
            }
        }
    }
}

void al::HitSensor::setFollowMtxPtr(sead::Matrix34f* mtx)
{
    mFollowPos = NULL;
    mFollowMtx = mtx;
}
