#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class MagicBallNrvDisappear;
class MagicBallNrvFly;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The magic that Kameck shoots at the player.
// 0x60 bytes
class MagicBall : public al::MapObjActor
{
public:
    MagicBall(const sead::SafeString& name); // 0031F938
    virtual void init(const al::ActorInitInfo& info); // 0031F8C0 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0031F798 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031F6C0 v34
    void shoot(const sead::Vector3f& trans, const sead::Vector3f& dir); // 0031F808

};

extern MagicBallNrvFly sMagicBallNrvFly;
extern MagicBallNrvDisappear sMagicBallNrvDisappear;
