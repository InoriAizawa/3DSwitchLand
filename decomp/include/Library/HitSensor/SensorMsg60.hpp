#pragma once

#include "Types.hpp"

struct S_001D7AA4_28;
struct S_001D7AA4_28_0;
namespace al { class HitSensor; }

// 0x38 bytes, as far as is known
struct S_001D7AA4_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_001D7AA4_28
{
    S_001D7AA4_28_0* unk0; // 0
};

namespace al { void sendMsg60(al::HitSensor* receiver, al::HitSensor* sender); } // 001D7AA4
