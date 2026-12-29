#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class WalkerStateChase;
class WalkerStateWander;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// A Spiny: wanders about and runs after the player.
// 0x6c bytes
class Togezo : public al::MapObjActor
{
public:
    Togezo(const sead::SafeString& name); // 0030B858
    virtual void init(const al::ActorInitInfo& info); // 0030B604 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0030B534 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0030B47C v34
    virtual void control(); // 0030B7CC v4C

    WalkerStateWander* mStateWander; // 60
    WalkerStateChase* mStateChase; // 64
    EnemyStateBlowDown* mStateBlowDown; // 68
};
