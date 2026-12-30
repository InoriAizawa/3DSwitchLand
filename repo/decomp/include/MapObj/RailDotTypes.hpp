#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x60 bytes
class RailDot : public al::MapObjActor
{
public:
    RailDot(const sead::SafeString& name); // 003134C0
    virtual void init(const al::ActorInitInfo& info); // 0031345C v04

};
