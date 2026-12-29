#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class KeyPoseKeeper; }

// Follows its key poses; from a key that says so it does not move on but falls to the next one.
// 0x8c bytes
class KeyMoveAndFallParts : public al::MapObjActor
{
public:
    KeyMoveAndFallParts(const sead::SafeString& name); // 0018DDBC
    virtual void init(const al::ActorInitInfo& info); // 0018D964 v04
    void startByStageSwitch(); // 0018DA6C
    void exeMove(); // 0018DC1C

    al::KeyPoseKeeper* mKeyPoseKeeper; // 60
    sead::Vector3f mClippingTrans; // 64
    f32 mMoveSpeed; // 70
    s32 mMoveTime; // 74
    s32 mWaitTime; // 78
    s32 mMoveStep; // 7C
    f32 mFallAccel; // 80
    s32 mFallStep; // 84
    bool mIsDisappearAtEnd; // 88
    u8 unk89[0x3];
};
