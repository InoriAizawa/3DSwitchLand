#include "Library/HitSensor/HitSensorDirector.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Execute/ExecutorUserRegister.hpp"
#include "Library/LiveActor/HitSensorType.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::HitSensorDirector::execute()
{
    mPlayerGroup->clearHitSensors();
    mRideGroup->clearHitSensors();
    mEyeGroup->clearHitSensors();
    mSimpleGroup->clearHitSensors();
    mMapObjGroup->clearHitSensors();
    mCharacterGroup->clearHitSensors();
    checkGroupHit(mPlayerGroup, mCharacterGroup);
    checkGroupHit(mPlayerGroup, mMapObjGroup);
    checkGroupHit(mPlayerGroup, mRideGroup);
    checkGroupHit(mPlayerGroup, mSimpleGroup);
    checkGroupHit(mPlayerGroup, mEyeGroup);
    checkGroupHit(mRideGroup, mCharacterGroup);
    checkGroupHit(mRideGroup, mMapObjGroup);
    checkGroupHit(mRideGroup, mSimpleGroup);
    checkGroupHit(mRideGroup, mEyeGroup);
    checkGroupHit(mEyeGroup, mCharacterGroup);
    checkGroupHit(mEyeGroup, mMapObjGroup);
    checkGroupHit(mEyeGroup, mSimpleGroup);
    checkGroupHit(mCharacterGroup, mMapObjGroup);
    al::SensorHitGroup* characterGroup = mCharacterGroup;
    s32 sensorNum = characterGroup->mSensorNum;
    for (s32 i = 0; i < sensorNum; i++) {
        al::HitSensor* parentActor = characterGroup->getSensor(i);
        al::HitSensor* hitSensor = parentActor;
        s32 otherIndex = i;
        if (i < sensorNum) {
            do {
                al::HitSensor* sensor = characterGroup->getSensor(otherIndex);
                parentActor = (al::HitSensor*)sensor->mParentActor;
                if ((s32)hitSensor->mParentActor != (s32)parentActor) {
                    f32 diffX = hitSensor->mPosition.x - sensor->mPosition.x;
                    f32 diffY = hitSensor->mPosition.y - sensor->mPosition.y;
                    f32 hitRadius = hitSensor->mRadius + sensor->mRadius;
                    f32 diffZ = hitSensor->mPosition.z - sensor->mPosition.z;
                    if (!(hitRadius * hitRadius <= diffX * diffX + diffY * diffY + diffZ * diffZ)) {
                        if (sensor->mType != cHitSensorType_Eye) hitSensor->addHitSensor(sensor);
                        parentActor = (al::HitSensor*)hitSensor->mType;
                        if (parentActor) {
                            parentActor = sensor;
                            parentActor->addHitSensor(hitSensor);
                        }
                    }
                }
                otherIndex++;
            } while (otherIndex < sensorNum);
        }
    }
}

al::HitSensorDirector::HitSensorDirector()
{
    mPlayerGroup = NULL;
    mRideGroup = NULL;
    mEyeGroup = NULL;
    mSimpleGroup = NULL;
    mMapObjGroup = NULL;
    mCharacterGroup = NULL;
    mPlayerGroup = new al::SensorHitGroup(16);
    mRideGroup = new al::SensorHitGroup(128);
    mEyeGroup = new al::SensorHitGroup(0x200);
    mSimpleGroup = new al::SensorHitGroup(0x800);
    mMapObjGroup = new al::SensorHitGroup(0x400);
    mCharacterGroup = new al::SensorHitGroup(0x400);
    al::registerExecutorUser(this, "\203\132\203\223\203\124\201\133" /* センサー */);
}

al::SensorHitGroup::SensorHitGroup(s32 maxNum)
{
    mMaxSensorNum = maxNum;
    mSensorNum = 0;
    mSensors = NULL;
    void* p = operator new[](maxNum << 2);
    mSensors = (al::HitSensor**)p;
    s32 maxSensorNum = mMaxSensorNum;
    if (maxSensorNum > 0) {
        s32 v2 = maxSensorNum & 1;
        s32 v3 = v2;
        if (v3 == 1) field<s32>(p, 0x0) = 0;
        s32 maxSensorNum2 = mMaxSensorNum;
        s32 v4 = v3 == 1 ? 1 : 0;
        if (maxSensorNum2 > v2) {
            do {
                v2 += 2;
                mSensors[v4] = NULL;
                mSensors[v4 + 1] = NULL;
                v4 += 2;
            } while (mMaxSensorNum > v2);
        }
    }
}

void al::HitSensor::addHitSensor(al::HitSensor* sensor)
{
    u16 sensorNum = mSensorNum;
    if (sensorNum < mMaxSensorNum) {
        mSensors[sensorNum] = sensor;
        mSensorNum++;
    }
}

al::HitSensor* al::SensorHitGroup::getSensor(s32 index)
{
    return mSensors[index];
}

void al::HitSensorDirector::checkGroupHit(al::SensorHitGroup* groupA, al::SensorHitGroup* groupB)
{
    al::HitSensorDirector* self = this;
    s32 sensorNum = groupA->mSensorNum;
    for (s32 i = 0; i < sensorNum; i++) {
        self = (al::HitSensorDirector*)groupA->getSensor(i);
        s32 sensorNum2 = groupB->mSensorNum;
        al::HitSensorDirector* hitSensorDirector = self;
        for (s32 j = 0; j < sensorNum2; j++) {
            al::HitSensor* sensor = groupB->getSensor(j);
            self = (al::HitSensorDirector*)sensor->mParentActor;
            if ((u32)field<s32>(hitSensorDirector, 0x28) != (u32)(s32)self) {
                f32 diffX = flt((s32)hitSensorDirector->mRideGroup) - sensor->mPosition.x;
                f32 diffY = flt((s32)hitSensorDirector->mEyeGroup) - sensor->mPosition.y;
                f32 hitRadius = flt((s32)hitSensorDirector->mMapObjGroup) + sensor->mRadius;
                f32 x4 = flt((s32)hitSensorDirector->mSimpleGroup) - sensor->mPosition.z;
                if (!(hitRadius * hitRadius <= diffX * diffX + diffY * diffY + x4 * x4)) {
                    if (sensor->mType != cHitSensorType_Eye) ((al::HitSensor*)hitSensorDirector)->addHitSensor(sensor);
                    self = (al::HitSensorDirector*)hitSensorDirector->mPlayerGroup;
                    if (self) {
                        self = (al::HitSensorDirector*)sensor;
                        ((al::HitSensor*)self)->addHitSensor((al::HitSensor*)hitSensorDirector);
                    }
                }
            }
        }
    }
}

// Forgets what the sensors of the group hit in the frame before.
void al::SensorHitGroup::clearHitSensors()
{
    s32 v;
    s32 sensorNum = mSensorNum;
    if (sensorNum <= 0) {
        v = 0;
    } else {
        v = sensorNum & 1;
        if (v == 1) (*mSensors)->mSensorNum = 0;
    }
    if (mSensorNum <= v) return;
    do {
        s32 v2 = (v << 2) + 4;
        al::HitSensor* sensors = mSensors[v];
        v += 2;
        sensors->mSensorNum = 0;
        field<u16>(field<s32>(mSensors, v2), 0x1A) = 0;
    } while (mSensorNum > v);
}
