#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x64 bytes
class CountUpCoin : public al::MapObjActor
{
public:
    CountUpCoin(const sead::SafeString& name); // 0012B6EC
    virtual void init(const al::ActorInitInfo& info); // 0012B4E0 v04
    virtual void appear(); // 0012B6B0 v0C
    virtual void kill(); // 0012B554 v14
    void appearCountUp(s32 delay); // 00227674

    s32 mAppearDelay; // 60
};
