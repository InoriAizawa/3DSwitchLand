#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// Ground that tilts to where the player stands on it.
// 0xb8 bytes
class WobbleMapParts : public al::MapObjActor
{
public:
    WobbleMapParts(const sead::SafeString& a1); // 00155928
    virtual void init(const al::ActorInitInfo& info); // 001555D8 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0015541C v34
    void exeWait(); // 001556AC

    sead::Quatf mInitQuat; // 60
    sead::Vector3f mInitUpDir; // 70
    sead::Quatf mTiltQuat; // 7C
    sead::Vector3f mAngleVelocity; // 8C
    sead::Vector3f mTargetUpDir; // 98
    u8 unkA4[0xc];
    f32 mAngleMax; // B0
    bool mIsAtLimit; // B4
    u8 unkB5[0x3];
};
