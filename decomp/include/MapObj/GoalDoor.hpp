#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/IUseGoal.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GoalDoorNrvBind;
class GoalDoorNrvEnd;
class GoalDoorNrvWait;
class PlayerBindPuppet;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The door at the end of a Toad House, which the player leaves through.
// 0xa4 bytes
class GoalDoor : public al::MapObjActor, public IUseGoal
{
public:
    GoalDoor(const sead::SafeString& name); // 003159E4
    virtual void init(const al::ActorInitInfo& info); // 003157E0 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00315728 v34
    virtual void control(); // 00315870 v4C
    virtual bool isCaught(); // v60
    virtual bool isShowClear(); // v64
    virtual bool isDemoEnd(); // v68
    void exeBind(); // 0031588C

    PlayerBindPuppet* mPuppet; // 64
    sead::Quatf mPuppetQuat; // 68
    sead::Vector3f mPuppetTrans; // 78
    sead::Vector3f mInitTrans; // 84
    sead::Vector3f mDoorFrontTrans; // 90
    s32 mWallTouchTimer; // 9C
    bool mIsCaught; // A0
    u8 unkA1[0x3];
};

extern GoalDoorNrvWait sGoalDoorNrvWait;
extern GoalDoorNrvBind sGoalDoorNrvBind;
extern GoalDoorNrvEnd sGoalDoorNrvEnd;
