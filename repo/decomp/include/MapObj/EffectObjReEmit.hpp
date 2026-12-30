#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// An effect in the stage that starts anew each time it comes back into view.
// 0x90 bytes
class EffectObjReEmit : public al::MapObjActor
{
public:
    EffectObjReEmit(const sead::SafeString& a1); // 0015B0F8
    virtual void init(const al::ActorInitInfo& info); // 0015B00C v04
    virtual void makeActorAppeared(); // 0015AFE4 v10
    virtual void kill(); // 0015B0D0 v14
    virtual void startClipped(); // 0015AFBC v28
    virtual void endClipped(); // 0015AF90 v2C
    virtual sead::Matrix34f* getBaseMtx(); // 00328964 v38

    sead::Matrix34f mBaseMtx; // 60
};
