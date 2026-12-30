#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A block with nothing in it; it can only be bumped.
// 0x70 bytes
class BlockEmpty : public al::MapObjActor
{
public:
    BlockEmpty(const sead::SafeString& a1); // 002660F0
    virtual void init(const al::ActorInitInfo& info); // 00118468 v04
    virtual void makeActorAppeared(); // 00118444 v10
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011836C v34
    virtual void control(); // 00118610 v4C

    s32 mHitSeTimer; // 60
    sead::Vector3f mClippingTrans; // 64
};
