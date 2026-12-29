#pragma once

#include "Types.hpp"

struct S_002496F0_8;
namespace al { class HitSensor; }
namespace al { class HitSensorDirector; }
namespace al { class SensorHitGroup; }

// 0x8 bytes, as far as is known
struct S_002496F0_8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The hit sensors of one kind of object.
// 0xc bytes, as far as is known
class al::SensorHitGroup
{
public:
    SensorHitGroup(s32 maxNum); // 002496F0
    void add(al::HitSensor* sensor); // 001CB5CC
    void remove(al::HitSensor* sensor); // 001CB5E4
    al::HitSensor* getSensor(s32 index); // 0024979C
    void clearHitSensors(); // 0024989C

    s32 mMaxSensorNum; // 0
    s32 mSensorNum; // 4
    al::HitSensor** mSensors; // 8
};

// Checks each frame which hit sensors of the scene touch, group against group, and tells each sensor which others it hit.
// 0x1c bytes
class al::HitSensorDirector
{
public:
    HitSensorDirector(); // 001D1F88
    virtual void execute(); // 001D1D98 v00
    virtual void vf04() {} // 00330448, v04
    void checkGroupHit(al::SensorHitGroup* groupA, al::SensorHitGroup* groupB); // 002497A8
    void setHitGroup(al::HitSensor* sensor); // 0024F0A8

    al::SensorHitGroup* mPlayerGroup; // 4
    al::SensorHitGroup* mRideGroup; // 8
    al::SensorHitGroup* mEyeGroup; // C
    al::SensorHitGroup* mSimpleGroup; // 10
    al::SensorHitGroup* mMapObjGroup; // 14
    al::SensorHitGroup* mCharacterGroup; // 18
};
