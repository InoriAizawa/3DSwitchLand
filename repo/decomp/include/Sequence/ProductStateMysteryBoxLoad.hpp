#pragma once

#include "Types.hpp"

struct S_001A50C4_10;
struct S_001A50C4_C;
struct S_001A5224_0;
struct S_001A5224_14;
struct S_001A5224_14_0;
class WipeHolder;

// 0x158 bytes, as far as is known
struct S_001A50C4_C
{
    u8 unk0[0x154];
    WipeHolder* unk154; // 154
};

// 0xc bytes, as far as is known
struct S_001A5224_14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_001A5224_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001A50C4_10
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001A5224_14
{
    S_001A5224_14_0* unk0; // 0
};
