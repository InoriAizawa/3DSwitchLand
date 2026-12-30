#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class FallMapParts; }
namespace al { class HitSensor; }

// 0x74 bytes
class al::FallMapParts : public al::MapObjActor
{
public:
    FallMapParts(const sead::SafeString& name); // 00137060
    virtual void init(const al::ActorInitInfo& info); // 00136FE8 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00136F5C v34

    sead::Vector3f mInitialTrans; // 60
    s32 mFallTime; // 6C
    bool mIsFallSignAction; // 70
    u8 unk71[0x3];
};
