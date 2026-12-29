#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x60 bytes
class FireBall : public al::MapObjActor
{
public:
    FireBall(const sead::SafeString& name); // 00314FDC
    virtual void init(const al::ActorInitInfo& info); // 00314EDC v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00314E38 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00314DC4 v34
    void shoot(const sead::Vector3f& trans, const sead::Vector3f& dir, f32 speed); // 00314F44

};
