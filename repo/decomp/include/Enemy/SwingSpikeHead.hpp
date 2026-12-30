#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Types.hpp"

class SwingSpike;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The iron ball; what hits it is the SwingSpike's to answer.
// 0x64 bytes
class SwingSpikeHead : public al::MapObjActor
{
public:
    SwingSpikeHead(SwingSpike* a1); // 00154A24
    virtual void init(const al::ActorInitInfo& info); // 001549CC v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001549B0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00154994 v34

    SwingSpike* mParent; // 60
};
