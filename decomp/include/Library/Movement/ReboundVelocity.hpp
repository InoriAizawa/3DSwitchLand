#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001E65E4_14;
struct S_001E65E4_14_0;
namespace al { class LiveActor; }

// 0x24 bytes, as far as is known
struct S_001E65E4_14_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001E65E4_14
{
    S_001E65E4_14_0* unk0; // 0
};

namespace al { bool reboundVelocityFromCollision(al::LiveActor* actor, f32 reboundRate, f32 minSpeed, f32 friction); } // 001E6408
namespace al { void scaleVelocityExceptDirection(al::LiveActor* actor, const sead::Vector3f& dir, f32 rate); } // 001E65E4
