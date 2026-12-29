#pragma once

#include "Types.hpp"

struct S_002C28E0_0;
struct S_002C5FF8_7C;
struct S_002C5FF8_7C_0;
struct S_002C5FF8_E8;
struct S_002C6958_7C;
struct S_002C6958_7C_0;
struct S_002C6958_E8;
struct S_003A0B68;

// 0xc bytes, as far as is known
struct S_002C28E0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_002C5FF8_7C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002C5FF8_E8
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_002C6958_7C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002C6958_E8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003A0B68
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002C5FF8_7C
{
    S_002C5FF8_7C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002C6958_7C
{
    S_002C6958_7C_0* unk0; // 0
};

s32 _ll_uto_f(s32 low, s32 high); // 003A0B08
s32 _ll_sto_f(s32 low, s32 high); // 003A0B10
s32 _frem(s32 x, s32 y); // 003A0C08
u64 _ll_ufrom_f(s32 value, s32 unused); // 003A0D30
