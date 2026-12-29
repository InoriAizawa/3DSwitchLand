#pragma once

#include "Types.hpp"

struct S_001D4434;
struct S_001D4434_14;
struct S_001D4434_14_8;
struct S_001D4434_14_C;
struct S_001D4434_4;
struct S_001D4434_4_0;

// 0x4 bytes, as far as is known
struct S_001D4434_14_8
{
    S_001D4434_14_C* unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_001D4434_4_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x18 bytes, as far as is known
struct S_001D4434
{
    u8 unk0[0x4];
    S_001D4434_4* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x4];
    S_001D4434_14* unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_001D4434_14
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_001D4434_14_8* unk8; // 8
    S_001D4434_14_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001D4434_14_C
{
    S_001D4434_14_C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D4434_4
{
    S_001D4434_4_0* unk0; // 0
};
