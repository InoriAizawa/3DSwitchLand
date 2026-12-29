#pragma once

#include "Types.hpp"

struct S_002C2AF0_C0;
struct S_002C2AF0_C0_0;
struct S_002C2AF0_C4;

// 0x24 bytes, as far as is known
struct S_002C2AF0_C0_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_002C2AF0_C0
{
    S_002C2AF0_C0_0* unk0; // 0
};

// 0x13c bytes, as far as is known
struct S_002C2AF0_C4
{
    u8 unk0[0x138];
    S_002C2AF0_C4* unk138; // 138
};
