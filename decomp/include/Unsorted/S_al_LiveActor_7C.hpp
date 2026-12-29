#pragma once

#include "Types.hpp"

namespace al { class ActorParamMove; }

// 0x30 bytes, as far as is known
struct S_al_LiveActor_7C
{
    s32 unk0; // 0
    al::ActorParamMove* unk4; // 4
    al::ActorParamMove* unk8; // 8
    u8 unkC[0x20];
    u8 unk2C; // 2C
    u8 unk2D[0x3];
};
