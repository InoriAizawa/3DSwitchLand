#pragma once

#include "Types.hpp"

struct S_001C232C;
struct S_001C232C_0;
struct S_001C232C_20;
struct S_001C232C_20_0;

// 0x8 bytes, as far as is known
struct S_001C232C_20_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x5c bytes, as far as is known
struct S_001C232C_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
    u8 unk48[0x10];
    s32 unk58; // 58
};

// 0x4 bytes, as far as is known
struct S_001C232C_20
{
    S_001C232C_20_0* unk0; // 0
};

// 0x44 bytes, as far as is known
struct S_001C232C
{
    S_001C232C_0* unk0; // 0
    u8 unk4[0x1c];
    S_001C232C_20* unk20; // 20
    u8 unk24[0x1f];
    u8 unk43; // 43
};
