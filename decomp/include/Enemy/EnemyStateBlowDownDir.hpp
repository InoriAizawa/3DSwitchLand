#pragma once

#include "Types.hpp"

struct S_0027B0F8;
namespace al { class HitSensor; }

// 0x8 bytes, as far as is known
struct S_0027B0F8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

namespace al { bool isSensorPlayer(al::HitSensor* sensor); } // 0027B0F8
namespace rp { bool isMsgPlayerHipDropAll(u32 msg); } // 0027B178
