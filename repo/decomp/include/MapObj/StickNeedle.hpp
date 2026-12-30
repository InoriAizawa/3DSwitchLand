#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class MtxConnector; }

// A stick with needles that stays fixed to the ground it stands on and hurts whoever touches it.
// 0x80 bytes
class StickNeedle : public al::MapObjActor
{
public:
    StickNeedle(const sead::SafeString& name); // 00133FBC
    virtual void init(const al::ActorInitInfo& info); // 00133F50 v04
    virtual void initAfterPlacement(); // 00133E74 v08
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0027D55C v30
    virtual void control(); // 002791C4 v4C

    al::MtxConnector* mMtxConnector; // 60
    sead::Vector3f mFixedTrans; // 64
    sead::Quatf mInitQuat; // 70
};
