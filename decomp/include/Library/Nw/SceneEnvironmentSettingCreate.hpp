#pragma once

#include "Types.hpp"

struct S_002A6F90_14;
struct S_002A6F90_14_4;
struct S_002A6F90_14_4_4;
struct S_002A6F90_14_4_4_0;

// 0x10 bytes, as far as is known
struct S_002A6F90_14_4_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_002A6F90_14
{
    s32 unk0; // 0
    S_002A6F90_14_4* unk4; // 4
    u8 unk8; // 8
    u8 unk9[0x3];
};

// 0x4 bytes, as far as is known
struct S_002A6F90_14_4_4
{
    S_002A6F90_14_4_4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002A6F90_14_4
{
    s32* unk0; // 0
    S_002A6F90_14_4_4* unk4; // 4
};
