#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class RollingReflectMapParts;
class RollingReflectMapPartsNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A thing that wobbles when a rolling player bounces off it.
// 0x60 bytes
class RollingReflectMapParts : public al::MapObjActor
{
public:
    RollingReflectMapParts(const sead::SafeString& name); // 001A5734
    virtual void init(const al::ActorInitInfo& info); // 001A56F4 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001A569C v34

};

namespace al { s32 isMsg14(u32 a1); } // 001E4A58

extern RollingReflectMapPartsNrvWait sRollingReflectMapPartsNrvWait;
