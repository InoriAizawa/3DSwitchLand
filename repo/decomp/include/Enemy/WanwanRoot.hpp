#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class WanwanRootNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x60 bytes
class WanwanRoot : public al::MapObjActor
{
public:
    WanwanRoot(const sead::SafeString& a1); // 00127C50
    virtual void init(const al::ActorInitInfo& info); // 00127BE8 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00127B70 v34
    bool isPressDown(); // 00326734

};

extern WanwanRootNrvWait sWanwanRootNrvWait;
