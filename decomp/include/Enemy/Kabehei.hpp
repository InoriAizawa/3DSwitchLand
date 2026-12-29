#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The wall enemy that moves sideways to stand in the player's way.
// 0x9c bytes
class Kabehei : public al::MapObjActor
{
public:
    Kabehei(const sead::SafeString& name); // 00311258
    virtual void init(const al::ActorInitInfo& info); // 00310CE8 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00310B5C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003109EC v34
    bool updateEyeTrans(); // 00217BD4
    s32 moveToPlayer(f32 accel, f32 friction); // 00217CF8
    void exeBreak(); // 00311114

    sead::Vector3f mInitTrans; // 60
    sead::Vector3f mEyeTrans; // 6C
    sead::Vector3f mSideDir; // 78
    f32 mMoveRange; // 84
    f32 mMoveSpeed; // 88
    f32 mMoveOffset; // 8C
    s32 mStopFrame; // 90
    s32 mMoveDir; // 94
    bool mIsJumpLoop; // 98
    u8 unk99[0x3];
};
