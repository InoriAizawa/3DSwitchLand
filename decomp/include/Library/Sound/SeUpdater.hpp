#pragma once

#include "Types.hpp"

struct S_C_003D61D8_0;
struct S_C_003D61D8_10;
struct S_C_003D61D8_24;
struct S_C_003D61D8_24_0;
struct S_C_003D61D8_48_0;
namespace al { class SeUpdater; }

// 0x5c bytes, as far as is known
struct S_C_003D61D8_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x4];
    s32 unk20; // 20
    u8 unk24[0x4];
    s32 unk28; // 28
    u8 unk2C[0x20];
    s32 unk4C; // 4C
    u8 unk50[0x8];
    s32 unk58; // 58
};

// 0xc bytes, as far as is known
struct S_C_003D61D8_24_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_C_003D61D8_48_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_C_003D61D8_10
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_003D61D8_24
{
    S_C_003D61D8_24_0* unk0; // 0
};

// 0x4 bytes, as far as is known
class al::SeUpdater
{
public:
    S_C_003D61D8_48_0* unk0; // 0
};
