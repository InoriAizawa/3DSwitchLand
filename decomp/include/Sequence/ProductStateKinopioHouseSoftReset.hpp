#pragma once

#include "Types.hpp"

struct S_001B601C_0;
struct S_001B601C_14;
struct S_001B601C_14_0;
struct S_001B601C_18;
struct S_001B601C_18_0;

// 0xc bytes, as far as is known
struct S_001B601C_14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001B601C_18_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_001B601C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001B601C_14
{
    S_001B601C_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001B601C_18
{
    S_001B601C_18_0* unk0; // 0
};
