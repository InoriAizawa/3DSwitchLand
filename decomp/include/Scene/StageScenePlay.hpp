#pragma once

#include "Types.hpp"

struct S_00123FF4_0;
struct S_00123FF4_54;
struct S_00123FF4_58;
struct S_00123FF4_84;

// 0x4 bytes, as far as is known
struct S_00123FF4_84
{
    u8 unk0[0x4];
};

// 0x9 bytes, as far as is known
struct S_00123FF4_58
{
    u8 unk0[0x8];
    s8 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_00123FF4_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00123FF4_54
{
    s32* unk0; // 0
};
