#pragma once

#include "Types.hpp"

struct S_0027931C;
namespace al { class HitSensor; }

// 0x8 bytes, as far as is known
struct S_0027931C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace al { bool isSensorPlayerOnly(al::HitSensor* sensor); } // 0027931C
