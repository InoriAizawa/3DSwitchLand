#pragma once

#include "Types.hpp"

struct S_001C5A68_0;
struct S_001C5A68_8;
namespace nw { namespace eft { class System; } }

// 0x10 bytes, as far as is known
struct S_001C5A68_8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC; // C
    u8 unkD; // D
    u8 unkE[0x2];
};

// 0x4 bytes, as far as is known
struct S_001C5A68_0
{
    nw::eft::System* unk0; // 0
};
