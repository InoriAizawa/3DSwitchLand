#pragma once

#include "Types.hpp"

struct S_0026EF80;
struct S_0026EF80_14;
struct S_0026EF80_14_0;
namespace al { class LiveActor; }

// 0x18 bytes, as far as is known
struct S_0026EF80
{
    u8 unk0[0x14];
    S_0026EF80_14* unk14; // 14
};

// 0xc bytes, as far as is known
struct S_0026EF80_14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0026EF80_14
{
    S_0026EF80_14_0* unk0; // 0
};

namespace al { bool isVelocityFast(al::LiveActor* actor, f32 speed); } // 0026EF80
namespace al { al::LiveActor* getPlayerActor(); } // 0026EFD0
