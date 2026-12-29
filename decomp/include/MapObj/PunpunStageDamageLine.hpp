#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// One line of fire; its sensor stays at the point of the line nearest to the player.
// 0x7c bytes
class PunpunStageDamageLine : public al::MapObjActor
{
public:
    PunpunStageDamageLine(f32 length); // 001BA99C
    virtual void init(const al::ActorInitInfo& info); // 001BA8E8 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001BA81C v30
    void updateLine(); // 001BA860

    f32 mLength; // 60
    sead::Vector3f mStart; // 64
    sead::Vector3f mEnd; // 70
};
