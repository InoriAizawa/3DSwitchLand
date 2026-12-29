#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x9c bytes
class SeesawMapParts : public al::MapObjActor
{
public:
    SeesawMapParts(const sead::SafeString& a1); // 0015425C
    virtual void init(const al::ActorInitInfo& info); // 00153FB4 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00153ED4 v34
    void exeWait(); // 0015406C

    sead::Quatf mInitQuat; // 60
    sead::Vector3f mSideDir; // 70
    sead::Vector3f mFrontDir; // 7C
    f32 mAngleDegree; // 88
    f32 mAngleVelocity; // 8C
    f32 mAngleMax; // 90
    s32 mRideSide; // 94
    s32 mRidePower; // 98
};
