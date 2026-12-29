#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class KeyPoseKeeper; }

// A platform that switch A sends along its key poses; it comes back by itself.
// 0x80 bytes
class GoAndReturnParts : public al::MapObjActor
{
public:
    GoAndReturnParts(const sead::SafeString& name); // 0016C464
    virtual void init(const al::ActorInitInfo& info); // 0016C0B4 v04
    void start(); // 0016C2D0
    void exeReturn(); // 0016C344

    al::KeyPoseKeeper* mKeyPoseKeeper; // 60
    sead::Vector3f mClippingTrans; // 64
    f32 mSpeed; // 70
    s32 mMoveTime; // 74
    s32 mWaitTime; // 78
    s32 mMoveStep; // 7C
};
