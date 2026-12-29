#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class WheelMapParts;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class SwitchKeepOnAreaGroup; }
namespace al { class SwitchOnAreaGroup; }

// A wheel that the player turns by walking on it; on a rail it rolls along.
// 0xa8 bytes
class WheelMapParts : public al::MapObjActor
{
public:
    WheelMapParts(const sead::SafeString& name); // 00146330
    virtual void init(const al::ActorInitInfo& info); // 00145BA8 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00145ADC v34
    virtual void control(); // 00145D0C v4C
    void exeWait(); // 00145D6C

    al::SwitchKeepOnAreaGroup* mSwitchKeepOnAreaGroup; // 60
    al::SwitchOnAreaGroup* mSwitchOnAreaGroup; // 64
    sead::Quatf mStartQuat; // 68
    sead::Vector3f mSideDir; // 78
    sead::Vector3f mFrontDir; // 84
    f32 mRailDegree; // 90
    f32 mRotateDegree; // 94
    f32 mRotateSpeed; // 98
    f32 mAccel; // 9C
    f32 mPlayerOffset; // A0
    bool mIsRailForward; // A4
    u8 unkA5[0x3];
};

namespace al { bool isRailGoingFront(al::LiveActor* actor); } // 001DD3E0
