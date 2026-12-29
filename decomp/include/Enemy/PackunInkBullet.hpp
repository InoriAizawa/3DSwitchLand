#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class InkOnScreen;
namespace al { class ActorInitInfo; }

// The ink ball: when it comes near the camera, it splashes over the screen.
// 0xa0 bytes
class PackunInkBullet : public al::MapObjActor
{
public:
    PackunInkBullet(const sead::SafeString& name); // 001600BC
    virtual void init(const al::ActorInitInfo& info); // 0015FDF0 v04
    void setDir(const sead::Vector3f& dir); // 0015F898
    void shoot(); // 0015F940
    void setTargetTrans(const sead::Vector3f& trans); // 0015F98C
    void setStartTrans(const sead::Vector3f& trans); // 0015FDC8
    void setTargetStep(f32 step); // 0015FDE4
    bool isHitScreen(const sead::Vector3f& trans); // 0015FCFC

    f32 mSpeed; // 60
    sead::Vector3f mDir; // 64
    s32 mFlyStep; // 70
    s32 mInkStep; // 74
    bool mIsShootToTarget; // 78
    u8 unk79[0x3];
    s32 mTargetStep; // 7C
    sead::Vector3f mStartTrans; // 80
    sead::Vector3f mTargetTrans; // 8C
    f32 mJumpHeight; // 98
    InkOnScreen* mInkOnScreen; // 9C
};
