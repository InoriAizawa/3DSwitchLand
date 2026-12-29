#pragma once

#include "Types.hpp"

struct S_001CCEA4;
struct S_001CCEA4_8;
namespace al { class HitSensor; }

// 0xc bytes, as far as is known
struct S_001CCEA4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_001CCEA4_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001CCEA4_8
{
    al::HitSensor* unk0; // 0
};
