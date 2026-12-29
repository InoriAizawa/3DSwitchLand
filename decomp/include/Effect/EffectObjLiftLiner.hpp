#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

class EffectObjLiftLiner;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x60 bytes
class EffectObjLiftLiner : public al::MapObjActor
{
public:
    EffectObjLiftLiner(const sead::SafeString& name); // 00189088
    virtual void init(const al::ActorInitInfo& info); // 00188F9C v04
    virtual void control(); // 00189018 v4C

};

namespace al { bool isRailReachedEnd(al::LiveActor* actor); } // 00337690
