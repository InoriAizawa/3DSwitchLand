#pragma once

#include "Types.hpp"

struct S_00213348_0;
struct S_00213348_40;
struct S_00213348_40_8;
struct S_0021346C;
struct S_0021347C_8C;
namespace al { class ByamlIter; }

// 0xc bytes, as far as is known
struct S_00213348_40
{
    u8 unk0[0x8];
    S_00213348_40_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00213348_40_8
{
    s32 unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_00213348_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0021347C_8C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0021346C
{
    u8 unk0; // 0
    u8 unk1[0x3];
    u8 unk4; // 4
    u8 unk5[0x3];
};

namespace al { bool tryGetArg4(bool* arg, const al::ByamlIter& iter); } // 0021346C
