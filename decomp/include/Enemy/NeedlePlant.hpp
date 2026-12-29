#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class NeedlePlantNrvBlowDown;
class NeedlePlantNrvBreak;
class NeedlePlantNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x64 bytes
class NeedlePlant : public al::MapObjActor
{
public:
    NeedlePlant(const sead::SafeString& name); // 001301A4
    virtual void init(const al::ActorInitInfo& info); // 001300D0 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00130050 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0012FEA0 v34

    EnemyStateBlowDown* mStateBlowDown; // 60
};

extern NeedlePlantNrvWait sNeedlePlantNrvWait;
extern NeedlePlantNrvBreak sNeedlePlantNrvBreak;
extern NeedlePlantNrvBlowDown sNeedlePlantNrvBlowDown;
