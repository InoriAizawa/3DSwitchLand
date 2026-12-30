#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/PicketItem.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Picket;
class PicketNrvWait;
struct S_C_003D2DA0_60;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_C_003D2DA0_60
{
    u8 unk0[0x4];
};

// A peg that ground pounds drive into the ground in two steps; an invincible player does both at once.
// 0x74 bytes
class Picket : public al::MapObjActor
{
public:
    Picket(const sead::SafeString& name); // 00308A18
    virtual void init(const al::ActorInitInfo& info); // 0030888C v04
    virtual void initAfterPlacement(); // 0030883C v08
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003087B4 v34
    void appearItem(); // 003086F0

    s32 mPushNum; // 60
    PicketItem mItem; // 64
    sead::Vector3f mInitTrans; // 68
};

namespace al { void setShadowTransPtr(al::LiveActor* actor, sead::Vector3f* transPtr, s32 index); } // 001CD8BC

extern PicketNrvWait sPicketNrvWait;
