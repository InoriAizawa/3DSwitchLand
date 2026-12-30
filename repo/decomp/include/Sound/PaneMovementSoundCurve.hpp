#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001EC608;

// 0x2c bytes, as far as is known
struct S_001EC608
{
    s32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x4];
    s32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
};

namespace al { void normalize(sead::Matrix34f* mtx); } // 001EC608
