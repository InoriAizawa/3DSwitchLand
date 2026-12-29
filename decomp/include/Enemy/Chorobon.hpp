#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ChorobonGenerator;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// An iron ball on a rail; a ChorobonGenerator can send out a row of them.
// 0x74 bytes
class Chorobon : public al::MapObjActor
{
public:
    Chorobon(const sead::SafeString& name); // 00314A38
    virtual void init(const al::ActorInitInfo& info); // 00314928 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 003148EC v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 003147C8 v34

    f32 mMoveSpeed; // 60
    ChorobonGenerator* mGenerator; // 64
    sead::Vector3f mClippingTrans; // 68
};

extern sead::Vector3f sChorobonCoinOffset;
