#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x60 bytes
class FixMapParts : public al::MapObjActor
{
public:
    FixMapParts(const sead::SafeString& a1); // 0012C320
    virtual void init(const al::ActorInitInfo& info); // 0012C220 v04
    virtual void appear(); // 0012C2EC v0C
    void initMapParts(const al::ActorInitInfo& info); // 002D565C

};
