#pragma once

#include "Library/LiveActor/HitSensorType.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class DossunNrvBreak;
class DossunNrvFall;
class DossunNrvFallSign;
class DossunNrvLand;
class DossunNrvRecover;
class DossunNrvWait;
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class SensorHitGroup; }

// 0x40 bytes, as far as is known
class al::HitSensor
{
public:
    HitSensor(al::LiveActor* actor, const char* name, HitSensorType type, f32 radius, u16 maxSensorNum, sead::Vector3f* followPos, sead::Matrix34f* followMtx, const sead::Vector3f& offset); // 001EBB68
    void invalidate(); // 001EB958
    void validateBySystem(); // 001EB9F4
    void invalidateBySystem(); // 001EBA40
    s32 validate(); // 001EBB1C
    void update(); // 001EBA84
    void addHitSensor(al::HitSensor* sensor); // 00249774
    void setFollowPosPtr(sead::Vector3f* followPos); // 001EB9E4
    void setFollowMtxPtr(sead::Matrix34f* mtx); // 001EB9B8

    const char* mName; // 0
    HitSensorType mType; // 4
    sead::Vector3f mPosition; // 8
    f32 mRadius; // 14
    u16 mMaxSensorNum; // 18
    u16 mSensorNum; // 1A
    al::HitSensor** mSensors; // 1C
    al::SensorHitGroup* mHitGroup; // 20
    bool mIsValidBySystem; // 24
    bool mIsValid; // 25
    u8 unk26[0x2];
    al::LiveActor* mParentActor; // 28
    sead::Vector3f* mFollowPos; // 2C
    sead::Matrix34f* mFollowMtx; // 30
    sead::Vector3f mFollowPosOffset; // 34
};

extern DossunNrvWait sDossunNrvWait;
extern DossunNrvFallSign sDossunNrvFallSign;
extern DossunNrvFall sDossunNrvFall;
extern DossunNrvLand sDossunNrvLand;
extern DossunNrvRecover sDossunNrvRecover;
extern DossunNrvBreak sDossunNrvBreak;
extern sead::Vector3f sDossunCoinOffset;
