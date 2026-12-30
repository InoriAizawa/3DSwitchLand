#pragma once

#include "Types.hpp"

struct S_001CF7E8;
struct S_001CF7E8_;
struct S_001CF7E8_0;
struct S_001CF7E8__;

// 0x4 bytes, as far as is known
struct S_001CF7E8
{
    S_001CF7E8_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001CF7E8_
{
    f32 unk0; // 0
    u16 unk4; // 4
    u16 unk6; // 6
    u16 unk8; // 8
    u16 unkA; // A
    u16 unkC; // C
    u8 unkE[0x2];
};

// 0xc bytes, as far as is known
struct S_001CF7E8__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_001CF7E8_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x8];
    f32 unk10; // 10
};
