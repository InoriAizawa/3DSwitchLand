#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001C2CC0;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
struct S_001C2CC0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

namespace al { al::HitSensor* addHitSensor(al::LiveActor* actor, const char* name, u32 type, u16 maxHitNum, f32 radius, const sead::Vector3f& offset); } // 001C2CC0
namespace al { s32 calcHashCode(const char* str); } // 001C2D38
