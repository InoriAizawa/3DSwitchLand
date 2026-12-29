#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EffectObjSensorNrvEmit;
class EffectObjSensorNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// An effect that is emitted when an enemy's attack touches it, at most once a second.
// 0x90 bytes
class EffectObjSensor : public al::MapObjActor
{
public:
    EffectObjSensor(const sead::SafeString& a1); // 0015B1F4
    virtual void init(const al::ActorInitInfo& info); // 0015B194 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0015B134 v34
    virtual sead::Matrix34f* getBaseMtx(); // 0032896C v38

    sead::Matrix34f mBaseMtx; // 60
};

extern EffectObjSensorNrvWait sEffectObjSensorNrvWait;
extern EffectObjSensorNrvEmit sEffectObjSensorNrvEmit;
