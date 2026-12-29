#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }
namespace al { class EffectObj; }

// 0x90 bytes
class al::EffectObj : public al::MapObjActor
{
public:
    EffectObj(const sead::SafeString& name); // 0031B564
    virtual void init(const al::ActorInitInfo& info); // 0031B3A4 v04
    virtual void makeActorAppeared(); // 0031B370 v10
    virtual void kill(); // 0031B4F0 v14
    virtual sead::Matrix34f* getBaseMtx(); // 00375B30 v38
    virtual void control(); // 0031B518 v4C

    sead::Matrix34f mBaseMtx; // 60
};
