#pragma once

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x88 bytes
class SlideMapParts : public al::MapObjActor
{
public:
    SlideMapParts(const sead::SafeString& name); // 00143DD4
    virtual void init(const al::ActorInitInfo& info); // 00143AD4 v04
    void startByStageSwitch(); // 00143C54

    sead::Vector3f mStartTrans; // 60
    s32 mMoveAxis; // 6C
    f32 mMoveDistance; // 70
    f32 mSpeed; // 74
    s32 mWaitTime; // 78
    S_002693D0 unk7C; // 7C
    s32 mDelayTime; // 80
    u8 unk84; // 84
    u8 unk85[0x3];
};
