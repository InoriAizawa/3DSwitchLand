#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

class EffectObjWaterColumnNrvAppear;
namespace al { class ActorInitInfo; }

// 0x60 bytes
class EffectObjWaterColumn : public al::MapObjActor
{
public:
    EffectObjWaterColumn(const sead::SafeString& name); // 001957E4
    virtual void init(const al::ActorInitInfo& info); // 001956E8 v04
    virtual void appear(); // 001957C4 v0C
    bool tryAppear(const sead::Vector3f& position, const sead::Vector3f& velocity); // 001955A8

};

extern EffectObjWaterColumnNrvAppear sEffectObjWaterColumnNrvAppear;
