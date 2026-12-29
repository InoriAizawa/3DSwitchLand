#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003C6B44_60;
class TeresaGroup;
class TeresaGroupNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class AreaObjGroup; }
namespace al { class LiveActorGroup; }

// 0x4 bytes, as far as is known
struct S_C_003C6B44_60
{
    s32* unk0; // 0
};

// Creates the ghosts that are linked to it and gives them the linked areas.
// 0x68 bytes
class TeresaGroup : public al::MapObjActor
{
public:
    TeresaGroup(const sead::SafeString& name); // 0013416C
    virtual void init(const al::ActorInitInfo& info); // 00134020 v04

    al::LiveActorGroup* mTeresaGroup; // 60
    al::AreaObjGroup* mAreaGroup; // 64
};

extern TeresaGroupNrvWait sTeresaGroupNrvWait;
