#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PooSpanner;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// The wrench a Poo throws: it grows while it flies and breaks on anything it meets.
// 0x68 bytes
class PooSpanner : public al::MapObjActor, public IThrowObj
{
public:
    PooSpanner(const sead::SafeString& name); // 001211B0
    virtual void init(const al::ActorInitInfo& info); // 00121028 v04
    virtual void appear(); // 00121094 v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00120FBC v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00120E28 v34
    virtual void control(); // 001210EC v4C
    virtual bool isEnableThrow() { return true; } // 00376BB4 for its second parent, v60
    virtual void startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity); // v64

    s32 mLifeTimer; // 64
};

namespace rp { void appearCountUpCoinAbove(al::LiveActor* actor); } // 0025F414
namespace rp { void appearCountUpCoinAbove(al::LiveActor* actor, const sead::Vector3f& trans); } // 0025F430
namespace al { void startHitReactionEnd(al::LiveActor* a1); } // 00278454
namespace al { bool isHitPlaneSensor(al::HitSensor* self, al::HitSensor* other, const sead::Vector3f& normal); } // 00278554
