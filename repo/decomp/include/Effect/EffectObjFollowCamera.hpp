#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// An effect that goes with the camera, such as falling snow.
// 0x90 bytes
class EffectObjFollowCamera : public al::MapObjActor
{
public:
    EffectObjFollowCamera(const sead::SafeString& name); // 0019C658
    virtual void init(const al::ActorInitInfo& info); // 0019C500 v04
    virtual void appear(); // 0019C60C v0C
    virtual void kill(); // 0019C5DC v14
    virtual void control(); // 0019C63C v4C

    sead::Matrix34f mCameraMtx; // 60
};
