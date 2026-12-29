#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// A step that shakes, falls and sinks when Bowser's castle breaks down behind the player.
// 0x6c bytes
class KoopaCollapseStep : public al::MapObjActor
{
public:
    KoopaCollapseStep(const sead::SafeString& name); // 0017FBAC
    virtual void init(const al::ActorInitInfo& info); // 0017FA1C v04
    void startFallBySwitch(); // 0017FB24
    void startSignBySwitch(); // 0017FB68

    s32 mDelayFrame; // 60
    s32 mFallFrame; // 64
    s32 mSinkFrame; // 68
};
