#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// The marks that a broken Dossun leaves behind; one of two pictures by chance.
// 0x64 bytes
class DossunTrace : public al::MapObjActor
{
public:
    DossunTrace(const sead::SafeString& name, const char* archiveName); // 0012BE04
    virtual void init(const al::ActorInitInfo& info); // 0012BDA8 v04

    const char* mArchiveName; // 60
};
