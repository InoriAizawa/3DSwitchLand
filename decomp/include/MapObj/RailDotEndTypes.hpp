#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x60 bytes
class RailDotEnd : public al::MapObjActor
{
public:
    RailDotEnd(const sead::SafeString& a1); // 00121848
    virtual void init(const al::ActorInitInfo& info); // 001217E0 v04

};
