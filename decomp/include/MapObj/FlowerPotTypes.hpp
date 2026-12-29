#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x60 bytes
class FlowerPot : public al::MapObjActor
{
public:
    FlowerPot(const sead::SafeString& name); // 0031B74C
    virtual void init(const al::ActorInitInfo& info); // 0031B6E4 v04

};
