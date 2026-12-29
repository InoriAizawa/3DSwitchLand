#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
namespace al { class ActorInitInfo; }
namespace al { class AreaObj; }
namespace al { class AreaObjGroup; }
namespace al { class HitSensor; }

// A blooper: swims in strokes, chases the player inside its area and darts at them.
// 0xac bytes
class Gesso : public al::MapObjActor
{
public:
    Gesso(const sead::SafeString& name); // 002F71F8
    virtual void init(const al::ActorInitInfo& info); // 002F69CC v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002F68B4 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002F672C v34
    f32 calcVelocityScale(s32 step, s32 period, s32 peakStep, f32 minScale, f32 maxScale, s32 width); // 0021E330
    bool isPlayerInAttackRange(); // 0021E3C4
    void updateVelocity(); // 0021E48C
    void exeRecover(); // 002F639C
    void exeWait(); // 002F6B84
    void exeChase(); // 002F6DC4
    void exeAttack(); // 002F7084

    sead::Vector3f mUp; // 60
    sead::Vector3f mInitTrans; // 6C
    sead::Vector3f mFront; // 78
    al::AreaObjGroup* mAreaObjGroup; // 84
    al::AreaObj* mAreaObj; // 88
    sead::Vector3f mAreaTrans; // 8C
    sead::Vector3f mAreaNearestPos; // 98
    EnemyStateBlowDown* mBlowDownState; // A4
    bool mIsInAir; // A8
    u8 unkA9[0x3];
};
