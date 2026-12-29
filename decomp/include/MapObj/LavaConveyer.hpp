#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0xa4 bytes
class LavaConveyer : public al::MapObjActor
{
public:
    LavaConveyer(const sead::SafeString& name); // 0013C8A4
    virtual void init(const al::ActorInitInfo& info); // 0013C6FC v04
    void startByStageSwitch(); // 0013C870
    s32 updateMove(); // 0021372C

    sead::Quatf mStartQuat; // 60
    sead::Vector3f mClippingCenter; // 70
    sead::Vector3f mUpDir; // 7C
    f32 mMoveSpeed; // 88
    f32 mLiftFrame; // 8C
    f32 mLiftHeight; // 90
    u8 unk94[0x4];
    s32 mRotateAxis; // 98
    f32 mRotateSpeed; // 9C
    f32 mRotateDegree; // A0
};
