#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x60 bytes
class TransparentWall : public al::MapObjActor
{
public:
    TransparentWall(const sead::SafeString& name); // 0016756C
    virtual void init(const al::ActorInitInfo& info); // 001674A4 v04
    virtual void makeActorDead(); // 001674A0 v18

};
