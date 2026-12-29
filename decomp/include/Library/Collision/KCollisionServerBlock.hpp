#pragma once

#include "Types.hpp"

struct S_001CFCA8;
struct S_00249F14;
struct S_00249F14_0;
struct S_0024A0D8;
struct S_0024A0D8_;
struct S_0024A0D8_1C;
struct S_0024A0D8_38;
struct S_0024A0D8__;
struct S_0024A0D8__0;

// 0x4 bytes, as far as is known
struct S_0024A0D8_38
{
    u8 unk0; // 0
    u8 unk1[0x3];
};

// 0x3c bytes, as far as is known
struct S_0024A0D8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    S_001CFCA8* unk14; // 14
    u8 unk18[0x4];
    S_0024A0D8_1C* unk1C; // 1C
    u8 unk20[0x18];
    S_0024A0D8_38* unk38; // 38
};

// 0x4 bytes, as far as is known
struct S_0024A0D8_1C
{
    u8 unk0[0x2];
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_00249F14
{
    S_00249F14_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00249F14_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0024A0D8_
{
    S_0024A0D8__0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0024A0D8__
{
    s32 unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_0024A0D8__0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x1c];
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};
