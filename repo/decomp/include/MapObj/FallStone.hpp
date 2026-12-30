#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// A stone that waits unseen, then falls for a set time and is gone.
// 0x6c bytes
class FallStone : public al::MapObjActor
{
public:
    FallStone(const sead::SafeString& name); // 0031B6A0
    virtual void init(const al::ActorInitInfo& info); // 0031B5A0 v04

    s32 mWaitTime; // 60
    s32 mFallTime; // 64
    f32 mFallSpeed; // 68
};
