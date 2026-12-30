#pragma once

#include "Types.hpp"

struct S_002DE414;
struct S_002DE414_4;
struct S_002DE414_4_0;

// 0x10 bytes, as far as is known
struct S_002DE414_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x24 bytes, as far as is known
struct S_002DE414
{
    s32* unk0; // 0
    S_002DE414_4* unk4; // 4
    u8 unk8; // 8
    u8 unk9; // 9
    u8 unkA[0x2];
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_002DE414_4
{
    S_002DE414_4_0* unk0; // 0
};
