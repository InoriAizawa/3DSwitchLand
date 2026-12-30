#pragma once

#include "Types.hpp"

struct S_002B1C7C_4;
struct S_002B1C7C_4_0;
namespace nw { namespace gfx { class ResLightSet; } }

// 0x10 bytes, as far as is known
struct S_002B1C7C_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
class nw::gfx::ResLightSet
{
public:
    u8 unk0[0x4];
    s32 mLightNum; // 4
};

// 0x4 bytes, as far as is known
struct S_002B1C7C_4
{
    S_002B1C7C_4_0* unk0; // 0
};
