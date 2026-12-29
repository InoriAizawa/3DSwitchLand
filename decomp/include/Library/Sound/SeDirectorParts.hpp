#pragma once

#include "Types.hpp"

struct S_001E3C5C_C;
struct S_001E3C9C_0;
namespace al { class SoundPlayerCtrl; }

// 0x18 bytes, as far as is known
struct S_001E3C9C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x8];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001E3C5C_C
{
    al::SoundPlayerCtrl* unk0; // 0
};
