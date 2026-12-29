#pragma once

#include "Types.hpp"

struct S_001B71C8_0;
struct S_001B71C8_8;
struct S_001B71C8_8_0;
struct S_001B71C8_C;
struct S_001B71C8_C_4;

// 0x14 bytes, as far as is known
struct S_001B71C8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_001B71C8_8_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x8 bytes, as far as is known
struct S_001B71C8_C
{
    u8 unk0[0x4];
    S_001B71C8_C_4* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001B71C8_8
{
    S_001B71C8_8_0* unk0; // 0
};

// 0x1d bytes, as far as is known
struct S_001B71C8_C_4
{
    u8 unk0[0x1c];
    u8 unk1C; // 1C
};
