#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00154A84_0;
class TelescopeArrow;
class TelescopeTarget;
class TelescopeTargetNrvEnd;
namespace al { class ActorInitInfo; }

// 0xc bytes, as far as is known
struct S_00154A84_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Turns stage switch B on once the telescope has been pointed at it long enough.
// 0x64 bytes
class TelescopeTarget : public al::MapObjActor
{
public:
    TelescopeTarget(const sead::SafeString& a1); // 00166F00
    virtual void init(const al::ActorInitInfo& info); // 00166D70 v04
    virtual void makeActorDead(); // 00166D44 v18
    virtual void control(); // 00166ECC v4C

    TelescopeArrow* mArrow; // 60
};

extern TelescopeTargetNrvEnd sTelescopeTargetNrvEnd;
