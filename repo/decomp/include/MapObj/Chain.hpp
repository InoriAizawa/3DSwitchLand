#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x6c bytes
class Chain : public al::MapObjActor
{
public:
    Chain(const sead::SafeString& name, const char* archiveName, const char* suffix); // 002741D0
    virtual void init(const al::ActorInitInfo& info); // 00166CE0 v04
    void startBreak(const sead::Vector3f& velocity); // 0027436C

    const char* mArchiveName; // 60
    const char* mSuffix; // 64
    u8 unk68; // 68
    u8 unk69[0x3];
};
