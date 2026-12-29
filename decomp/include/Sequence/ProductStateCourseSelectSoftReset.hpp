#pragma once

#include "Types.hpp"

struct S_001B521C_0;
struct S_001B521C_1C;
struct S_001B521C_1C_0;
struct S_001B521C_20;
struct S_001B521C_20_0;
struct S_001B521C_2C;
struct S_001B521C_2C_0;

// 0xc bytes, as far as is known
struct S_001B521C_1C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001B521C_20_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_001B521C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_001B521C_2C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001B521C_1C
{
    S_001B521C_1C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001B521C_20
{
    S_001B521C_20_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001B521C_2C
{
    S_001B521C_2C_0* unk0; // 0
};

extern u8 data_003AE194[];
