#pragma once

#include "Types.hpp"

struct S_00196E98;
struct S_00196E98_4;
struct S_00196E98_4_1C;
struct S_00196E98_4_1C_0;

// 0x8 bytes, as far as is known
struct S_00196E98
{
    u8 unk0[0x4];
    S_00196E98_4* unk4; // 4
};

// 0x20 bytes, as far as is known
struct S_00196E98_4
{
    u8 unk0[0x1c];
    S_00196E98_4_1C* unk1C; // 1C
};

// 0x8 bytes, as far as is known
struct S_00196E98_4_1C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00196E98_4_1C
{
    S_00196E98_4_1C_0* unk0; // 0
};
