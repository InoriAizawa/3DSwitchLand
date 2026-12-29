#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x64 bytes
class AquariumSwimDebris : public al::MapObjActor
{
public:
    AquariumSwimDebris(const sead::SafeString& a1); // 00186D3C
    virtual void init(const al::ActorInitInfo& info); // 00186CC0 v04

    u8 unk60[0x4];
};
