#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// Boards linked in a row: each one that has flipped open makes the next one flip open from it, then folds away.
// 0xc4 bytes
class PatanBoard : public al::MapObjActor
{
public:
    PatanBoard(const sead::SafeString& name); // 0012091C
    virtual void init(const al::ActorInitInfo& info); // 0012050C v04
    void calcCloseRotate(); // 0012032C
    void appearFrom(const sead::Vector3f& prevTrans); // 00120750
    void updatePose(const sead::Vector3f& axis, const sead::Vector3f& pivot, f32 degree); // 00278738
    void offStartSwitch(); // 00278894
    void startBySwitch(); // 00120884
    void killAll(); // 001208DC

    sead::Quatf mInitQuat; // 60
    sead::Vector3f mInitTrans; // 70
    sead::Vector3f mOpenAxis; // 7C
    sead::Vector3f mOpenPivot; // 88
    sead::Vector3f mCloseAxis; // 94
    sead::Vector3f mClosePivot; // A0
    f32 mOpenAngle; // AC
    f32 mCloseAngle; // B0
    s32 mWaitStep; // B4
    s32 mRotateStep; // B8
    PatanBoard* mPrevBoard; // BC
    PatanBoard* mNextBoard; // C0
};
