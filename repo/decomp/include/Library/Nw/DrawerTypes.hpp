#pragma once

#include "Library/Nw/ResourceAccessor.hpp"
#include "Types.hpp"

struct S_C_003D8830_66C;
struct S_C_003D8830_670;
struct S_C_003D8830_674;

// 0x1f8 bytes, as far as is known
struct S_C_003D8830_66C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    u8 unk40[0x1b8];
};

// 0x10 bytes, as far as is known
struct S_C_003D8830_670
{
    nw::lyt::ResourceAccessor unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x40 bytes, as far as is known
struct S_C_003D8830_674
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x30];
};
