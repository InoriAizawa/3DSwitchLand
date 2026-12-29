#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class SpikeStickNrvWaitOnSwitchA;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class KeyPoseKeeper; }

// A roller with spikes on a pole that slams down, waits and goes back up.
// 0x100 bytes
class SpikeStick : public al::MapObjActor
{
public:
    SpikeStick(const sead::SafeString& a1); // 001225B0
    virtual void init(const al::ActorInitInfo& info); // 0012213C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00121F74 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00121E84 v34
    virtual void control(); // 00122490 v4C
    void startByStageSwitch(); // 0012244C
    s32 calcMoveTime(const sead::Vector3f& startTrans); // 003265AC

    al::KeyPoseKeeper* mKeyPoseKeeper; // 60
    s32 mMoveTime; // 64
    f32 mMoveSignDistance; // 68
    f32 mMoveSignRate; // 6C
    bool mIsCollideAtStop; // 70
    u8 unk71[0x3];
    sead::Vector3f mBodySensorPos; // 74
    bool mIsStopAtPlayer; // 80
    u8 unk81[0x3];
    sead::Vector3f mMoveBackStartTrans; // 84
    f32 mMoveBackStartRate; // 90
    sead::Matrix34f mShadowMtx; // 94
    sead::Matrix34f mStopEffectMtx; // C4
    sead::Vector3f mClippingCenter; // F4
};

extern SpikeStickNrvWaitOnSwitchA sSpikeStickNrvWaitOnSwitchA;
extern sead::Vector3f sSpikeStickStopEffectOffset;
