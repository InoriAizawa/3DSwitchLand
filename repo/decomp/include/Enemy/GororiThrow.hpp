#pragma once

#include "Types.hpp"

class GororiNrvHold;
struct S_00377730;
struct S_003777FC;
struct S_00377868;

// 0xc bytes, as far as is known
struct S_00377730
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003777FC
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x30 bytes, as far as is known
struct S_00377868
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0xc];
    s32 unk1C; // 1C
    u8 unk20[0xc];
    s32 unk2C; // 2C
};

extern GororiNrvHold sGororiNrvHold;
