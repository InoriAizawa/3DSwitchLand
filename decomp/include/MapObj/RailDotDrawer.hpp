#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class RailDotDrawer;
struct S_C_003C834C_60_10;
namespace al { class ActorInitInfo; }
namespace al { class LiveActorGroup; }

// 0x4 bytes, as far as is known
struct S_C_003C834C_60_10
{
    s32 unk0; // 0
};

// Puts dots along a rail to show the way of a moving platform.
// 0x70 bytes
class RailDotDrawer : public al::MapObjActor
{
public:
    RailDotDrawer(const sead::SafeString& name); // 00143A88
    virtual void init(const al::ActorInitInfo& info); // 0014379C v04

    al::LiveActorGroup* mDotGroup; // 60
    s32 mDotNum; // 64
    f32 mDotInterval; // 68
    s32 unk6C; // 6C
};
