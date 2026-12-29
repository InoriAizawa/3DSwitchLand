#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class KeyPoseKeeper; }
namespace al { class SwitchKeepOnAreaGroup; }
namespace al { class SwitchOnAreaGroup; }

// Goes from one key pose to the next, waiting between them; a switch can start it.
// 0x8c bytes
class KeyMoveMapParts : public al::MapObjActor
{
public:
    KeyMoveMapParts(const sead::SafeString& name); // 0015E764
    virtual void init(const al::ActorInitInfo& info); // 0015E344 v04
    virtual void control(); // 0015E54C v4C
    void start(); // 0015E4B8
    void exeMove(); // 0015E5AC

    al::KeyPoseKeeper* mKeyPoseKeeper; // 60
    al::SwitchKeepOnAreaGroup* mSwitchKeepOnAreaGroup; // 64
    al::SwitchOnAreaGroup* mSwitchOnAreaGroup; // 68
    sead::Vector3f mClippingCenter; // 6C
    f32 mMoveSpeed; // 78
    s32 mMoveTime; // 7C
    s32 mWaitTime; // 80
    s32 mMoveStep; // 84
    bool mIsUseReaction; // 88
    bool mIsInvalidateClipping; // 89
    u8 unk8A[0x2];
};
