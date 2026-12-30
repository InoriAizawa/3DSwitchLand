#pragma once

#include "Types.hpp"

struct S_0015D914_18;
struct S_0015D914_18_C;
struct S_0015D914_18_C_10;
struct S_0015D914_18_C_10_0;

// 0x10 bytes, as far as is known
struct S_0015D914_18
{
    u8 unk0[0xc];
    S_0015D914_18_C* unkC; // C
};

// 0x14 bytes, as far as is known
struct S_0015D914_18_C
{
    u8 unk0[0x10];
    S_0015D914_18_C_10* unk10; // 10
};

// 0x30 bytes, as far as is known
struct S_0015D914_18_C_10_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x34 bytes, as far as is known
struct S_0015D914_18_C_10
{
    S_0015D914_18_C_10_0* unk0; // 0
    u8 unk4[0x24];
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
};
