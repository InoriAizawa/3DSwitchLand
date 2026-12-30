#pragma once

#include "Types.hpp"

struct S_00376C48;
struct S_00376D00;

// 0xc bytes, as far as is known
struct S_00376C48
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x30 bytes, as far as is known
struct S_00376D00
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0xc];
    s32 unk1C; // 1C
    u8 unk20[0xc];
    s32 unk2C; // 2C
};
