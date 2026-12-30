#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x60 bytes
class PeachRope : public al::MapObjActor
{
public:
    PeachRope(const sead::SafeString& name); // 00321AC4
    virtual void init(const al::ActorInitInfo& info); // 00321A58 v04
    virtual void kill(); // 00321AAC v14

};
