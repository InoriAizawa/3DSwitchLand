#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PeachRope;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class JointLookAtController; }

// Peach tied up behind the last goal: the player's touch frees her, and she walks to Mario's side for the pose.
// 0x6c bytes
class Peach : public al::MapObjActor
{
public:
    Peach(const sead::SafeString& name); // 002F8D24
    virtual void init(const al::ActorInitInfo& info); // 002F8BC0 v04
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 002F8AB8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 002F89D8 v34
    void startGoalPoseWait(); // 002F8BA8
    void startGoalPoseLast(bool isPlayerMini); // 002F8B30

    PeachRope* mRope; // 60
    al::JointLookAtController* mJointLookAtController; // 64
    bool mIsRescueEnabled; // 68
    u8 unk69[0x3];
};
