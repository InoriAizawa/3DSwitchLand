#pragma once

#include "Types.hpp"

class LifeTimer;
struct S_00170F84_0;
struct S_00170F84_60;
struct S_00170F84_60_10;
struct S_00170F84_60_10_0;
struct S_00170F84_64;

// 0x14 bytes, as far as is known
struct S_00170F84_60
{
    u8 unk0[0xc];
    s32 unkC; // C
    S_00170F84_60_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00170F84_64
{
    LifeTimer* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00170F84_60_10
{
    S_00170F84_60_10_0* unk0; // 0
};

// 0x55 bytes, as far as is known
struct S_00170F84_60_10_0
{
    u8 unk0[0x54];
    s8 unk54; // 54
};

// 0x18 bytes, as far as is known
struct S_00170F84_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};
