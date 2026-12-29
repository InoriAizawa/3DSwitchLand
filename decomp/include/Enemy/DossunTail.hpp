#pragma once

#include "Item/ItemType.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DossunTrace;
namespace al { class ActorInitInfo; }
namespace al { class BreakModel; }
namespace al { class CollisionObj; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// A Dossun on the rail that jumps from one rail point to the next; its tail is an actor of its own.
// 0xe0 bytes
class DossunTail : public al::MapObjActor
{
public:
    DossunTail(const sead::SafeString& name); // 00119DE0
    virtual void init(const al::ActorInitInfo& info); // 00119644 v04
    virtual void makeActorAppeared(); // 00119624 v10
    virtual void makeActorDead(); // 00119604 v18
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00119204 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00118E9C v34
    virtual void control(); // 00119954 v4C
    void breakByMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001194DC
    bool isSensorBesideBody(al::HitSensor* sensor); // 003261A0
    bool isSensorUnderBody(al::HitSensor* sensor); // 003262FC
    void exeTurn(); // 00119C54

    f32 mMoveSpeed; // 60
    s32 unk64; // 64
    s32 mRailSectionIndex; // 68
    sead::Vector3f mClippingTrans; // 6C
    sead::Vector3f mSideDir; // 78
    sead::Vector3f mUpDir; // 84
    f32 mJumpQuadCoef; // 90
    f32 mJumpLinearCoef; // 94
    al::CollisionObj* mRoofCollision; // 98
    f32 mFallStartY; // 9C
    sead::Matrix34f mCollisionMtx; // A0
    al::LiveActor* mTail; // D0
    ItemType mItemType; // D4
    DossunTrace* mTraceModel; // D8
    al::BreakModel* mBreakModel; // DC
};
