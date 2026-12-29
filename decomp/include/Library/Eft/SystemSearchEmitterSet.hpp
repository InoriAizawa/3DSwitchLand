#pragma once

#include "Types.hpp"

struct S_0036EA60;
struct S_0036EA60__4;
struct S_0036EA60__4_0;
struct S_0036EA60__4_0_18;
struct S_0036EA60__4_0_18_0;
struct S_0036EA60__4_0_C;

// 0x4 bytes, as far as is known
struct S_0036EA60
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0036EA60__4
{
    S_0036EA60__4_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0036EA60__4_0_C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x28 bytes, as far as is known
struct S_0036EA60__4_0_18
{
    S_0036EA60__4_0_18_0* unk0; // 0
    u8 unk4[0x24];
};

// 0xc bytes, as far as is known
struct S_0036EA60__4_0_18_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_0036EA60__4_0
{
    u8 unk0[0xc];
    S_0036EA60__4_0_C* unkC; // C
    s32 unk10; // 10
    u8 unk14[0x4];
    S_0036EA60__4_0_18* unk18; // 18
};
