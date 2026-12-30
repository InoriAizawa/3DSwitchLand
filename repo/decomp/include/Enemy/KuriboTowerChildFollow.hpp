#pragma once

#include "Types.hpp"

struct S_0025A28C_64;
struct S_0025A28C_64_28;

// 0x4 bytes, as far as is known
struct S_0025A28C_64_28
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_0025A28C_64
{
    s32 unk0; // 0
    u8 unk4[0x24];
    S_0025A28C_64_28* unk28; // 28
};

f32 powF(f32 x, f32 y); // 00259B18
