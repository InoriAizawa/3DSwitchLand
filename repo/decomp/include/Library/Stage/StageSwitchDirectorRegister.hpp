#pragma once

#include "Types.hpp"

struct S_001E3E6C_C;
struct S_001E3E6C_C_0;
struct S_001E3E6C_C_4;
namespace al { class StageSwitchWatcher; }

// 0x4 bytes, as far as is known
struct S_001E3E6C_C_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E3E6C_C_0
{
    al::StageSwitchWatcher* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001E3E6C_C
{
    S_001E3E6C_C_0* unk0; // 0
    s32 unk4; // 4
};
