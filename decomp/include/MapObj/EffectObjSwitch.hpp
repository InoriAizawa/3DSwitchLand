#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// An effect that starts when stage switch A is turned on.
// 0x9c bytes
class EffectObjSwitch : public al::MapObjActor
{
public:
    EffectObjSwitch(const sead::SafeString& a1); // 0015B40C
    virtual void init(const al::ActorInitInfo& info); // 0015B2E8 v04
    virtual sead::Matrix34f* getBaseMtx(); // 00328974 v38
    void onSwitchOn(); // 0015B3C4

    sead::Matrix34f mBaseMtx; // 60
    sead::Vector3f mClippingCenter; // 90
};
