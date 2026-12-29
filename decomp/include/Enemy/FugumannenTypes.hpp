#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x68 bytes
class Fugumannen : public al::MapObjActor
{
public:
    Fugumannen(const sead::SafeString& name); // 0011A5B4
    virtual void init(const al::ActorInitInfo& info); // 0011A498 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0011A43C v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0011A38C v34

    f32 mMoveSpeed; // 60
    EnemyStateBlowDown* mBlowDownState; // 64
};
