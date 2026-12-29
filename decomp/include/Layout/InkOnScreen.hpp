#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x68 bytes
class InkOnScreen : public al::MapObjActor
{
public:
    InkOnScreen(const sead::SafeString& name); // 00140FF4
    virtual void init(const al::ActorInitInfo& info); // 00140F10 v04
    virtual void appear(); // 00140FC8 v0C

    s32 unk60; // 60
    s32 unk64; // 64
};
