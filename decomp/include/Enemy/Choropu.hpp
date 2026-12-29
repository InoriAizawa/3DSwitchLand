#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ChoropuNrvAppear;
class ChoropuNrvAttackHit;
class ChoropuNrvBlowDown;
class ChoropuNrvPressDown;
class ChoropuNrvWalk;
class EnemyStateBlowDown;
class RailPointList;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The mole enemy: it walks from rail point to rail point and looks around between them.
// 0x74 bytes
class Choropu : public al::LiveActor
{
public:
    Choropu(const sead::SafeString& name); // 0030F4C0
    virtual void init(const al::ActorInitInfo& info); // 0030EF3C v04
    virtual void appear(); // 0030F054 v0C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0030EE78 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0030EDA8 v34
    void exeTurn(); // 0030F094

    sead::Vector3f mClippingTrans; // 60
    EnemyStateBlowDown* mStateBlowDown; // 6C
    RailPointList* mRailPoints; // 70
};

extern ChoropuNrvWalk sChoropuNrvWalk;
extern ChoropuNrvAppear sChoropuNrvAppear;
extern ChoropuNrvAttackHit sChoropuNrvAttackHit;
extern ChoropuNrvPressDown sChoropuNrvPressDown;
extern ChoropuNrvBlowDown sChoropuNrvBlowDown;
