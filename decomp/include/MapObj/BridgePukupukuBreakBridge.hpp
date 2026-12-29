#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BurnerNrvStandBy;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x64 bytes
class BridgePukupukuBreakBridge : public al::MapObjActor
{
public:
    BridgePukupukuBreakBridge(const sead::SafeString& name); // 001B64AC
    virtual void init(const al::ActorInitInfo& info); // 001B6478 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001B6430 v34

    s32 mCollisionOffStep; // 60
};

extern BurnerNrvStandBy sBurnerNrvStandBy;
