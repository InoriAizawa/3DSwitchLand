#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class EnemyStatePressDown;
class PukupukuLoopRail;
class PukupukuLoopRailNrvBlowDown;
class PukupukuLoopRailNrvFlyWait;
class PukupukuLoopRailNrvHipDropDown;
class PukupukuLoopRailNrvPressDown;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// A Cheep Cheep that goes around a rail; the rail's points say where it leaves the water and flies.
// 0x78 bytes
class PukupukuLoopRail : public al::MapObjActor
{
public:
    PukupukuLoopRail(const sead::SafeString& name); // 00176094
    virtual void init(const al::ActorInitInfo& info); // 00175E70 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00175DE0 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00175CF8 v34
    virtual void control(); // 00176004 v4C

    f32 mMoveSpeed; // 60
    EnemyStateBlowDown* mBlowDownState; // 64
    EnemyStatePressDown* mHipDropDownState; // 68
    sead::Vector3f mClippingTrans; // 6C
};

namespace al { bool moveSyncRailLoop(al::LiveActor* actor, f32 speed); } // 0026949C

extern PukupukuLoopRailNrvFlyWait sPukupukuLoopRailNrvFlyWait;
extern PukupukuLoopRailNrvPressDown sPukupukuLoopRailNrvPressDown;
extern PukupukuLoopRailNrvHipDropDown sPukupukuLoopRailNrvHipDropDown;
extern PukupukuLoopRailNrvBlowDown sPukupukuLoopRailNrvBlowDown;
