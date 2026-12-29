#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class KeyPoseKeeper; }

// Ground that moves along its key poses while the player stands on it and goes back when they are gone.
// 0x90 bytes
class FloaterMapParts : public al::MapObjActor
{
public:
    FloaterMapParts(const sead::SafeString& a1); // 0015B730
    virtual void init(const al::ActorInitInfo& info); // 0015B5D0 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0015B4D8 v34
    void updateMove(); // 0015B4FC
    void updateRide(); // 0021347C

    al::KeyPoseKeeper* mKeyPoseKeeper; // 60
    f32 mMoveDistance; // 64
    f32 mCoord; // 68
    f32 mSpeed; // 6C
    f32 mAdvanceSpeedMax; // 70
    f32 mAdvanceAccel; // 74
    f32 mBackSpeedMax; // 78
    f32 mBackAccel; // 7C
    bool mIsAlwaysInvalidClipping; // 80
    u8 unk81[0x3];
    s32 mRideTimer; // 84
    s32 mBackDelay; // 88
    s32 mTimeSinceRide; // 8C
};
