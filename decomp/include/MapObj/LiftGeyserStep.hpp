#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// A platform that a lava geyser lifts and lets fall again and again.
// 0xb0 bytes
class LiftGeyserStep : public al::MapObjActor
{
public:
    LiftGeyserStep(const sead::SafeString& name); // 0014E138
    virtual void init(const al::ActorInitInfo& info); // 0014DC60 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0014DC20 v30
    virtual void control(); // 0014DF68 v4C
    void startBySwitch(); // 0014DF24
    void exeFall(); // 0014DFCC

    sead::Vector3f mStartTrans; // 60
    f32 mHeight; // 6C
    s32 mWaitStep; // 70
    s32 mSwitchOnDelayStep; // 74
    s32 mUpStep; // 78
    s32 mKeepStep; // 7C
    f32 mCurrentHeight; // 80
    f32 mVelocityY; // 84
    al::LiveActor* mGeyserModel; // 88
    sead::Vector3f mGeyserTopOffset; // 8C
    sead::Vector3f mClippingCenter; // 98
    sead::Vector3f mSensorPos; // A4
};
