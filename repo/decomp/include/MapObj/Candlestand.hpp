#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CandlestandNrvBurn;
class CandlestandNrvOff;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x60 bytes
class Candlestand : public al::MapObjActor
{
public:
    Candlestand(const sead::SafeString& a1); // 0012A88C
    virtual void init(const al::ActorInitInfo& info); // 0012A800 v04
    virtual void startClipped(); // 0012A7BC v28
    virtual void endClipped(); // 0012A6C0 v2C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0012A76C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012A708 v34
    bool isBurning(); // 003267E8

};

extern CandlestandNrvOff sCandlestandNrvOff;
extern CandlestandNrvBurn sCandlestandNrvBurn;
