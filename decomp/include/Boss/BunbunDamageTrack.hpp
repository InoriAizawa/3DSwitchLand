#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The burning trail that Boom Boom leaves on the ground while he spins.
// 0x90 bytes
class BunbunDamageTrack : public al::MapObjActor
{
public:
    BunbunDamageTrack(const sead::SafeString& name); // 00179CE0
    virtual void init(const al::ActorInitInfo& info); // 00179BE4 v04
    virtual void appear(); // 00179CDC v0C
    virtual void kill(); // 00179C6C v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00179BB4 v30
    virtual sead::Matrix34f* getBaseMtx(); // 0032B2E4 v38
    void appearAt(const sead::Matrix34f& mtx); // 00179B38

    sead::Matrix34f mEffectMtx; // 60
};
