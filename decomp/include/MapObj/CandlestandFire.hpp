#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"

class CandlestandFireNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x60 bytes
class CandlestandFire : public al::MapObjActor
{
public:
    CandlestandFire(const sead::SafeString& a1); // 00159F54
    virtual void init(const al::ActorInitInfo& info); // 00159E0C v04
    virtual void startClipped(); // 00159DE4 v28
    virtual void endClipped(); // 00159D7C v2C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00159DA8 v30

};

extern CandlestandFireNrvWait sCandlestandFireNrvWait;
