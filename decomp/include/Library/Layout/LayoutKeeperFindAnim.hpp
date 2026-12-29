#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0033044C;
struct S_0033044C_;
struct S_0033044C_1C;
struct S_0033044C__0;

// 0x4 bytes, as far as is known
struct S_0033044C_
{
    S_0033044C__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0033044C__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_0033044C_1C
{
    u8 unk0[0x4];
    S_0033044C_1C* unk4; // 4
    S_0033044C_1C* unk8; // 8
    u8 unkC[0x4];
    sead::SafeString unk10; // 10
};

// 0x20 bytes, as far as is known
struct S_0033044C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x14];
    S_0033044C_1C* unk1C; // 1C
};
