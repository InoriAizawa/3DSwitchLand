#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class KeyPoseKeeper; }
namespace al { class LiveActor; }

// A cloud before the camera that follows key poses; its edge is an actor of its own.
// 0x84 bytes
class BlindCloud : public al::MapObjActor
{
public:
    BlindCloud(const sead::SafeString& a1); // 00117D50
    virtual void init(const al::ActorInitInfo& info); // 00117A34 v04
    void exeMove(); // 00117BF4
    void start(); // 00117BB4

    al::LiveActor* mEdge; // 60
    al::KeyPoseKeeper* mKeyPoseKeeper; // 64
    sead::Vector3f mClippingTrans; // 68
    f32 mMoveSpeed; // 74
    s32 mMoveTime; // 78
    s32 mWaitTime; // 7C
    s32 mCurrentMoveTime; // 80
};
