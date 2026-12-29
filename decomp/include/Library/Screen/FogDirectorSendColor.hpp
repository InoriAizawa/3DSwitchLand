#pragma once

#include "Types.hpp"

struct S_00190DA0_4;
struct S_00190DA0_4_8;

// 0xc bytes, as far as is known
struct S_00190DA0_4
{
    u8 unk0[0x8];
    S_00190DA0_4_8* unk8; // 8
};

// 0xc8 bytes, as far as is known
struct S_00190DA0_4_8
{
    u8 unk0[0xc4];
    s32 unkC4; // C4
};
