#pragma once

#include "Types.hpp"

struct S_C_003C6828_100;
struct S_C_003C6828_128;
struct S_C_003C6828_14C;
struct S_C_003C6828_14C_0;
struct S_C_003C6828_94;
struct S_C_003C6828_F0;
struct S_C_003C6828_FC;
struct S_C_003C6828_FC_0;

// 0x8 bytes, as far as is known
struct S_C_003C6828_FC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003C6828_F0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_003C6828_128
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_003C6828_14C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003C6828_100
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C6828_14C
{
    S_C_003C6828_14C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003C6828_FC
{
    S_C_003C6828_FC_0* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_C_003C6828_94
{
    u8 unk0[0x30];
    s32 unk30; // 30
    u8 unk34; // 34
    u8 unk35; // 35
    u8 unk36; // 36
    u8 unk37[0x1];
};
