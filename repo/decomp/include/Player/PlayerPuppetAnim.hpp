#pragma once

#include "Types.hpp"

struct S_00118CEC_0;
struct S_00118CEC_0_A4;

// 0xa8 bytes, as far as is known
struct S_00118CEC_0
{
    u8 unk0[0xa4];
    S_00118CEC_0_A4* unkA4; // A4
};

// 0x30 bytes, as far as is known
struct S_00118CEC_0_A4
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x18];
    s32 unk2C; // 2C
};
