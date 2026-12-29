#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class LiftGeyserNrvSwitchWait;
class LiftGeyserNrvWait;
namespace al { class ActorInitInfo; }

// 0x90 bytes
class LiftGeyser : public al::MapObjActor
{
public:
    LiftGeyser(const sead::SafeString& name); // 0011E9F0
    virtual void init(const al::ActorInitInfo& info); // 0011E900 v04
    virtual void control(); // 0011E9E4 v4C
    void updateHit(bool isPush); // 00214080
    void startBySwitch(); // 0011E9D8

    sead::Vector3f mTopTrans; // 60
    sead::Vector3f mUpDir; // 6C
    s32 mWaitStep; // 78
    s32 mEmitStep; // 7C
    f32 mHeight; // 80
    f32 mMaxHeight; // 84
    f32 mFallSpeed; // 88
    bool mIsHit; // 8C
    u8 unk8D[0x3];
};

extern LiftGeyserNrvSwitchWait sLiftGeyserNrvSwitchWait;
extern LiftGeyserNrvWait sLiftGeyserNrvWait;
