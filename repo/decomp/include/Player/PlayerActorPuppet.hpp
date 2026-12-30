#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00132B94_0;
struct S_00132B94_10C;
struct S_00132B94_10C_0;
struct S_00132B94_74;
struct S_00132B94_74_0;
struct S_00132B94_A4;
struct S_00132B94_A4_0;
struct S_00132B94_B4;
struct S_00132B94_B4_0;

// 0x8 bytes, as far as is known
struct S_00132B94_A4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x70 bytes, as far as is known
struct S_00132B94_0
{
    u8 unk0[0x6c];
    s32 unk6C; // 6C
};

// 0x8 bytes, as far as is known
struct S_00132B94_10C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00132B94_B4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00132B94_74
{
    S_00132B94_74_0* unk0; // 0
};

// 0x60 bytes, as far as is known
struct S_00132B94_74_0
{
    u8 unk0[0x30];
    sead::Matrix34f unk30; // 30
};

// 0x4 bytes, as far as is known
struct S_00132B94_A4
{
    S_00132B94_A4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00132B94_10C
{
    S_00132B94_10C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00132B94_B4
{
    S_00132B94_B4_0* unk0; // 0
};
