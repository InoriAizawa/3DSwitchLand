#pragma once

#include "Types.hpp"

class ButtonGroup;
struct S_00170E7C_0;
struct S_00170E7C_14;
struct S_00170E7C_18;
struct S_00170E7C_1C;
struct S_00170E7C_1C_0;
struct S_00170EA4;
struct S_00253AD0_0;
struct S_00253AD0__0;

// 0x8 bytes, as far as is known
struct S_00253AD0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x1d bytes, as far as is known
struct S_00170E7C_18
{
    u8 unk0[0x1c];
    u8 unk1C; // 1C
};

// 0xc bytes, as far as is known
struct S_00170E7C_14
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_00170E7C_1C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x20 bytes, as far as is known
struct S_00170E7C_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x8 bytes, as far as is known
struct S_00253AD0__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00170E7C_1C
{
    S_00170E7C_1C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00170EA4
{
    u8 unk0[0x4];
};

namespace rp { void validateButton(ButtonGroup* group, s32 id, bool isKeepInput); } // 00170EA4
