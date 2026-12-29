#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// Turns around one axis at a steady speed; with stage switch A it waits until that is on.
// 0x68 bytes
class RotateMapParts : public al::MapObjActor
{
public:
    RotateMapParts(const sead::SafeString& name); // 00153E9C
    virtual void init(const al::ActorInitInfo& info); // 00153D7C v04
    void startRotateByStageSwitch(); // 00153E64

    s32 mRotateAxis; // 60
    s32 mRotateSpeed; // 64
};
