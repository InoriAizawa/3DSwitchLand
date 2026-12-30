#pragma once

#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_00108484;
struct S_0021E964_40;
struct S_0028CC10;
struct S_0028CC10_4;
struct S_0028CC10_4_8;
struct S_0028CC10_8;

// 0x4 bytes, as far as is known
struct S_0028CC10_8
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0028CC10
{
    u8 unk0[0x4];
    S_0028CC10_4* unk4; // 4
    S_0028CC10_8* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0028CC10_4
{
    u8 unk0[0x4];
    S_0028CC10_4* unk4; // 4
    S_0028CC10_4_8* unk8; // 8
};

// 0x64 bytes, as far as is known
struct S_0028CC10_4_8
{
    u8 unk0[0x34];
    sead::ListNode unk34; // 34
    u8 unk3C[0x4];
    S_0021E964_40* unk40; // 40
    u8 unk44[0x1d];
    u8 unk61; // 61
    u8 unk62[0x2];
};

// 0xc0 bytes, as far as is known
struct S_00108484
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_002204F4_ unk8; // 8
};
