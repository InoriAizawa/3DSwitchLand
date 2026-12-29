#pragma once

#include "Types.hpp"

struct S_001A203C_10;
struct S_001A203C_10_0;
struct S_001A203C_1C;
struct S_001A203C_1C_14;

// 0x18 bytes, as far as is known
struct S_001A203C_1C
{
    u8 unk0[0x14];
    S_001A203C_1C_14* unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_001A203C_10_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_001A203C_1C_14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001A203C_10
{
    S_001A203C_10_0* unk0; // 0
};
