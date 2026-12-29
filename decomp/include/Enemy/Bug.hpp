#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Bug;
class BugNrvAttackHit;
class BugNrvBlowDown;
class BugNrvHipDropDown;
class BugNrvPressDown;
class BugNrvWait;
class BugParam;
class EnemyStateBlowDown;
class EnemyStatePressDown;
namespace al { class ActorInitInfo; }
namespace al { class ActorParamMove; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
class BugParam
{
public:
    al::ActorParamMove* mWaitMove; // 0
    al::ActorParamMove* mFarMove; // 4
    al::ActorParamMove* mNearMove; // 8
};

// A flying bug that waits around a place and follows the player at the height where it was set.
// 0x88 bytes
class Bug : public al::MapObjActor
{
public:
    Bug(const sead::SafeString& name); // 002D4750
    virtual void init(const al::ActorInitInfo& info); // 002D453C v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002D4448 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002D42F8 v34

    sead::Vector3f mWaitPosition; // 60
    s32 mMoveTime; // 6C
    sead::Vector3f mInitPosition; // 70
    BugParam* mParam; // 7C
    EnemyStateBlowDown* mStateBlowDown; // 80
    EnemyStatePressDown* mStatePressDown; // 84
};

namespace al { void walkAndTurnToTarget(al::LiveActor* actor, const sead::Vector3f& target, f32 accel, f32 gravity, f32 friction, f32 turnDegree); } // 001DB218
namespace al { void setColliderFollowFloor(al::LiveActor* actor, bool isFollow); } // 002535C0

extern BugNrvWait sBugNrvWait;
extern BugNrvAttackHit sBugNrvAttackHit;
extern BugNrvPressDown sBugNrvPressDown;
extern BugNrvHipDropDown sBugNrvHipDropDown;
extern BugNrvBlowDown sBugNrvBlowDown;
