#pragma once

#include "Types.hpp"

struct S_002DB344_0;
struct S_002DB588_0;
struct S_002DB588_E4_0;

// 0x5c bytes, as far as is known
struct S_002DB588_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    u8 unk48[0x10];
    s32 unk58; // 58
};

// 0x10 bytes, as far as is known
struct S_002DB588_E4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x40 bytes, as far as is known
struct S_002DB344_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
    s32 unk3C; // 3C
};
