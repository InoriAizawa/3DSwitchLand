#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"

class EffectObjStreamNrvWait;
class EffectObjSwitchNrvOn;
namespace al { class ActorInitInfo; }

// 0x90 bytes
class EffectObjStream : public al::MapObjActor
{
public:
    EffectObjStream(const sead::SafeString& a1); // 0015B2BC
    virtual void init(const al::ActorInitInfo& info); // 0015B230 v04

    sead::Matrix34f mEffectMtx; // 60
};

extern EffectObjStreamNrvWait sEffectObjStreamNrvWait;
extern EffectObjSwitchNrvOn sEffectObjSwitchNrvOn;
