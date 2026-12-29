#pragma once

#include "Types.hpp"

struct S_001C0E20_10;
struct S_001C0E20_10_0;
struct S_001C0E20_C;
struct S_001C0E20_C_0;

// 0x10 bytes, as far as is known
struct S_001C0E20_C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_001C0E20_10_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001C0E20_C
{
    S_001C0E20_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001C0E20_10
{
    S_001C0E20_10_0* unk0; // 0
};
