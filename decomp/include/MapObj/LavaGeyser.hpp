#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class LavaGeyser;
class LavaGeyserNrvAppear;
class LavaGeyserNrvSwitchWait;
class LavaGeyserNrvUnderLava;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x9c bytes
class LavaGeyser : public al::MapObjActor
{
public:
    LavaGeyser(const sead::SafeString& name); // 0011E858
    virtual void init(const al::ActorInitInfo& info); // 0011E4A8 v04
    virtual void startClipped(); // 0011E480 v28
    virtual void endClipped(); // 0011E358 v2C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0011E404 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011E384 v34
    virtual void control(); // 0011E7B0 v4C

    f32 mDecel; // 60
    s32 mUnderLavaStep; // 64
    s32 mMoveStep; // 68
    s32 mTopLavaStep; // 6C
    f32 mHeight; // 70
    s32 mDelayStep; // 74
    sead::Vector3f mInitTrans; // 78
    sead::Vector3f mCenterTrans; // 84
    bool mIsConstantSpeed; // 90
    u8 unk91[0x3];
    f32 mSensorRadius; // 94
    f32 mSpeed; // 98
};

namespace al { void setSensorRadius(al::LiveActor* actor, f32 radius); } // 001CD850
namespace al { void setSensorFollowPosOffset(al::LiveActor* actor, const sead::Vector3f& offset); } // 001E3F2C

extern LavaGeyserNrvSwitchWait sLavaGeyserNrvSwitchWait;
extern LavaGeyserNrvUnderLava sLavaGeyserNrvUnderLava;
extern LavaGeyserNrvAppear sLavaGeyserNrvAppear;
