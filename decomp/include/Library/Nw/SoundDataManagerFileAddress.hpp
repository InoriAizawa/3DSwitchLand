#pragma once

#include "Types.hpp"

struct S_00375F28;
struct S_00375F8C;
struct S_00375F8C_;

// 0x214 bytes, as far as is known
struct S_00375F28
{
    u8 unk0[0x210];
    s32 unk210; // 210
};

// 0x210 bytes, as far as is known
struct S_00375F8C_
{
    u8 unk0[0x20c];
    S_00375F8C* unk20C; // 20C
};

// 0x8 bytes, as far as is known
struct S_00375F8C
{
    s32 unk0; // 0
    s32 unk4; // 4
};
