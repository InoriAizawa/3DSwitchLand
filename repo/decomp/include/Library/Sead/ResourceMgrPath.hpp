#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00223544;
struct S_00223544_20;

// 0xc bytes, as far as is known
struct S_00223544_20
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x28 bytes, as far as is known
struct S_00223544
{
    u8 unk0[0x20];
    sead::SafeString unk20; // 20
};
