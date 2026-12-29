#pragma once

#include "Types.hpp"

struct S_00277D8C;
struct S_00277D8C_0;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_00277D8C
{
    S_00277D8C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00277D8C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace al { void initCreateActorWithPlacementInfo(al::LiveActor* actor, const al::ActorInitInfo& info); } // 00277D8C
