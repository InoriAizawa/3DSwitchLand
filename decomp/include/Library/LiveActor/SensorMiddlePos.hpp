#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0025E408;
namespace al { class HitSensor; }

// 0x18 bytes, as far as is known
struct S_0025E408
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    f32 unk14; // 14
};

namespace al { void calcPosBetweenSensors(sead::Vector3f* out, al::HitSensor* sensor1, al::HitSensor* sensor2, f32 offset); } // 0025E408
